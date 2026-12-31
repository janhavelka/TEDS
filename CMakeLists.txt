cmake_minimum_required(VERSION 3.16)
include("${CMAKE_CURRENT_LIST_DIR}/cmake/TEDSSources.cmake")

if(COMMAND idf_component_register)
    idf_component_register(SRCS ${TEDS_SOURCES} INCLUDE_DIRS "${TEDS_INCLUDE_DIR}")
    target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_17)
    return()
endif()

project(TEDS LANGUAGES CXX)
add_library(teds STATIC ${TEDS_SOURCES})
add_library(TEDS::teds ALIAS teds)
target_include_directories(teds PUBLIC "$<BUILD_INTERFACE:${TEDS_INCLUDE_DIR}>")
target_compile_features(teds PUBLIC cxx_std_17)

option(TEDS_BUILD_TESTS "Build portable foundation tests" OFF)
option(TEDS_BUILD_EXAMPLES "Build offline examples and native inspector" OFF)
option(TEDS_INSTALL "Install headers and a relocatable CMake package" OFF)
option(TEDS_BUILD_ONEWIRE_ADAPTER "Build the optional region adapter contract" OFF)
if(TEDS_INSTALL)
    include(GNUInstallDirs)
endif()
if(TEDS_ONEWIRE_ROOT OR TEDS_ONEWIRE_REVISION)
    if(NOT TEDS_BUILD_ONEWIRE_ADAPTER OR NOT IS_ABSOLUTE "${TEDS_ONEWIRE_ROOT}")
        message(FATAL_ERROR "Select TEDS_BUILD_ONEWIRE_ADAPTER and an absolute TEDS_ONEWIRE_ROOT")
    endif()
    include(adapters/onewire/cmake/Provider.cmake)
    teds_check_provider("${TEDS_ONEWIRE_ROOT}" "${TEDS_ONEWIRE_REVISION}")
    if(TARGET OneWireEEPROM OR TARGET OneWireEEPROM::OneWireEEPROM)
        message(FATAL_ERROR "Duplicate OneWireEEPROM provider")
    endif()
    add_subdirectory("${TEDS_ONEWIRE_ROOT}" onewire-provider EXCLUDE_FROM_ALL)
endif()
if(TEDS_BUILD_ONEWIRE_ADAPTER)
    add_subdirectory(adapters/onewire)
