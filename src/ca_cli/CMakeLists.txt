add_executable(ca_cli
  main.cpp
  InteractiveShell.cpp
)

target_link_libraries(ca_cli
  PRIVATE
    ca_lib
    fmt::fmt
    CLI11::CLI11
    nlohmann_json::nlohmann_json
)

target_compile_features(ca_cli PRIVATE cxx_std_20)
