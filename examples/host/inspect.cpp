// SPDX-License-Identifier: MIT
#include "RawFile.h"
#include <TEDS/TEDS.h>
#include <algorithm>
#include <charconv>
#include <iostream>
#include <new>
#include <string>
#include <string_view>

#ifdef __MINGW32__
// Keep file arguments literal even when the runtime enables globbing by default.
int _dowildcard = 0;
#endif

namespace {
using namespace teds;
using namespace teds::host;
using namespace teds::ieee1451_4;
namespace fs = std::filesystem;
constexpr std::size_t maxBytes = 1024u * 1024u;

enum Exit { success = 0, different = 1, invalid = 2, incomplete = 3,
            unsupported = 4, integrityError = 5, ioError = 6 };

constexpr char usage[] =
    "teds_inspect inspect --source FILE --layout logical|paged|opaque --edition TAG"
    " [--bits N] [--synthetic]\n"
    "teds_inspect inspect --source FILE --layout logical --draft 0.9 --framing preamble|slice"
    " [--bits N] [--synthetic]\n"
    "teds_inspect diff --source FILE --other FILE\n"
    "teds_inspect export --source FILE --output NEW_FILE\n"
    "Ieee1451_4_2004 reads a raw prefix. Draft 0.9 reads raw Basic only. No record validation.\n"
    "Diff and export use all original bytes. Maximum 1048576 bytes per file.\n";

struct Tag {
    const char* label;
    Edition edition;
};
constexpr Tag tags[]{
    {"Ieee1451_4_2004", Edition::Ieee1451_4_2004},
    {"Iso21451_4_2010", Edition::Iso21451_4_2010},
    {"Ieee1451_0_2007", Edition::Ieee1451_0_2007},
    {"Ieee1451_0_2024", Edition::Ieee1451_0_2024},
    {"Iso21450_2010", Edition::Iso21450_2010},
    {"Ieee1451_2_1997", Edition::Ieee1451_2_1997},
    {"Iso21451_2_2010", Edition::Iso21451_2_2010},
    {"Ieee1451_3_2003", Edition::Ieee1451_3_2003},
    {"Ieee1451_5_2007", Edition::Ieee1451_5_2007},
    {"Ieee1451_7_2010", Edition::Ieee1451_7_2010},
    {"Iso21451_7_2011", Edition::Iso21451_7_2011},
};

struct Options {
    std::string command, source, other, output, layout;
    Selection selection{};
    const Tag* tag{};
    DraftRevision draft{DraftRevision::None};
    DraftFraming framing{DraftFraming::Unspecified};
    bool synthetic{};
};

using Arg = const fs::path::value_type*;

std::string argument(Arg arg) {
#ifdef _WIN32
    // u8string can throw for unpaired surrogates. The parser rejects empty
    // commands, keys and values, so report invalid UTF-16 the same way.
    for (auto p = arg; *p; ++p) {
        if (*p < 0xd800 || *p > 0xdfff) continue;
        if (*p >= 0xdc00 || p[1] < 0xdc00 || p[1] > 0xdfff) return {};
        ++p;
    }
    const auto text = fs::path(arg).u8string();
    return {text.begin(), text.end()};
#else
    return arg;
#endif
}

bool parse(int argc, Arg const* argv, Options& o) {
    o.command = argument(argv[1]);
    const bool inspect = o.command == "inspect";
    for (int i = 2; i < argc; ++i) {
        const auto key = argument(argv[i]);
        if (inspect && key == "--synthetic" && !o.synthetic) {
            o.synthetic = true;
            continue;
        }
        if (++i == argc) return false;
        const auto value = argument(argv[i]);
        if (value.empty() || value.compare(0, 2, "--") == 0) return false;
        if (key == "--source" && o.source.empty()) o.source = value;
        else if (o.command == "diff" && key == "--other" && o.other.empty()) o.other = value;
        else if (o.command == "export" && key == "--output" && o.output.empty()) o.output = value;
        else if (inspect && key == "--layout" && o.layout.empty()) {
            o.layout = value;
            if (value == "logical") o.selection.layout = Layout::Logical;
            else if (value == "paged") o.selection.layout = Layout::Paged;
            else if (value != "opaque") return false;
        } else if (inspect && key == "--edition" && !o.tag) {
            for (const auto& tag : tags)
                if (value == tag.label) o.tag = &tag;
            if (!o.tag) return false;
            o.selection.edition = o.tag->edition;
        } else if (inspect && key == "--draft" && o.draft == DraftRevision::None) {
            if (value == "0.9") o.draft = DraftRevision::Draft0_9;
            else if (value == "beta") o.draft = DraftRevision::Beta;
            else return false;
        } else if (inspect && key == "--framing" && o.framing == DraftFraming::Unspecified) {
            if (value == "preamble") o.framing = DraftFraming::WithPreamble;
            else if (value == "slice") o.framing = DraftFraming::BasicSlice;
            else return false;
        } else if (inspect && key == "--bits" && !o.selection.validBits) {
            std::size_t bits{};
            const auto end = value.data() + value.size();
            const auto parsed = std::from_chars(value.data(), end, bits);
            if (parsed.ec != std::errc{} || parsed.ptr != end || bits > maxBytes * 8u)
                return false;
            o.selection.validBits = bits;
        } else return false;
    }
    if (o.source.empty()) return false;
    if (o.draft != DraftRevision::None || o.framing != DraftFraming::Unspecified)
        return !o.tag && o.selection.layout == Layout::Logical &&
               o.draft != DraftRevision::None && o.framing != DraftFraming::Unspecified;
    if (inspect) return o.tag && !o.layout.empty() &&
                        !(o.selection.layout == Layout::Opaque && o.selection.validBits);
    return !o.other.empty() || !o.output.empty();
}

// Preserve arbitrary POSIX path bytes. Windows arguments came from wmain as UTF-8.
void pathField(const char* key, std::string_view value) {
    constexpr char hex[] = "0123456789ABCDEF";
    std::cout << ",\"" << key << "\":\"";
    for (const char c : value) {
        const auto byte = static_cast<unsigned char>(c);
        if (byte < 32 || byte >= 127 || c == '%')
            std::cout << '%' << hex[byte >> 4] << hex[byte & 15];
        else {
            if (c == '"' || c == '\\') std::cout << '\\';
            std::cout << c;
        }
    }
    std::cout << '"';
}

Exit finish(const char* status, Exit code) {
    std::cout << ",\"status\":\"" << status << "\"}\n";
    return code;
}

Exit fileError(FileStatus status) {
    switch (status) {
    case FileStatus::InvalidPath: return finish("InvalidPath", invalid);
    case FileStatus::TooLarge: return finish("TooLarge", invalid);
    case FileStatus::NoMemory: return finish("NoMemory", ioError);
    case FileStatus::Exists: return finish("Exists", invalid);
    case FileStatus::WriteError: return finish("WriteError", ioError);
    default: return finish("ReadError", ioError);
    }
}

Exit compare(Bytes a, Bytes b) {
    const auto common = std::min(a.size, b.size);
    std::size_t first = common * 8u;
    std::size_t changed = 0;
    for (std::size_t i = 0; i < common; ++i) {
        auto mask = static_cast<unsigned>(a.data[i] ^ b.data[i]);
        for (unsigned bit = 0; mask; ++bit, mask >>= 1u) {
            if (!(mask & 1u)) continue;
            if (!changed) first = i * 8u + bit;
            ++changed;
        }
    }
    std::cout << ",\"otherBytes\":" << b.size << ",\"changedBits\":" << changed
              << ",\"unpairedBytes\":" << std::max(a.size, b.size) - common;
    if (!changed && a.size == b.size) return finish("Equal", success);
    std::cout << ",\"firstDifferenceBit\":" << first;
    return finish("Different", different);
}

Exit diagnostic(CodecResult result, const char* stage) {
    std::cout << ",\"stage\":\"" << stage << '"';
    if (result.bitOffset != CodecResult::absent) std::cout << ",\"bitOffset\":" << result.bitOffset;
    if (result.index != CodecResult::absent) std::cout << ",\"index\":" << result.index;
    switch (result.status) {
    case Status::UnsupportedEdition: return finish("UnsupportedEdition", unsupported);
    case Status::UnsupportedFormat: return finish("UnsupportedFormat", unsupported);
    case Status::ChecksumMismatch: return finish("ChecksumMismatch", integrityError);
    case Status::Malformed: return finish("Malformed", incomplete);
    case Status::Truncated:
        // Mapping rejects excessive caller limits without a field/page location.
        return finish("Truncated", result.bitOffset == CodecResult::absent ? invalid : incomplete);
    default: return finish("CodecError", ioError);
    }
}

const char* stopName(PrefixStop stop) {
    switch (stop) {
    case PrefixStop::BasicOnly: return "BasicOnly";
    case PrefixStop::SpecialManufacturer: return "SpecialManufacturer";
    case PrefixStop::OtherSelector: return "OtherSelector";
    case PrefixStop::StandardTemplate: return "StandardTemplate";
    default: return "Uninspected";
    }
}

template<class Raw>
void identityFields(const Raw& basic) {
    std::cout << ",\"modelNumber\":" << basic.modelNumber
              << ",\"versionLetterCode\":" << unsigned(basic.versionLetterCode)
              << ",\"versionNumber\":" << unsigned(basic.versionNumber)
              << ",\"serialNumber\":" << basic.serialNumber;
}

Exit inspectDraft(const RawFile& file, DraftRevision revision, DraftFraming framing) {
    // The caller supplies logical bytes directly. No published mapping applies.
    const auto bytes = file.original();
    const auto capacity = bytes.size * 8u;
    const auto bits = file.selection().validBits.value_or(capacity);
    std::cout << ",\"integrity\":\"Unchecked\",\"capacityBits\":" << capacity;
    if (bits > capacity) return diagnostic({Status::Truncated}, "mapping");
    std::cout << ",\"validBits\":" << bits;
    DraftBasicInspection basic{};
    const auto result = inspectDraftBasic(revision, framing, {bytes, bits}, basic);
    if (result.status != Status::Ok) return diagnostic(result, "draft-basic");

    const bool unknown = basic.remainder == Status::UnsupportedContent;
    std::cout << ",\"partial\":true,\"stop\":\"DraftBasic\",\"consumedBits\":" << basic.consumedBits
              << ",\"uninspectedBits\":" << bits - basic.consumedBits
              << ",\"raw\":{\"manufacturerId\":" << basic.raw.manufacturerId;
    identityFields(basic.raw);
    std::cout << "},\"unsupportedContent\":" << unknown;
    return finish("Ok", unknown ? unsupported : success);
}

Exit inspect(const RawFile& file) {
    const auto selection = file.selection();
    const auto size = file.original().size;
    const bool paged = selection.layout == Layout::Paged;
    std::unique_ptr<std::uint8_t[]> workspace;
    if (paged && size) {
        workspace.reset(new (std::nothrow) std::uint8_t[size]);
        if (!workspace) return fileError(FileStatus::NoMemory);
    }
    Bits logical{};
    const auto mapping = file.logical({workspace.get(), paged ? size : 0}, logical);
    const char* integrity = mapping.status == Status::ChecksumMismatch ? "Mismatch" :
                            paged && mapping.status == Status::Ok ? "Matched" : "Unchecked";
    std::cout << ",\"integrity\":\"" << integrity << '"';
    if (mapping.status != Status::Ok) return diagnostic(mapping, "mapping");

    // One immutable file and mapping for this invocation. The path stays in the CLI.
    RecordStamp owner{0, 0, 1};
    RecordProjection projection;
    const auto bound = projection.bind(owner, selection.edition, file.original(), logical);
    if (bound != Status::Ok) return diagnostic({bound}, "projection");
    Prefix prefix{};
    const auto result = projection.inspectPrefix(prefix);
    const auto* view = projection.current();
    if (!view) return diagnostic({Status::InvalidArgument}, "projection");
    const auto validBits = view->logical->validBits;
    std::cout << ",\"validBits\":" << validBits
              << ",\"capacityBits\":" << view->logical->bytes.size * 8u;
    if (paged) {
        const auto bytes = view->original.size;
        const PageSelection pages{StorageProfile::Whole1451_4, bytes, 0, bytes};
        CapacityPlan plan{};
        const auto status = planPagedStorage(view->edition, validBits, pages.pageCount(), plan);
        if (status != Status::Ok) return diagnostic({status}, "capacity");
        std::cout << ",\"physicalBytesRequired\":" << plan.physicalBytesRequired
                  << ",\"spareBits\":" << plan.freeWholeBytes * 8u + plan.freePartialBits;
    }
    if (result.status != Status::Ok) return diagnostic(result, "prefix");

    const auto remaining = validBits - view->inspectedBits;
    const auto& basic = prefix.basic;
    std::cout << ",\"partial\":true,\"stop\":\"" << stopName(prefix.stop)
              << "\",\"consumedBits\":" << view->inspectedBits
              << ",\"uninspectedBits\":" << remaining
              << ",\"raw\":{\"manufacturerId\":" << basic.manufacturerId;
    if (view->rawIdentity.size) identityFields(basic);
    if (prefix.stop == PrefixStop::OtherSelector || prefix.stop == PrefixStop::StandardTemplate)
        std::cout << ",\"selector\":" << unsigned(prefix.selector);
    if (prefix.stop == PrefixStop::StandardTemplate)
        std::cout << ",\"templateId\":" << unsigned(prefix.templateId)
                  << ",\"templateIdOutOfRange\":" << prefix.templateIdOutOfRange;
    std::cout << '}';
    const bool unknown = remaining || prefix.templateIdOutOfRange ||
                         prefix.stop == PrefixStop::SpecialManufacturer ||
                         prefix.stop == PrefixStop::OtherSelector;
    std::cout << ",\"unsupportedContent\":" << unknown;
    return finish("Ok", unknown ? unsupported : success);
}

Exit run(int argc, Arg const* argv) {
    if (argc == 2 && argument(argv[1]) == "--help") {
        std::cout << usage;
        return success;
    }
    std::cout << std::boolalpha << "{\"schema\":1";
    if (argc > 1 && argument(argv[1]) == "edit") return finish("UnsupportedEdit", unsupported);
    Options options;
    if (argc < 2 || !parse(argc, argv, options)) {
        std::cerr << usage;
        return finish("InvalidArgument", invalid);
    }
    std::cout << ",\"command\":\"" << options.command << '"';
    pathField("source", options.source);
    if (options.command == "inspect") {
        if (options.tag) {
            std::cout << ",\"edition\":\"" << options.tag->label << '"';
        } else {
            const auto draft = options.draft == DraftRevision::Draft0_9 ? "0.9" : "beta";
            const auto framing = options.framing == DraftFraming::WithPreamble ? "preamble" : "slice";
            std::cout << ",\"draft\":\"" << draft << "\",\"framing\":\"" << framing << '"';
        }
        std::cout << ",\"layout\":\"" << options.layout << "\",\"synthetic\":" << options.synthetic;
        if (options.selection.validBits)
            std::cout << ",\"requestedBits\":" << *options.selection.validBits;
    }
    RawFile source;
    const auto read = source.read(fs::u8path(options.source), maxBytes, options.selection);
    if (read != FileStatus::Ok) return fileError(read);
    std::cout << ",\"sourceBytes\":" << source.original().size;
    if (options.draft != DraftRevision::None)
        return inspectDraft(source, options.draft, options.framing);
    if (options.command == "inspect") return inspect(source);
    if (options.command == "diff") {
        pathField("other", options.other);
        RawFile other;
        const auto second = other.read(fs::u8path(options.other), maxBytes, {});
        if (second != FileStatus::Ok) return fileError(second);
        return compare(source.original(), other.original());
    }
    pathField("output", options.output);
    const auto status = source.exportOriginal(fs::u8path(options.output));
    return status == FileStatus::Ok ? finish("Exported", success) : fileError(status);
}
} // namespace

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
#else
int main(int argc, char** argv) {
#endif
    const auto result = run(argc, argv);
    return std::cout.flush() ? result : ioError;
}
