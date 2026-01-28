add_executable(ca_tests
  test_smoke.cpp
  test_grid.cpp
  test_neighborhood.cpp
  test_rules.cpp
  test_automaton.cpp
  test_config.cpp
  test_factory.cpp
  test_render.cpp
  test_parallel.cpp
  test_expr_rules.cpp
)

target_link_libraries(ca_tests
  PRIVATE
    ca_lib
    Catch2::Catch2WithMain
)

target_compile_features(ca_tests PRIVATE cxx_std_20)

include(CTest)
include(Catch)
catch_discover_tests(ca_tests)
