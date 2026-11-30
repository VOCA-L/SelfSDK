# One executable per test file, each linking only the component it tests.
# That way a test also proves the component's declared dependencies are
# complete: if yac::maritime forgot to depend on yac::geometry, the
# maritime test would fail to link instead of passing by accident.
function(yac_add_test name source)
    add_executable(yac_test_${name} ${source})
    target_link_libraries(yac_test_${name} PRIVATE ${ARGN})
    yac_set_warnings(yac_test_${name})
    add_test(NAME yac_${name} COMMAND yac_test_${name})
endfunction()

yac_add_test(base     test.c          yac::filter yac::maritime)
yac_add_test(bitwise  test-bitwise.c  yac::core)
yac_add_test(crc      test-crc.c      yac::crc)
yac_add_test(geometry test-geometry.c yac::geometry)
