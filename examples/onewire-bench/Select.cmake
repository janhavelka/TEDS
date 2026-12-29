# SPDX-License-Identifier: MIT
function(teds_select_observation target case_id profile)
    if(NOT ("${case_id}" STREQUAL "62" OR "${case_id}" STREQUAL "64"))
        message(FATAL_ERROR "Select ordinary read case 62 or 64")
    endif()
    if(NOT ("${profile}" STREQUAL "Ds2431A2Plus" OR "${profile}" STREQUAL "Ds24b33"))
        message(FATAL_ERROR "Select Ds2431A2Plus or original Ds24b33")
    endif()
    target_compile_definitions(${target} PRIVATE
        TEDS_BENCH_CASE=${case_id} TEDS_BENCH_PROFILE=${profile})
endfunction()