endif()
if(TEDS_INSTALL)
    include(CMakePackageConfigHelpers)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                 "${CMAKE_CURRENT_SOURCE_DIR}/library.json" "${TEDS_INCLUDE_DIR}/TEDS/Version.h")
    file(STRINGS "${TEDS_INCLUDE_DIR}/TEDS/Version.h" teds_version_line
         REGEX "^inline constexpr char VERSION")
    if(NOT teds_version_line MATCHES [=["(([0-9]+\.[0-9]+\.[0-9]+)([-+][^"]+)?)"]=])
        message(FATAL_ERROR "Missing package version in include/TEDS/Version.h")
    endif()
    set(TEDS_VERSION "${CMAKE_MATCH_1}")
    set(TEDS_NUMERIC_VERSION "${CMAKE_MATCH_2}")
    set(teds_compatibility SameMajorVersion)
    if(TEDS_NUMERIC_VERSION VERSION_LESS 1)
        set(teds_compatibility SameMinorVersion)
    endif()
    set(teds_package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/TEDS")
    write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/TEDSNumericVersion.cmake"
        VERSION "${TEDS_NUMERIC_VERSION}" COMPATIBILITY ${teds_compatibility})
    configure_file(cmake/TEDSConfigVersion.cmake.in TEDSConfigVersion.cmake @ONLY)
    configure_file(cmake/TEDSConfig.cmake.in TEDSConfig.cmake @ONLY)
    target_include_directories(teds PUBLIC "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
    install(TARGETS teds EXPORT TEDSTargets ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")
    # CMake 3.16 predates string(JSON). Read the checked export.include list
    # shipped in both archives so local files never enter the installation.
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/library.json" teds_manifest)
    string(REGEX MATCH "\"export\"[ \t\r\n]*:[ \t\r\n]*\\{[ \t\r\n]*\"include\"[ \t\r\n]*:[ \t\r\n]*\\[([^]]*)\\]"
           teds_exports "${teds_manifest}")
    string(REGEX MATCHALL [=["include/TEDS/[^"]+\.h(pp)?"]=] teds_headers "${CMAKE_MATCH_1}")
    if(NOT teds_headers)
        message(FATAL_ERROR "Missing public headers in library.json export.include")
    endif()
    foreach(entry IN LISTS teds_headers)
        string(REPLACE "\"" "" header "${entry}")
        if(header MATCHES "/\\." OR IS_SYMLINK "${CMAKE_CURRENT_SOURCE_DIR}/${header}")
            message(FATAL_ERROR "Invalid public header: ${header}")
        endif()
        get_filename_component(folder "${header}" DIRECTORY)
        string(REGEX REPLACE "^include/" "" folder "${folder}")
        install(FILES "${header}" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${folder}")
    endforeach()
    install(EXPORT TEDSTargets NAMESPACE TEDS:: DESTINATION "${teds_package_dir}")
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/TEDSConfig.cmake"
                  "${CMAKE_CURRENT_BINARY_DIR}/TEDSConfigVersion.cmake"
                  "${CMAKE_CURRENT_BINARY_DIR}/TEDSNumericVersion.cmake"
            DESTINATION "${teds_package_dir}")
    install(FILES LICENSE DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/TEDS")
endif()
if(NOT CMAKE_CROSSCOMPILING AND (TEDS_BUILD_EXAMPLES OR TEDS_BUILD_TESTS))
    add_executable(teds_inspect examples/host/inspect.cpp examples/host/RawFile.cpp)
    target_link_libraries(teds_inspect PRIVATE TEDS::teds)
    add_executable(teds_bench_decode examples/onewire-bench/Decode.cpp)
    target_link_libraries(teds_bench_decode PRIVATE TEDS::teds)
    add_executable(teds_port examples/port/local.cpp examples/port/Owner.cpp)
    target_link_libraries(teds_port PRIVATE TEDS::teds)
    add_executable(teds_remote examples/port/remote.cpp)
    target_compile_features(teds_remote PRIVATE cxx_std_17)
    if(MINGW)
        target_link_options(teds_inspect PRIVATE -municode)
    endif()
endif()
if(TEDS_BUILD_TESTS)
    enable_testing()
    if(TEDS_BUILD_ONEWIRE_ADAPTER)
        add_executable(teds_region_tests tests/test_region.cpp)
        target_link_libraries(teds_region_tests PRIVATE TEDS::onewire)
        add_test(NAME teds_region COMMAND teds_region_tests)
    endif()
    add_executable(teds_tests tests/test_foundation.cpp)
    target_link_libraries(teds_tests PRIVATE TEDS::teds)
    add_test(NAME teds_foundation COMMAND teds_tests)
    add_executable(teds_register_tests tests/test_application_register.cpp)
    target_link_libraries(teds_register_tests PRIVATE TEDS::teds)
    add_test(NAME teds_application_register COMMAND teds_register_tests)
    add_executable(teds_node_tests tests/test_node_image.cpp)
    target_link_libraries(teds_node_tests PRIVATE TEDS::teds)
    add_test(NAME teds_node_image COMMAND teds_node_tests)
    add_executable(teds_identity_tests tests/test_identity.cpp)
    target_link_libraries(teds_identity_tests PRIVATE TEDS::teds)
    add_test(NAME teds_identity COMMAND teds_identity_tests)
    add_executable(teds_draft_tests tests/test_draft_basic.cpp)
    target_link_libraries(teds_draft_tests PRIVATE TEDS::teds)
    add_test(NAME teds_draft_basic COMMAND teds_draft_tests)
    add_executable(teds_reader_tests tests/test_reader.cpp)
    target_link_libraries(teds_reader_tests PRIVATE TEDS::teds)
    add_test(NAME teds_reader COMMAND teds_reader_tests)
    add_executable(teds_projection_tests tests/test_projection.cpp)
    target_link_libraries(teds_projection_tests PRIVATE TEDS::teds)
    add_test(NAME teds_projection COMMAND teds_projection_tests)
    add_executable(teds_boundary_tests tests/test_boundaries.cpp)
    option(TEDS_TEST_REQUIRE_32_BIT "Require 32-bit size_t in boundary tests" OFF)
    if(TEDS_TEST_REQUIRE_32_BIT)
        target_compile_definitions(teds_boundary_tests PRIVATE TEDS_TEST_REQUIRE_32_BIT)
    endif()
    target_link_libraries(teds_boundary_tests PRIVATE TEDS::teds)
    add_test(NAME teds_boundaries COMMAND teds_boundary_tests)
    add_executable(teds_scalar_tests tests/test_scalar.cpp)
    target_include_directories(teds_scalar_tests PRIVATE src)
    target_link_libraries(teds_scalar_tests PRIVATE TEDS::teds)
    add_test(NAME teds_scalar COMMAND teds_scalar_tests)
    add_executable(teds_section_tests tests/test_sections.cpp)
    target_include_directories(teds_section_tests PRIVATE src)
    target_link_libraries(teds_section_tests PRIVATE TEDS::teds)
    add_test(NAME teds_sections COMMAND teds_section_tests)
    add_executable(teds_descriptor_tests tests/test_descriptor.cpp)
    target_include_directories(teds_descriptor_tests PRIVATE src)
    target_link_libraries(teds_descriptor_tests PRIVATE TEDS::teds)
    add_test(NAME teds_descriptor COMMAND teds_descriptor_tests)
    add_executable(teds_mixed_tests tests/test_mixed_audit.cpp)
    target_include_directories(teds_mixed_tests PRIVATE src)
    target_link_libraries(teds_mixed_tests PRIVATE TEDS::teds)
    add_test(NAME teds_mixed_audit COMMAND teds_mixed_tests)
    add_executable(teds_embedded_tests tests/test_embedded.cpp)
    target_include_directories(teds_embedded_tests PRIVATE examples/consumer/src src)
    target_link_libraries(teds_embedded_tests PRIVATE TEDS::teds)
    add_test(NAME teds_embedded COMMAND teds_embedded_tests)
    if(NOT CMAKE_CROSSCOMPILING)
        add_executable(teds_file_tests tests/test_raw_file.cpp examples/host/RawFile.cpp)
        target_include_directories(teds_file_tests PRIVATE examples/host)
        target_link_libraries(teds_file_tests PRIVATE TEDS::teds)
        add_test(NAME teds_raw_file COMMAND teds_file_tests)
        if(TEDS_BUILD_ONEWIRE_ADAPTER)
            add_executable(teds_storage_routes tests/test_storage_routes.cpp examples/host/RawFile.cpp)
            target_include_directories(teds_storage_routes PRIVATE examples/host)
            target_link_libraries(teds_storage_routes PRIVATE TEDS::onewire)
            add_test(NAME teds_storage_routes COMMAND teds_storage_routes)
            if(TEDS_ONEWIRE_ROOT)
                teds_check_provider("${TEDS_ONEWIRE_ROOT}" "${TEDS_ONEWIRE_REVISION}" TESTS)
                add_executable(teds_onewire_read tests/test_onewire_read.cpp)
                include(examples/onewire-bench/Select.cmake)
                add_test(NAME teds_bench_selection COMMAND "${CMAKE_COMMAND}" -P
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/bench_selection.cmake")
                add_library(teds_bench_bus STATIC "${TEDS_ONEWIRE_ROOT}/tests/support/FakeBus.cpp")
                target_include_directories(teds_bench_bus PUBLIC "${TEDS_ONEWIRE_ROOT}/tests/support")
                target_link_libraries(teds_bench_bus PUBLIC TEDS::onewire)
                function(teds_add_bench_test client)
                    add_executable(${client} tests/test_bench_observation.cpp
                        examples/onewire-bench/Observation.cpp)
                    target_include_directories(${client} PRIVATE examples/onewire-bench)
                    target_link_libraries(${client} PRIVATE teds_bench_bus)
                    add_test(NAME ${client} COMMAND ${client})
                endfunction()
                function(teds_record_bench_image client selection)
                    set(stamp_script "${CMAKE_CURRENT_SOURCE_DIR}/tests/bench_image.cmake")
                    set_property(TARGET ${client} APPEND PROPERTY LINK_DEPENDS "${stamp_script}")
                    add_custom_command(TARGET ${client} POST_BUILD
                        COMMAND "${CMAKE_COMMAND}" "-DIMAGE=$<TARGET_FILE:${client}>"
                            "-DSELECTION=${selection}" -P "${stamp_script}" VERBATIM)
                endfunction()
                teds_record_bench_image(teds_bench_decode decoder)
                set(bench_clients teds_bench_observation)
                teds_add_bench_test(teds_bench_observation)
                target_compile_definitions(teds_bench_observation PRIVATE TEDS_BENCH_HOST_MATRIX)
                foreach(case_id 62 64)
                    foreach(profile Ds2431A2Plus Ds24b33)
                        set(client teds_bench_${case_id}_${profile})
                        teds_add_bench_test(${client})
                        teds_select_observation(${client} "${case_id}" "${profile}")
                        teds_record_bench_image(${client} "${case_id} ${profile} ${TEDS_ONEWIRE_REVISION}")
                        list(APPEND bench_clients ${client})
                    endforeach()
                endforeach()
                add_custom_target(teds_bench_checks DEPENDS ${bench_clients} teds_bench_decode)
                foreach(client teds_onewire_read teds_storage_routes)
                    target_sources(${client} PRIVATE "${TEDS_ONEWIRE_ROOT}/tests/support/FakeBus.cpp")
                    target_include_directories(${client} PRIVATE "${TEDS_ONEWIRE_ROOT}/tests/support")
                endforeach()
                target_compile_definitions(teds_storage_routes PRIVATE TEDS_TEST_ONEWIRE_READER)
                target_link_libraries(teds_onewire_read PRIVATE TEDS::onewire)
                add_test(NAME teds_onewire_read COMMAND teds_onewire_read)
                add_test(NAME teds_onewire_provider COMMAND "${CMAKE_COMMAND}"
                    "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}" "-DPROVIDER=${TEDS_ONEWIRE_ROOT}"
                    "-DWORK=${CMAKE_CURRENT_BINARY_DIR}/provider-check"
                    "-DGENERATOR=${CMAKE_GENERATOR}" "-DCOMPILER=${CMAKE_CXX_COMPILER}"
                    -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/onewire_provider.cmake")
            endif()
        endif()
        find_package(Python3 3.9 REQUIRED COMPONENTS Interpreter)
        add_test(NAME teds_hil COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_hil.py")
        add_test(NAME teds_bench_replay COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_bench_replay.py" "$<TARGET_FILE:teds_bench_decode>")
        if(TARGET teds_bench_observation)
            add_test(NAME teds_bench_route COMMAND "${Python3_EXECUTABLE}" -B
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_bench_route.py"
                "$<TARGET_FILE:teds_bench_observation>" "$<TARGET_FILE_DIR:teds_bench_decode>"
                "$<TARGET_FILE:teds_bench_62_Ds2431A2Plus>" "$<TARGET_FILE:teds_bench_62_Ds24b33>"
                "$<TARGET_FILE:teds_bench_64_Ds2431A2Plus>" "$<TARGET_FILE:teds_bench_64_Ds24b33>")
            add_test(NAME teds_bench_attended COMMAND "${Python3_EXECUTABLE}" -B
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_bench_attended.py"
                "$<TARGET_FILE_DIR:teds_bench_decode>")
            set_tests_properties(teds_bench_attended PROPERTIES TIMEOUT 60)
        endif()
        if(TARGET teds_bench_observation AND CMAKE_INTERPROCEDURAL_OPTIMIZATION AND CMAKE_NM)
            foreach(client IN LISTS bench_clients)
                string(REPLACE "teds_bench_observation" "teds_bench" prefix "${client}")
                add_test(NAME ${prefix}_link COMMAND "${Python3_EXECUTABLE}" -B
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_bench_link.py"
                    "${CMAKE_NM}" "$<TARGET_FILE:${client}>")
            endforeach()
        endif()
        set(bridge_vectors "${CMAKE_CURRENT_BINARY_DIR}/bridge_vectors.inc")
        add_custom_command(OUTPUT "${bridge_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_bridge_vectors.py"
                    "${bridge_vectors}"
            DEPENDS tests/check_bridge_vectors.py tests/fixtures/bridge-33-v1.json VERBATIM)
        add_executable(teds_bridge_tests tests/test_bridge_33.cpp "${bridge_vectors}")
        target_include_directories(teds_bridge_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_bridge_tests PRIVATE TEDS::teds)
        add_test(NAME teds_bridge_33 COMMAND teds_bridge_tests)
        set(current_loop_vectors "${CMAKE_CURRENT_BINARY_DIR}/current_loop_vectors.inc")
        add_custom_command(OUTPUT "${current_loop_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_current_loop_vectors.py"
                    "${current_loop_vectors}"
            DEPENDS tests/check_current_loop_vectors.py tests/fixtures/current-loop-31-v1.json VERBATIM)
        add_executable(teds_current_loop_tests tests/test_current_loop_31.cpp "${current_loop_vectors}")
        target_include_directories(teds_current_loop_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_current_loop_tests PRIVATE TEDS::teds)
        add_test(NAME teds_current_loop_31 COMMAND teds_current_loop_tests)
        set(voltage_vectors "${CMAKE_CURRENT_BINARY_DIR}/voltage_vectors.inc")
        add_custom_command(OUTPUT "${voltage_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_voltage_vectors.py"
                    "${voltage_vectors}"
            DEPENDS tests/check_voltage_vectors.py tests/fixtures/voltage-30-v1.json VERBATIM)
        add_executable(teds_voltage_tests tests/test_voltage_30.cpp "${voltage_vectors}")
        target_include_directories(teds_voltage_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_voltage_tests PRIVATE TEDS::teds)
        add_test(NAME teds_voltage_30 COMMAND teds_voltage_tests)
        set(motion_vectors "${CMAKE_CURRENT_BINARY_DIR}/motion.inc")
        add_custom_command(OUTPUT "${motion_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_displacement_strain_vectors.py"
                    "${motion_vectors}"
            DEPENDS tests/check_displacement_strain_vectors.py tests/fixtures/displacement-strain-v1.json
            VERBATIM)
        add_executable(teds_motion_tests tests/test_displacement_strain.cpp "${motion_vectors}")
        target_include_directories(teds_motion_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_motion_tests PRIVATE TEDS::teds)
        add_test(NAME teds_displacement_strain COMMAND teds_motion_tests)

        set(temperature_vectors "${CMAKE_CURRENT_BINARY_DIR}/temperature.inc")
        add_custom_command(OUTPUT "${temperature_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_temperature_vectors.py"
                    "${temperature_vectors}"
            DEPENDS tests/check_temperature_vectors.py tests/fixtures/temperature-36-38-v1.json
            VERBATIM)
        add_executable(teds_temperature_tests tests/test_temperature.cpp "${temperature_vectors}")
        target_include_directories(teds_temperature_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_temperature_tests PRIVATE TEDS::teds)
        add_test(NAME teds_temperature COMMAND teds_temperature_tests)

        set(dynamic_force_vectors "${CMAKE_CURRENT_BINARY_DIR}/dynamic_force.inc")
        add_custom_command(OUTPUT "${dynamic_force_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_dynamic_force_vectors.py"
                    "${dynamic_force_vectors}"
            DEPENDS tests/check_dynamic_force_vectors.py tests/fixtures/dynamic-force-v1.json
            VERBATIM)
        add_executable(teds_dynamic_force_tests tests/test_dynamic_force.cpp "${dynamic_force_vectors}")
        target_include_directories(teds_dynamic_force_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_dynamic_force_tests PRIVATE TEDS::teds)
        add_test(NAME teds_dynamic_force COMMAND teds_dynamic_force_tests)

        set(acoustic_vectors "${CMAKE_CURRENT_BINARY_DIR}/acoustic.inc")
        add_custom_command(OUTPUT "${acoustic_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_acoustic_vectors.py"
                    "${acoustic_vectors}"
            DEPENDS tests/check_acoustic_vectors.py tests/fixtures/acoustic-27-29-v1.json
            VERBATIM)
        add_executable(teds_acoustic_tests tests/test_acoustic.cpp "${acoustic_vectors}")
        target_include_directories(teds_acoustic_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_acoustic_tests PRIVATE TEDS::teds)
        add_test(NAME teds_acoustic COMMAND teds_acoustic_tests)

        set(passive_vectors "${CMAKE_CURRENT_BINARY_DIR}/passive_vectors.inc")
        add_custom_command(OUTPUT "${passive_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_resistance_divider_vectors.py"
                    "${passive_vectors}"
            DEPENDS tests/check_resistance_divider_vectors.py tests/fixtures/resistance-divider-v1.json
                    tests/fixtures/voltage-30-v1.json VERBATIM)
        add_executable(teds_passive_tests tests/test_resistance_divider.cpp "${passive_vectors}")
        target_include_directories(teds_passive_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_passive_tests PRIVATE TEDS::teds)
        add_test(NAME teds_resistance_divider COMMAND teds_passive_tests)
        set(table_vectors "${CMAKE_CURRENT_BINARY_DIR}/calibration_table_vectors.inc")
        add_custom_command(OUTPUT "${table_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_calibration_table_vectors.py"
                    "${table_vectors}"
            DEPENDS tests/check_calibration_table_vectors.py tests/fixtures/calibration-table-40-v1.json
                    tests/fixtures/voltage-30-v1.json VERBATIM)
        add_executable(teds_table_tests tests/test_calibration_table_40.cpp "${table_vectors}")
        target_include_directories(teds_table_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_table_tests PRIVATE TEDS::teds)
        add_test(NAME teds_calibration_table_40 COMMAND teds_table_tests)
        set(polynomial_vectors "${CMAKE_CURRENT_BINARY_DIR}/polynomial_vectors.inc")
        add_custom_command(OUTPUT "${polynomial_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_polynomial_vectors.py"
                    "${polynomial_vectors}"
            DEPENDS tests/check_polynomial_vectors.py tests/fixtures/polynomial-41-v1.json
                    tests/fixtures/voltage-30-v1.json VERBATIM)
        add_executable(teds_polynomial_tests tests/test_polynomial_41.cpp "${polynomial_vectors}")
        target_include_directories(teds_polynomial_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_polynomial_tests PRIVATE TEDS::teds)
        add_test(NAME teds_polynomial_41 COMMAND teds_polynomial_tests)

        set(frequency_vectors "${CMAKE_CURRENT_BINARY_DIR}/frequency_vectors.inc")
        add_custom_command(OUTPUT "${frequency_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_frequency_vectors.py"
                    "${frequency_vectors}"
            DEPENDS tests/check_frequency_vectors.py tests/fixtures/frequency-response-42-v1.json
                    tests/fixtures/voltage-30-v1.json tests/fixtures/calibration-table-40-v1.json VERBATIM)
        add_executable(teds_frequency_tests tests/test_frequency_42.cpp "${frequency_vectors}")
        target_include_directories(teds_frequency_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_frequency_tests PRIVATE TEDS::teds)
        add_test(NAME teds_frequency_42 COMMAND teds_frequency_tests)
        # Compile the record caller once, then vary only its linked catalogue.
        set(sensor_audit "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_sensor_audit.py")
        set(sensor_inputs "${CMAKE_CURRENT_BINARY_DIR}/sensor_audit.inc")
        add_custom_command(OUTPUT "${sensor_inputs}"
            COMMAND "${Python3_EXECUTABLE}" -B "${sensor_audit}" --generate "${sensor_inputs}"
            DEPENDS "${sensor_audit}" tests/fixtures/first-sensors-v1.json
                    tests/fixtures/bridge-33-v1.json tests/fixtures/current-loop-31-v1.json
                    tests/fixtures/voltage-30-v1.json VERBATIM)
        add_library(teds_sensor_caller OBJECT tests/test_sensor_audit.cpp "${sensor_inputs}")
        target_include_directories(teds_sensor_caller PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_sensor_caller PRIVATE TEDS::teds)
        set(sensor_link_check)
        foreach(client teds_bridge_only teds_first_sensors)
            add_executable(${client} tests/sensor_selection.cpp)
            target_include_directories(${client} PRIVATE src)
            target_link_libraries(${client} PRIVATE teds_sensor_caller TEDS::teds)
            if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux" OR MINGW)
                target_link_options(${client} PRIVATE "-Wl,-Map,$<TARGET_FILE:${client}>.map")
                set(sensor_link_check --nm "${CMAKE_NM}")
            endif()
        endforeach()
        target_compile_definitions(teds_first_sensors PRIVATE TEDS_TEST_ALL_SENSORS)
        add_test(NAME teds_first_sensor_audit COMMAND "${Python3_EXECUTABLE}" -B "${sensor_audit}"
            --compare "$<TARGET_FILE:teds_bridge_only>" "$<TARGET_FILE:teds_first_sensors>" ${sensor_link_check})
        add_executable(teds_sensor_chain tests/test_sensor_chain.cpp)
        target_include_directories(teds_sensor_chain PRIVATE src)
        target_link_libraries(teds_sensor_chain PRIVATE TEDS::teds)
        add_test(NAME teds_sensor_chain COMMAND teds_sensor_chain)
        set(scalar_vectors "${CMAKE_CURRENT_BINARY_DIR}/scalar_vectors.inc")
        add_custom_command(OUTPUT "${scalar_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/scalar_vectors.py"
                    "${scalar_vectors}"
            DEPENDS tests/scalar_vectors.py tests/fixtures/scalar-binding-v1.json VERBATIM)
        add_executable(teds_binding_tests tests/test_scalar_binding.cpp "${scalar_vectors}")
        target_include_directories(teds_binding_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_binding_tests PRIVATE TEDS::teds)
        add_test(NAME teds_scalar_binding COMMAND teds_binding_tests)
        set(selector_vectors "${CMAKE_CURRENT_BINARY_DIR}/selector_vectors.inc")
        add_custom_command(OUTPUT "${selector_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/selector_vectors.py"
                    "${selector_vectors}"
            DEPENDS tests/selector_vectors.py tests/fixtures/selector-binding-v1.json VERBATIM)
        add_executable(teds_selector_tests tests/test_selector_binding.cpp "${selector_vectors}")
        target_include_directories(teds_selector_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_selector_tests PRIVATE TEDS::teds)
        add_test(NAME teds_selector_binding COMMAND teds_selector_tests)
        set(runtime_vectors "${CMAKE_CURRENT_BINARY_DIR}/runtime_vectors.inc")
        add_custom_command(OUTPUT "${runtime_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/runtime_vectors.py"
                    "${runtime_vectors}"
            DEPENDS tests/runtime_vectors.py tests/fixtures/runtime-binding-v1.json
                    tests/fixtures/selector-binding-v1.json VERBATIM)
        add_executable(teds_runtime_tests tests/test_runtime_binding.cpp "${runtime_vectors}")
        target_include_directories(teds_runtime_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_runtime_tests PRIVATE TEDS::teds)
        add_test(NAME teds_runtime_binding COMMAND teds_runtime_tests)
        set(extension_vectors "${CMAKE_CURRENT_BINARY_DIR}/extension_vectors.inc")
        add_custom_command(OUTPUT "${extension_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/extension_vectors.py"
                    "${extension_vectors}"
            DEPENDS tests/extension_vectors.py tests/fixtures/extensions-user-data-v1.json VERBATIM)
        add_executable(teds_extension_tests tests/test_extensions.cpp "${extension_vectors}")
        target_include_directories(teds_extension_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_extension_tests PRIVATE TEDS::teds)
        add_test(NAME teds_extensions COMMAND teds_extension_tests)
        set(sizing_vectors "${CMAKE_CURRENT_BINARY_DIR}/sizing_vectors.inc")
        add_custom_command(OUTPUT "${sizing_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/sizing_vectors.py"
                    "${sizing_vectors}"
            DEPENDS tests/sizing_vectors.py tests/extension_vectors.py
                    tests/fixtures/record-sizing-v1.json tests/fixtures/extensions-user-data-v1.json
                    tests/fixtures/first-sensors-v1.json VERBATIM)
        add_executable(teds_sizing_tests tests/test_sizing.cpp "${sizing_vectors}")
        target_include_directories(teds_sizing_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_sizing_tests PRIVATE TEDS::teds)
        add_test(NAME teds_record_sizing COMMAND teds_sizing_tests)
        set(edit_vectors "${CMAKE_CURRENT_BINARY_DIR}/edit_vectors.inc")
        add_custom_command(OUTPUT "${edit_vectors}"
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/edit_vectors.py"
                    "${edit_vectors}"
            DEPENDS tests/edit_vectors.py tests/fixtures/record-edit-v1.json VERBATIM)
        add_executable(teds_edit_tests tests/test_edit.cpp "${edit_vectors}")
        target_include_directories(teds_edit_tests PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
        target_link_libraries(teds_edit_tests PRIVATE TEDS::teds)
        add_test(NAME teds_record_editor COMMAND teds_edit_tests)
        add_test(NAME teds_basic_vectors COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_basic_vectors.py")
        add_test(NAME teds_tdl COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_tdl.py")
        set(tdl_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_tdl_compiler.py")
        add_test(NAME teds_tdl_compiler COMMAND "${Python3_EXECUTABLE}" -B "${tdl_test}")
        foreach(profile main variant pair subset)
            set(header "${CMAKE_CURRENT_BINARY_DIR}/tdl_${profile}.h")
            add_custom_command(OUTPUT "${header}"
                COMMAND "${Python3_EXECUTABLE}" -B "${tdl_test}" --build "${profile}"
                DEPENDS "${tdl_test}" scripts/tdl.py scripts/tdl_compiler.py
                    tests/fixtures/tdl-user-v1.json tests/fixtures/tdl-controls-v1.json
                    tests/fixtures/tdl-branches-v1.json VERBATIM)
            set(target teds_tdl_${profile})
            add_executable(${target} tests/test_tdl_compiler.cpp "${header}")
            target_compile_definitions(${target} PRIVATE TDL_HEADER="tdl_${profile}.h" TDL_${profile})
            target_include_directories(${target} PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
            target_link_libraries(${target} PRIVATE TEDS::teds)
            add_test(NAME ${target} COMMAND ${target})
        endforeach()
        add_test(NAME teds_local_port COMMAND teds_port)
        add_test(NAME teds_remote_port COMMAND teds_remote)
        add_executable(teds_port_tests tests/test_port.cpp examples/port/Owner.cpp)
        target_include_directories(teds_port_tests PRIVATE examples/port)
        target_link_libraries(teds_port_tests PRIVATE TEDS::teds)
        add_test(NAME teds_port_snapshot COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_port.py"
            "$<TARGET_FILE:teds_port_tests>" "$<TARGET_FILE:teds_inspect>")
        add_test(NAME teds_inspector COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_inspector.py" "$<TARGET_FILE:teds_inspect>")
        add_test(NAME teds_draft_inspector COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_draft_inspector.py" "$<TARGET_FILE:teds_inspect>")
        add_test(NAME teds_consumers COMMAND "${CMAKE_COMMAND}"
            "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}" "-DWORK=${CMAKE_CURRENT_BINARY_DIR}/consumers"
            "-DTEDS_ONEWIRE_ROOT=${TEDS_ONEWIRE_ROOT}" "-DTEDS_ONEWIRE_REVISION=${TEDS_ONEWIRE_REVISION}"
            "-DPYTHON=${Python3_EXECUTABLE}" "-DNM=${CMAKE_NM}"
            "-DSUFFIX=${CMAKE_EXECUTABLE_SUFFIX}" "-DMINGW=${MINGW}"
            "-DFLAGS=${CMAKE_CXX_FLAGS}"
            "-DGENERATOR=${CMAKE_GENERATOR}" "-DCOMPILER=${CMAKE_CXX_COMPILER}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/consumers.cmake")
    endif()
endif()
if(TEDS_BUILD_EXAMPLES)
    add_executable(teds_bridge_example examples/host/bridge.cpp)
    target_link_libraries(teds_bridge_example PRIVATE TEDS::teds)
    if(TEDS_BUILD_TESTS)
        add_test(NAME teds_bridge_example COMMAND teds_bridge_example)
    endif()
    add_executable(teds_current_loop_example examples/host/current_loop.cpp)
    target_link_libraries(teds_current_loop_example PRIVATE TEDS::teds)
    if(TEDS_BUILD_TESTS)
        add_test(NAME teds_current_loop_example COMMAND teds_current_loop_example)
    endif()
    foreach(sensor iepe25 amplifier26 amplifier43 microphone27 preamplifier28 capacitive29
                   voltage resistance divider transformer strain thermocouple rtd thermistor)
        add_executable(teds_${sensor}_example examples/host/${sensor}.cpp)
        target_link_libraries(teds_${sensor}_example PRIVATE TEDS::teds)
        if(TEDS_BUILD_TESTS)
            add_test(NAME teds_${sensor}_example COMMAND teds_${sensor}_example)
        endif()
    endforeach()
    add_executable(teds_calibration_example examples/host/calibration.cpp)
    target_link_libraries(teds_calibration_example PRIVATE TEDS::teds)
    if(TEDS_BUILD_TESTS)
        add_test(NAME teds_calibration_example COMMAND teds_calibration_example)
    endif()
    add_executable(teds_polynomial_example examples/host/polynomial.cpp)
    target_link_libraries(teds_polynomial_example PRIVATE TEDS::teds)
    if(TEDS_BUILD_TESTS)
        add_test(NAME teds_polynomial_example COMMAND teds_polynomial_example)
    endif()

    add_executable(teds_frequency_example examples/host/frequency.cpp)
    target_link_libraries(teds_frequency_example PRIVATE TEDS::teds)
    if(TEDS_BUILD_TESTS)
        add_test(NAME teds_frequency_example COMMAND teds_frequency_example)
    endif()
    add_executable(teds_basic_example examples/host/basic.cpp)
    target_link_libraries(teds_basic_example PRIVATE TEDS::teds)
endif()
