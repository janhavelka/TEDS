// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Prefix.h"
#include <optional>

namespace teds {
/// Live owner slot for one capture. Keep the slot alive at a stable address
/// through every projection check. Serialize checks and use with replacement.
/// Invalidate before changing either buffer or its interpretation. Never reuse
/// a triple while an earlier projection can be checked.
struct RecordStamp {
    std::uint64_t source{}; ///< Owner's source key, independent of labels and identity.
    std::uint64_t record{}; ///< Owner's record key within that source.
    std::uint64_t revision{}; ///< Unique capture revision. Zero invalidates the slot.
};

/// Evidence for one property. Missing never implies absence on the medium.
enum class PropertyState {
    Missing,   ///< No property supplied by the producer.
    Unknown,   ///< Evidence present but its meaning is unresolved.
    Ambiguous, ///< More than one interpretation remains.
    Lossy,     ///< Representation lost information.
    Exact      ///< Property available without conversion loss.
};

/// Read-only observation. Only original supports exact export. No record
/// encoder accepts this reduced view. Keep family details in the codec result.
struct RecordView {
    RecordStamp stamp{}; ///< Source, record and revision at binding.
    Edition edition{}; ///< Caller declaration, even for an opaque capture.
    Bytes original{}; ///< All captured bytes including padding and checksums.
    std::optional<Bits> logical{}; ///< Mapped input if supplied, including a zero-bit limit.
    std::size_t inspectedBits{}; ///< First uninspected logical bit, zero for opaque input.
    Bytes rawIdentity{}; ///< Exact identity bytes, empty without a complete raw identity.
    PropertyState identity{}; ///< Semantic identity, independent of the raw codes.
    PropertyState label{}; ///< Display name, never a source or identity key.
    PropertyState quantity{}; ///< Physical measurand.
    PropertyState units{}; ///< Units of the quantity.
    PropertyState direction{}; ///< Input or output relationship.
    PropertyState transform{}; ///< Conversion history.
    PropertyState precision{}; ///< Representation precision.
    PropertyState calibration{}; ///< Metadata only. Admission belongs to the consumer.
};

/// Checked borrow of an immutable original and its optional logical mapping.
/// The owner supplies matching inputs and keeps both stable until invalidation.
class RecordProjection {
public:
    /// Retain the original without interpretation for any edition. Nonempty
    /// spans require storage. An excessive logical extent returns Truncated.
    /// Failure preserves this projection. Success resets all inspected fields.
    [[nodiscard]] Status bind(RecordStamp& owner, Edition edition, Bytes original,
                              std::optional<Bits> logical = std::nullopt) noexcept {
        if (!owner.revision || (original.size && !original.data))
            return Status::InvalidArgument;
        if (logical) {
            if (logical->bytes.size && !logical->bytes.data) return Status::InvalidArgument;
            if (logical->validBits && (logical->validBits - 1u) / 8u >= logical->bytes.size)
                return Status::Truncated;
        }
        owner_ = &owner;
        view_ = {owner, edition, original, logical};
        return Status::Ok;
    }

    /// Null for an unbound, expired or replaced capture. Checks only the
    /// live slot. Use the result only within this serialized access, before
    /// any change to the projection or slot. Check again on each later use.
    [[nodiscard]] const RecordView* current() const & noexcept {
        return owner_ && owner_->revision == view_.stamp.revision &&
               owner_->source == view_.stamp.source && owner_->record == view_.stamp.record
                   ? &view_ : nullptr;
    }

    /// A temporary projection cannot outlive a pointer into it.
    const RecordView* current() const && = delete;

    /// Inspect once and project directly from the raw IEEE 1451.4-2004
    /// prefix. InvalidArgument for a stale binding, UnsupportedFormat without
    /// a logical mapping. Projection returns UnsupportedEdition for any
    /// other edition, including Iso21451_4_2010. Forward truncation unchanged.
    /// Failure preserves both outputs. No rounding or semantic validation.
    [[nodiscard]] CodecResult inspectPrefix(ieee1451_4::Prefix& prefix) noexcept {
        if (!current()) return {Status::InvalidArgument};
        if (!view_.logical) return {Status::UnsupportedFormat};
        if (view_.edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
        const auto result = ieee1451_4::inspectPrefixBits(view_.edition, *view_.logical, prefix);
        if (result.status != Status::Ok) return result;
        view_.inspectedBits = prefix.consumedBits;
        view_.identity = PropertyState::Unknown;
        if (prefix.stop != ieee1451_4::PrefixStop::SpecialManufacturer)
            view_.rawIdentity = {view_.logical->bytes.data, 8}; // Complete raw Basic, Tables 2 and 3.
        return result;
    }

private:
    const RecordStamp* owner_{};
    RecordView view_{};
};
} // namespace teds
