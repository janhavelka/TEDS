# SPDX-License-Identifier: MIT
# For a parent that compiles a reviewed source snapshot into its own target.
# No target or package registration and no dependency downloads.
set(TEDS_INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/../include")
set(TEDS_SOURCES
    "${CMAKE_CURRENT_LIST_DIR}/../src/BitStream.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Iepe25.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Amplifier26.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Amplifier43.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Bridge33.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Calibration40.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Polynomial41.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Frequency42.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/CurrentLoop31.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Voltage30.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Resistance32.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Divider39.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Transformer34.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Strain35.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Thermocouple36.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Rtd37.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Thermistor38.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Scalar.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/ScalarBinding.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Sections.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/SelectorBinding.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Descriptor.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/BasicTEDS.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/BasicIdentity.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/StorageImage.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/ReadSource.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/../src/Prefix.cpp")
