// SPDX-License-Identifier: MIT
#include "RawFile.h"
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>
#include <limits>

namespace {
using namespace teds;
using namespace teds::host;
using namespace teds::ieee1451_4;
namespace fs = std::filesystem;
constexpr auto edition = Edition::Ieee1451_4_2004;
// MMF worked fields with artificial high padding bits, as in workedRoutes.
constexpr std::array<std::uint8_t, 10> worked{
    0x3D, 0x80, 0x11, 0x20, 0x08, 0x02, 0x02, 0x00, 0x64, 0xFC};
int failures{};

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

template<std::size_t N>
void writeFixture(const fs::path& path, const std::array<std::uint8_t, N>& bytes) {
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(N));
    out.close();
    check(out.good(), "write fixture");
}

template<std::size_t N>
bool matches(const fs::path& path, const std::array<std::uint8_t, N>& expected) {
    std::ifstream in(path, std::ios::binary);
    for (const auto byte : expected)
        if (in.get() != byte) return false;
    return in.get() == EOF && in.eof() && !in.bad();
}

void logicalInput(const fs::path& dir) {
    const auto source = dir / "worked.other";
    writeFixture(source, worked);
    RawFile file;
    for (const auto bits : {64u, 73u, 74u}) {
        check(file.read(source, 10, {Layout::Logical, edition, bits}) == FileStatus::Ok,
              "logical exact capacity");
        const auto info = file.selection();
        check(file.origin() == source && info.layout == Layout::Logical && info.edition == edition &&
              info.validBits == bits && file.original().size == 10 &&
              std::equal(worked.begin(), worked.end(), file.original().data), "logical provenance");
        Bits view{};
        check(file.logical({}, view).status == Status::Ok && view.bytes.data == file.original().data &&
              view.bytes.size == 10 && view.validBits == bits, "borrow full logical file");
        Prefix prefix{};
        prefix.templateId = 99;
        const auto result = inspectPrefixBits(info.edition, view, prefix);
        if (bits == 73) {
            check(result.status == Status::Truncated && result.bitOffset == 66 && result.index == 6 &&
                  prefix.templateId == 99, "no borrowing the missing ID bit");
        } else {
            check(result.status == Status::Ok && prefix.basic.manufacturerId == 61 &&
                  prefix.basic.modelNumber == 70 && prefix.basic.serialNumber == 514 &&
                  prefix.consumedBits == bits && (bits == 64 ? prefix.stop == PrefixStop::BasicOnly :
                  prefix.stop == PrefixStop::StandardTemplate && prefix.templateId == 25),
                  "worked file prefix");
        }
    }
    constexpr Selection logical{Layout::Logical, edition};
    const auto previous = file.original();
    check(file.read(source, 9, logical) == FileStatus::TooLarge &&
          file.read(dir / "missing", 10, logical) == FileStatus::ReadError &&
          file.read(dir, 10, logical) == FileStatus::ReadError &&
          file.origin() == source && file.original().data == previous.data &&
          file.selection().validBits == 74, "failed reads preserve prior capture");
    const auto saved = dir / "saved";
    check(file.exportOriginal(saved) == FileStatus::Ok && matches(saved, worked),
          "logical export includes padding");
    Bits view{};
    check(file.read(source, 10, logical) == FileStatus::Ok && !file.selection().validBits &&
          file.logical({}, view).status == Status::Ok && view.validBits == 80, "all logical bits");
    check(file.read(source, 10, {Layout::Logical, edition, 0}) == FileStatus::Ok &&
          file.logical({}, view).status == Status::Ok && view.validBits == 0, "explicit zero");
    check(file.read(source, 10, {Layout::Logical, edition, 81}) == FileStatus::Ok &&
          file.logical({}, view).status == Status::Truncated, "oversized logical bit limit");
    check(file.read(source, 10, {Layout::Logical, Edition::Iso21451_4_2010}) == FileStatus::Ok &&
          file.logical({}, view).status == Status::UnsupportedEdition, "no reprint fallback");
    check(file.read(source, 10, {Layout::Opaque, edition}) == FileStatus::Ok &&
          file.logical({}, view).status == Status::UnsupportedFormat, "no sniffing a plausible prefix");
}

