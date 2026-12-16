// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include <array>
#include <cstdio>
#include <limits>

namespace {
int failures = 0;
void check(bool condition, const char* message) {
    if (!condition) { std::fprintf(stderr, "FAIL: %s\n", message); ++failures; }
}
}
int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    // Independent byte construction using the public Basic TEDS bit map.
    // These synthetic raw fields do not claim a registered manufacturer.
    const std::array<std::uint8_t, 8> expected{{0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB}};
    BasicRaw raw{};
    check(decodeBasicRaw(expected.data(), expected.size(), raw) == Status::Ok, "raw decode");
    check(raw.manufacturerId == 0x1234u && raw.modelNumber == 0x2345u &&
          raw.versionLetterCode == 0x12u && raw.versionNumber == 0x2Au &&
          raw.serialNumber == 0xABCDEFu, "independent raw field values");
    std::array<std::uint8_t, 9> encoded{};
    encoded.fill(0x55u);
    check(encodeBasicRaw(raw, encoded.data(), encoded.size()) == Status::Ok, "raw encode");
    for (std::size_t i=0; i<expected.size(); ++i)
        check(encoded[i] == expected[i], "expected encoded byte");
    check(encoded[8] == 0x55u, "leave trailing bytes");
    const auto prior = encoded;
    raw.versionNumber = 64;
    check(encodeBasicRaw(raw, encoded.data(), encoded.size()) == Status::OutOfRange &&
          encoded == prior, "invalid field preserves image");
    check(decodeBasicRaw(expected.data(), 7, raw) == Status::Truncated &&
          raw.versionNumber == 64, "truncated decode preserves result");
    check(!isOrdinaryManufacturerId(16) && isOrdinaryManufacturerId(17) &&
          isOrdinaryManufacturerId(16381) && !isOrdinaryManufacturerId(16382),
          "ordinary manufacturer numeric boundaries");
    std::array<std::uint8_t,8> ones{}; ones.fill(0xFFu);
    check(decodeBasicRaw(ones.data(), ones.size(), raw) == Status::Ok &&
          raw.manufacturerId == 16383u && raw.modelNumber == 32767u &&
          raw.versionLetterCode == 31u && raw.versionNumber == 63u &&
          raw.serialNumber == 0xFFFFFFu, "preserve raw reserved fields");

    std::array<std::uint8_t,2> bits{{0xF0,0x0F}};
    std::uint64_t value=0;
    check(readUnsigned(bits.data(),bits.size(),4,8,value)==Status::Ok &&
          value==0xFFu, "cross-byte LSB read");
    check(writeUnsigned(bits.data(),bits.size(),4,8,0x5Au)==Status::Ok &&
          bits[0]==0xA0u && bits[1]==0x05u, "cross-byte write preserves neighbors");
    const auto before=bits;
    check(writeUnsigned(bits.data(),bits.size(),4,8,0x100u)==Status::OutOfRange &&
          bits==before, "unrepresentable write");
    check(writeUnsigned(bits.data(),bits.size(),15,2,3)==Status::Truncated &&
          bits==before, "truncated write");
    value=123;
    check(readUnsigned(bits.data(),bits.size(),std::numeric_limits<std::size_t>::max(),2,value)
          ==Status::OutOfRange && value==123, "offset overflow");
    check(readUnsigned(nullptr,0,0,1,value)==Status::InvalidArgument && value==123,
          "null read");
    check(readUnsigned(bits.data(),bits.size(),0,0,value)==Status::InvalidArgument,
          "zero width");
    check(readUnsigned(bits.data(),bits.size(),0,65,value)==Status::InvalidArgument,
          "width exceeds 64");
    std::array<std::uint8_t,8> wide{};
    check(writeUnsigned(wide.data(),wide.size(),0,64,UINT64_C(0xFEDCBA9876543210))
          ==Status::Ok && wide[0]==0x10u && wide[7]==0xFEu, "64-bit write");
    check(readUnsigned(wide.data(),wide.size(),0,64,value)==Status::Ok &&
          value==UINT64_C(0xFEDCBA9876543210), "64-bit read");

    const std::uint8_t fixed[]{1,2,3};
    std::uint8_t sum=0;
    check(checksum8(fixed,3,sum)==Status::Ok && sum==250u, "checksum independent sum");
    check(checksum8(nullptr,1,sum)==Status::InvalidArgument && sum==250u, "checksum invalid");
    bool valid=false;
    const std::uint8_t checked[]{250,1,2,3};
    check(checksum8Valid(checked,4,valid)==Status::Ok && valid, "checksum verification");

    Payload31 payload{};
    for (std::size_t i=0;i<payload.size();++i) payload[i]=static_cast<std::uint8_t>(i);
    Page32 page{};
    encodePage(payload,page);
    check(page[0]==0x2Fu && page[1]==0u && page[31]==30u, "page fixed checksum");
    Payload31 decoded{};
    check(decodePage(page,decoded)==Status::Ok && decoded==payload, "page decode");
    for (std::size_t i=0;i<page.size();++i) {
        auto damaged=page; damaged[i]^=1u;
        decoded.fill(0xCCu); const auto priorPayload=decoded;
        check(decodePage(damaged,decoded)==Status::ChecksumMismatch &&
              decoded==priorPayload, "corrupt page preserves payload");
    }
    encodeLegacyPage(expected,payload,page);
    check(page[0]==0x7Fu, "legacy checksum covers both regions");
    Logical39 logical{};
    check(decodeLegacyImage(expected,page,logical)==Status::Ok &&
          logical[0]==0x34u && logical[7]==0xABu &&
          logical[8]==0u && logical[38]==30u, "legacy logical placement");
    auto badApp=expected; badApp[0]^=1u;
    const auto priorLogical=logical;
    check(decodeLegacyImage(badApp,page,logical)==Status::ChecksumMismatch &&
          logical==priorLogical, "legacy application corruption");
    // Fixed synthetic image written out by hand, not produced by the encoder.
    // 1200 + 465 = 1665, low byte 129, so byte 0 is 127. See tests/README.md.
    const Page32 fixedPage{{0x7F,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,
                            20,21,22,23,24,25,26,27,28,29,30}};
    const Logical39 fixedLogical{{0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,
                                  0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,
                                  20,21,22,23,24,25,26,27,28,29,30}};
    check(page==fixedPage, "legacy encoder matches the fixed page");
    logical.fill(0xCCu);
    check(decodeLegacyImage(expected,fixedPage,logical)==Status::Ok &&
          logical==fixedLogical, "legacy fixed image decodes to all 39 bytes");
    for (std::size_t i=0;i<expected.size()+fixedPage.size();++i) {
        auto app=expected; auto damaged=fixedPage;
        if (i<app.size()) app[i]^=1u; else damaged[i-app.size()]^=1u;
        logical.fill(0xCCu); const auto untouched=logical;
        check(decodeLegacyImage(app,damaged,logical)==Status::ChecksumMismatch &&
              logical==untouched, "legacy corruption in either region preserves output");
    }

    CapacityPlan plan{};
    check(planPagedStorage(320,4,plan)==Status::Ok && plan.fits &&
          plan.logicalBytes==40u && plan.payloadBytes==124u &&
          plan.pagesRequired==2u && plan.freeWholeBytes==84u, "1-kbit bridge budget");
    check(planPagedStorage(320,16,plan)==Status::Ok && plan.fits &&
          plan.payloadBytes==496u && plan.freeWholeBytes==456u, "4-kbit bridge budget");
    check(planPagedStorage(992,4,plan)==Status::Ok && plan.fits &&
          plan.freeWholeBytes==0u, "exact payload");
    check(planPagedStorage(993,4,plan)==Status::Ok && !plan.fits &&
          plan.pagesRequired==5u, "one bit beyond capacity");
    check(planPagedStorage(0,0,plan)==Status::Ok && plan.fits &&
          plan.logicalBytes==0u, "empty budget");
    check(planPagedStorage(0,std::numeric_limits<std::size_t>::max(),plan)
          ==Status::OutOfRange && plan.logicalBytes==0u, "page count overflow");
    if (failures != 0) return 1;
    std::puts("TEDS foundation tests passed; no normative or hardware qualification.");
    return 0;
}
