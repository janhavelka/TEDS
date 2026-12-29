# SPDX-License-Identifier: MIT
# Optional ESP-IDF component for a board owner's serialized observation task.
idf_component_register(SRCS Observation.cpp INCLUDE_DIRS . REQUIRES onewire)
include("${CMAKE_CURRENT_LIST_DIR}/Select.cmake")
teds_select_observation(${COMPONENT_LIB} "${TEDS_BENCH_CASE}" "${TEDS_BENCH_PROFILE}")
target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_17)