void physicalDump(const fs::path& dir) {
    const auto source = dir / "pages.txt";
    // Two literal pages. First payload sums to 767, second to 1.
    std::array<std::uint8_t, 64> pages{};
    pages[0] = 1;
    std::copy(worked.begin(), worked.end(), pages.begin() + 1);
    pages[31] = 0xA5;
    pages[32] = 0xFF;
    pages[63] = 1;
    writeFixture(source, pages);
    RawFile file;
    std::array<std::uint8_t, 62> payload{};
    const Buffer workspace{payload.data(), payload.size()};
    Bits view{};
    check(file.read(source, 64, {Layout::Paged, edition, 74}) == FileStatus::Ok &&
          file.selection().layout == Layout::Paged && file.original().size == 64 &&
          std::equal(pages.begin(), pages.end(), file.original().data), "complete physical original");
    check(file.logical(workspace, view).status == Status::Ok && view.validBits == 74 &&
          view.bytes.data == payload.data() && view.bytes.size == 62 &&
          std::equal(pages.begin() + 1, pages.begin() + 32, payload.begin()) &&
          std::equal(pages.begin() + 33, pages.end(), payload.begin() + 31), "map both pages");
    Prefix prefix{};
    check(inspectPrefixBits(file.selection().edition, view, prefix).status == Status::Ok &&
          prefix.templateId == 25 && prefix.consumedBits == 74, "inspect mapped prefix");
    check(file.exportOriginal(dir / "dump") == FileStatus::Ok && matches(dir / "dump", pages),
          "dump export preserves unused bytes and checksums");
    constexpr Selection paged{Layout::Paged, edition};
    check(file.read(source, 64, paged) == FileStatus::Ok &&
          file.logical(workspace, view).status == Status::Ok && view.validBits == 496,
          "all mapped bits exclude checksums");

    payload.fill(0xAB);
    const auto untouched = payload;
    view = {{worked.data(), 10}, 33};
    const auto rejected = [&](Selection selection, Buffer buffer, Status expected) {
        check(file.read(source, 64, selection) == FileStatus::Ok, "retain physical capture");
        const auto result = file.logical(buffer, view);
        check(result.status == expected && payload == untouched && view.bytes.data == worked.data() &&
              view.bytes.size == 10 && view.validBits == 33, "physical failure preserves outputs");
        return result;
    };
    rejected(paged, {payload.data(), 61}, Status::BufferTooSmall);
    rejected({Layout::Paged, Edition::Ieee1451_0_2024}, workspace, Status::UnsupportedEdition);
    rejected({Layout::Paged, edition, 497}, workspace, Status::Truncated);
    rejected({Layout::Paged, edition, std::numeric_limits<std::size_t>::max()},
             workspace, Status::Truncated);
    pages[63] = 2;
    writeFixture(source, pages);
    const auto bad = rejected({Layout::Paged, edition, 74}, workspace, Status::ChecksumMismatch);
    check(bad.index == 1 && bad.bitOffset == 256 && file.exportOriginal(dir / "bad") == FileStatus::Ok &&
          matches(dir / "bad", pages), "damaged last page remains exportable");
    fs::resize_file(source, 33);
    const auto shortPage = rejected(paged, workspace, Status::Truncated);
    check(shortPage.index == 1 && shortPage.bitOffset == 256, "partial second page");
    fs::resize_file(source, 0);
    rejected(paged, workspace, Status::Truncated);
}

