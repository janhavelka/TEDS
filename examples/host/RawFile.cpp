// SPDX-License-Identifier: MIT
#include "RawFile.h"
#include <TEDS/StorageImage.h>
#include <cstdio>
#include <limits>
#include <new>
#include <utility>

namespace teds::host {
namespace fs = std::filesystem;
namespace {
bool validPath(const fs::path& path) {
    if (!path.has_filename() || path.filename() == "." || path.filename() == ".." ||
        path.native().find(fs::path::value_type{}) != fs::path::string_type::npos)
        return false;
#ifdef _WIN32
    // Exclude alternate data streams.
    if (path.relative_path().native().find(L':') != std::wstring::npos) return false;
#endif
    return true;
}

std::FILE* openBinary(const fs::path& path, bool write) {
#ifdef _WIN32
    return _wfopen(path.c_str(), write ? L"wbx" : L"rb");
#else
    return std::fopen(path.c_str(), write ? "wbx" : "rb");
#endif
}
} // namespace

FileStatus RawFile::read(const fs::path& path, std::size_t maxBytes, Selection selection) {
    if (!validPath(path)) return FileStatus::InvalidPath;
    std::error_code error;
    if (!fs::is_regular_file(path, error)) return FileStatus::ReadError;
    const auto length = fs::file_size(path, error);
    if (error) return FileStatus::ReadError;
    if (length > maxBytes || length > std::numeric_limits<std::size_t>::max() / 8u)
        return FileStatus::TooLarge;
    const auto count = static_cast<std::size_t>(length);
    // Keep an empty capture distinguishable from an unopened file.
    std::unique_ptr<std::uint8_t[]> bytes(new (std::nothrow) std::uint8_t[count ? count : 1]);
    if (!bytes) return FileStatus::NoMemory;
    auto* input = openBinary(path, false);
    if (!input) return FileStatus::ReadError;
    const bool exact = std::fread(bytes.get(), 1, count, input) == count &&
                       std::fgetc(input) == EOF && !std::ferror(input);
    if (std::fclose(input) != 0 || !exact) return FileStatus::ReadError;
    origin_ = path;
    selection_ = selection;
    data_ = std::move(bytes);
    size_ = count;
    return FileStatus::Ok;
}

CodecResult RawFile::logical(Buffer workspace, Bits& result) const {
    if (!data_) return {Status::InvalidArgument};
    const auto [layout, edition, limit] = selection_;
    if (layout != Layout::Logical && layout != Layout::Paged) return {Status::UnsupportedFormat};
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    Bytes bytes = original();
    if (layout == Layout::Paged) {
        using namespace ieee1451_4;
        if (!size_) return {Status::Truncated, 0, 0};
        // Check the requested extent before the mapper can write workspace.
        constexpr auto page = std::tuple_size<Page32>::value;
        constexpr auto payload = std::tuple_size<Payload31>::value;
        if (size_ % page == 0 && limit && *limit > size_ / page * payload * 8u)
            return {Status::Truncated};
        const auto mapped = decodePagedImage(edition, bytes, workspace, bytes);
        if (mapped.status != Status::Ok) return mapped;
    } else if (limit && *limit > size_ * 8u) {
        return {Status::Truncated};
    }
    result = {bytes, limit.value_or(bytes.size * 8u)};
    return {Status::Ok};
}

FileStatus RawFile::exportOriginal(const fs::path& destination) const {
    if (!data_) return FileStatus::ReadError;
    if (!validPath(destination)) return FileStatus::InvalidPath;
    std::error_code error;
    if (destination == origin_ || fs::exists(destination, error)) return FileStatus::Exists;
    if (error) return FileStatus::WriteError;

    // Exclusive create also protects an existing alias at the staging name.
    auto temp = destination;
    temp += ".teds-tmp";
    auto* output = openBinary(temp, true);
    if (!output) return FileStatus::WriteError;
    auto status = FileStatus::WriteError;
    const bool complete = std::fwrite(data_.get(), 1, size_, output) == size_ &&
                          !std::ferror(output);
    if (std::fclose(output) == 0 && complete) {
        // Link creation cannot replace a destination, even if it appeared
        // during the write. Never open the requested name for writing.
        fs::create_hard_link(temp, destination, error);
        if (!error) status = FileStatus::Ok;
        else if (error == std::errc::file_exists) status = FileStatus::Exists;
    }
    fs::remove(temp, error);
    return status;
}
} // namespace teds::host
