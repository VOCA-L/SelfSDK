add_executable(yac_tests test.c)
target_link_libraries(yac_tests PRIVATE yac::yac)
yac_set_warnings(yac_tests)
add_test(NAME yac_base COMMAND yac_tests)