void opaqueAndExport(const fs::path& dir) {
    const auto source = dir / "unknown.teds";
    // Invented incomplete header. No recognized wrapper or length rule.
    constexpr std::array<std::uint8_t, 5> unknown{0xFE, 0, 0x1A, 13, 10};
    writeFixture(source, unknown);
    RawFile file;
    Bits view{};
    constexpr Selection opaque{Layout::Opaque, Edition::Unspecified};
    check(file.exportOriginal(dir / "none") == FileStatus::ReadError &&
          !fs::exists(dir / "none"), "no uninitialized export");
    check(file.read(source, 5, opaque) == FileStatus::Ok &&
          file.logical({}, view).status == Status::UnsupportedFormat &&
          file.exportOriginal(dir / "opaque") == FileStatus::Ok && matches(dir / "opaque", unknown),
          "opaque bytes preserved including binary control bytes");
    auto invalid = (dir / "nul-name").native();
    invalid.push_back(fs::path::value_type{});
    invalid += source.native();
    check(file.read(invalid, 5, opaque) == FileStatus::InvalidPath &&
          file.exportOriginal(invalid) == FileStatus::InvalidPath && !fs::exists(dir / "nul-name"),
          "reject embedded path terminator");
    const auto alias = dir / "hard";
    fs::create_hard_link(source, alias);
    const auto other = dir / "existing";
    writeFixture(other, worked);
    check(file.exportOriginal(source) == FileStatus::Exists &&
          file.exportOriginal(dir / "." / source.filename()) != FileStatus::Ok &&
          file.exportOriginal(alias) != FileStatus::Ok &&
          file.exportOriginal(other) != FileStatus::Ok && matches(other, worked),
          "refuse aliases and existing destinations");
    std::error_code error;
    fs::create_symlink(source.filename(), dir / "sym", error);
    if (!error) {
        check(file.exportOriginal(dir / "sym") != FileStatus::Ok &&
              fs::is_symlink(dir / "sym"), "refuse source symlink");
        fs::create_symlink("absent", dir / "dangling");
        check(file.exportOriginal(dir / "dangling") != FileStatus::Ok &&
              fs::is_symlink(dir / "dangling") && !fs::exists(dir / "absent"),
              "preserve dangling symlink without creating its target");
        fs::create_symlink(source.filename(), dir / "stage.teds-tmp");
        check(file.exportOriginal(dir / "stage") == FileStatus::WriteError &&
              !fs::exists(dir / "stage") && fs::is_symlink(dir / "stage.teds-tmp") &&
              matches(source, unknown), "refuse staging symlink to source");
    } else {
        std::fprintf(stderr, "Symlink tests unavailable: %s\n", error.message().c_str());
    }
    writeFixture(dir / "busy.teds-tmp", worked);
    check(file.exportOriginal(dir / "busy") == FileStatus::WriteError &&
          !fs::exists(dir / "busy") && matches(dir / "busy.teds-tmp", worked) &&
          matches(source, unknown) && matches(alias, unknown), "staging collision preserves files");
    fs::create_hard_link(source, dir / "linked.teds-tmp");
    check(file.exportOriginal(dir / "linked") == FileStatus::WriteError &&
          !fs::exists(dir / "linked") && matches(source, unknown) &&
          fs::equivalent(source, dir / "linked.teds-tmp"), "refuse alias at temporary path");
    fs::resize_file(source, 0);
    check(file.read(source, 0, {Layout::Logical, edition}) == FileStatus::Ok &&
          file.logical({}, view).status == Status::Ok && view.validBits == 0 &&
          file.exportOriginal(dir / "empty") == FileStatus::Ok && fs::file_size(dir / "empty") == 0,
          "empty input remains distinct from failed read");
}
} // namespace

int main() {
    const fs::path dir = "teds-raw-file-test";
    std::error_code error;
    if (!fs::create_directory(dir, error)) return 2;
    logicalInput(dir);
    physicalDump(dir);
    opaqueAndExport(dir);
    fs::remove_all(dir, error);
    return failures || error ? 1 : 0;
}
