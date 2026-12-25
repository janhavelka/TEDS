// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/Image.h>
#include <TEDS/Status.h>
#include <filesystem>
#include <memory>
#include <optional>

namespace teds::host {
enum class Layout { Opaque, Logical, Paged };
enum class FileStatus { Ok, InvalidPath, ReadError, TooLarge, NoMemory, WriteError, Exists };

/// Caller declarations, independent of file name and size. An omitted limit
/// selects every logical bit. Zero selects none.
struct Selection {
    Layout layout{Layout::Opaque};
    Edition edition{Edition::Unspecified};
    std::optional<std::size_t> validBits{};
};

/// One complete binary capture. Keep the source stable during read and use
/// trusted, stable directories. Views expire on destruction or successful reread.
class RawFile {
public:
    RawFile() = default;
    RawFile(const RawFile&) = delete;
    RawFile& operator=(const RawFile&) = delete;

    /// Check a regular file against maxBytes before allocating. Failure leaves
    /// the previous capture intact. Ok establishes transfer only.
    [[nodiscard]] FileStatus read(const std::filesystem::path& path, std::size_t maxBytes,
                                  Selection selection);
    const std::filesystem::path& origin() const { return origin_; }
    Selection selection() const { return selection_; }
    Bytes original() const { return {data_.get(), size_}; }

    /// For Paged, verify all pages and borrow workspace. Ok then establishes
    /// checksum agreement. Logical borrows the original without checksum evidence.
    /// Failure preserves workspace and result. Opaque is export-only.
    [[nodiscard]] CodecResult logical(Buffer workspace, Bits& result) const;

    /// Copy the complete original to a new name. Never replace an entry.
    /// Requires hard-link support in the destination directory. Cleanup is
    /// best effort. A leftover .teds-tmp sibling blocks reuse of that name.
    [[nodiscard]] FileStatus exportOriginal(const std::filesystem::path& destination) const;

private:
    std::filesystem::path origin_;
    Selection selection_{};
    std::unique_ptr<std::uint8_t[]> data_;
    std::size_t size_{};
};
} // namespace teds::host
