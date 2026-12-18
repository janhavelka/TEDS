# Component name follows the selected component directory.
idf_build_get_property(teds_component TEDS_COMPONENT_NAME)
idf_component_register(SRCS "main.cpp" PRIV_REQUIRES "${teds_component}")
