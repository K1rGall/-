add_executable(ca_bench
  bench_step.cpp
)

target_link_libraries(ca_bench
  PRIVATE
    ca_lib
    fmt::fmt
)

target_compile_features(ca_bench PRIVATE cxx_std_20)
