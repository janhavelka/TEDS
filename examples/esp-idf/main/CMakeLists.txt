# Component name follows the root checkout directory.
get_filename_component(teds_component "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
get_filename_component(teds_component "${teds_component}" NAME)
idf_component_register(SRCS "../../consumer/src/main.cpp" PRIV_REQUIRES "${teds_component}")
