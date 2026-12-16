# SPDX-License-Identifier: MIT
# Build outside the library project. Run each executable using its own CTest.
cmake_minimum_required(VERSION 3.16)
function(run)
    execute_process(COMMAND ${ARGV} RESULT_VARIABLE rc)
    if(NOT rc STREQUAL "0")
        message(FATAL_ERROR "Consumer command failed: ${ARGV}")
    endif()
endfunction()
set(settings -G "${GENERATOR}" "-DCMAKE_CXX_COMPILER=${COMPILER}" -DCMAKE_BUILD_TYPE=Release
             "-DCMAKE_CXX_FLAGS=${FLAGS}" -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF)
run("${CMAKE_COMMAND}" -S "${ROOT}" -B "${WORK}/lib" ${settings} -DTEDS_INSTALL=ON)
run("${CMAKE_COMMAND}" --build "${WORK}/lib" --config Release)
run("${CMAKE_COMMAND}" --install "${WORK}/lib" --config Release --prefix "${WORK}/prefix")
foreach(provider subdirectory sources package disabled)
    set(dir "${WORK}/${provider}")
    set(options "-DPROVIDER=${provider}")
    if(provider STREQUAL "disabled" OR provider STREQUAL "package")
        list(APPEND options "-DTEDS_ROOT=${WORK}/absent")
    endif()
    if(provider STREQUAL "package")
        # No fallback to a user or system package, even on a repeated configure.
        list(APPEND options "-DTEDS_PACKAGE_PREFIX=${WORK}/prefix")
    endif()
    run("${CMAKE_COMMAND}" -S "${ROOT}/examples/consumer" -B "${dir}" ${settings} ${options})
    run("${CMAKE_COMMAND}" --build "${dir}" --config Release)
    run("${CMAKE_COMMAND}" -E chdir "${dir}" "${CMAKE_CTEST_COMMAND}" -C Release --output-on-failure
        --no-tests=error)
endforeach()
