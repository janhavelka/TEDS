// SPDX-License-Identifier: MIT
#pragma once
// Test-only A, A2, B and U. Include after the worksheet digests.
constexpr Type types[]{
    runtime::type({Kind::UnInt, 3}), runtime::type({Kind::UnInt, 5}),
    runtime::type({Kind::UnInt, 11}), runtime::type({Kind::UnInt, 32}),
    runtime::type({Kind::Control, 2}), runtime::type({Kind::UnInt, 4})
};
constexpr Field property(unsigned type, Role role) {
    Field f{Op::Stored, type};
    f.role = role;
    return f;
}
constexpr Field spool[]{property(0, Role::Id), property(1, Role::Cal)};
constexpr Field revised[]{property(1, Role::Id), property(0, Role::Cal)};
constexpr Field rail[]{property(2, Role::Omitted)};
constexpr Field thread[]{
    property(3, Role::Id), property(4, Role::Usr),
    {Op::Array, 1, Access::ReadOnly, 0, 4, {}, 0, 3}, property(5, Role::Cal)
};
constexpr std::uint32_t units[]{0};
constexpr Descriptor local{
    1, {edition, 1234, 30}, Origin::Reviewed, 1, {digestA, 32}, {spool, 2}, {types, 2}, {units, 1}, 5};
constexpr Descriptor replacement{
    1, {edition, 1234, 30}, Origin::Reviewed, 2, {digestA2, 32}, {revised, 2}, {types, 2}, {units, 1}, 5};
constexpr Descriptor foreign{
    1, {edition, 4321, 30}, Origin::Reviewed, 1, {digestB, 32}, {rail, 1}, {types, 3}, {units, 1}, 6};
constexpr Descriptor user{
    1, {edition, 16382, 30}, Origin::Reviewed, 1, {digestU, 32}, {thread, 4}, {types, 6}, {units, 1}, 7};
constexpr runtime::Pin pinA{{edition, 1234, 30}, 5, 1, {digestA, 32}};
constexpr runtime::Pin pinA2{{edition, 1234, 30}, 5, 2, {digestA2, 32}};
constexpr runtime::Pin pinB{{edition, 4321, 30}, 6, 1, {digestB, 32}};
constexpr runtime::Pin pinU{{edition, 16382, 30}, 7, 1, {digestU, 32}, 0, 15259};
