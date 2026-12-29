# SPDX-License-Identifier: MIT
# Exercise the same selector as the IDF component without needing the SDK.
if(DEFINED TRY_CASE)
    include("${CMAKE_CURRENT_LIST_DIR}/../examples/onewire-bench/Select.cmake")
    teds_select_observation(unavailable "${TRY_CASE}" "${TRY_PROFILE}")
    return()
endif()

function(reject case_id profile reason)
    execute_process(COMMAND "${CMAKE_COMMAND}" "-DTRY_CASE=${case_id}" "-DTRY_PROFILE=${profile}"
        -P "${CMAKE_CURRENT_LIST_FILE}" RESULT_VARIABLE status ERROR_VARIABLE error)
    if(status EQUAL 0 OR NOT error MATCHES "${reason}")
        message(FATAL_ERROR "Unexpected selector result for ${case_id}/${profile}: ${error}")
    endif()
endfunction()

foreach(case_id "" 63 65 062)
    reject("${case_id}" Ds2431A2Plus "Select ordinary read case 62 or 64")
endforeach()
foreach(profile "" Ds2431Unmarked Ds24b33A Ds2430a)
    reject(64 "${profile}" "Select Ds2431A2Plus or original Ds24b33")
endforeach()
