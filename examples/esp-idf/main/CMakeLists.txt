# Component name follows the selected component directory.
get_filename_component(teds_component "${TEDS_ROOT}" NAME)
idf_component_register(SRCS "main.cpp" PRIV_REQUIRES "${teds_component}")
