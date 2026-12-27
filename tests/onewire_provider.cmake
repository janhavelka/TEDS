# SPDX-License-Identifier: MIT
# Require the intended refusal, not merely a nonzero configure exit.
function(reject name option expected)
    execute_process(COMMAND "${CMAKE_COMMAND}" -G "${GENERATOR}"
        -S "${ROOT}/tests/onewire_client" -B "${WORK}/${name}"
        "-DROOT=${ROOT}" "-Dprovider=${PROVIDER}" "-DCMAKE_CXX_COMPILER=${COMPILER}" "${option}"
        RESULT_VARIABLE code ERROR_VARIABLE error)
    if(code EQUAL 0 OR NOT error MATCHES "${expected}")
        message(FATAL_ERROR "${name} expected ${expected}, got ${code}: ${error}")
    endif()
endfunction()
reject(pin "-DTEDS_ONEWIRE_REVISION=033b45dd6d2607fa70d157b352c6d26ad50d9b41"
       "Conflicting OneWireEEPROM revision")
reject(duplicate "-DDUPLICATE=ON" "Duplicate OneWireEEPROM provider")
