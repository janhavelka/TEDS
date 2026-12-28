// SPDX-License-Identifier: MIT
#pragma once
#include <optional>

namespace teds::ieee1451_4 {
/// Physical limits in degrees Celsius.
struct CelsiusRange {
    std::optional<double> minimum; ///< Lower temperature.
    std::optional<double> maximum; ///< Upper temperature.
};
} // namespace teds::ieee1451_4
