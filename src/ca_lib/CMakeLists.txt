add_library(ca_lib STATIC
  core/Version.cpp
  core/Automaton.cpp
  core/Factory.cpp
  grid/Grid.cpp
  neighborhood/Neighborhood.cpp
  io/JsonLoader.cpp
  io/Config.cpp
  parallel/ThreadPool.cpp
  rules/Condition.cpp
  rules/Expression.cpp
  rules/RuleEngine.cpp
  render/AsciiRenderer.cpp
  render/PpmRenderer.cpp
)

target_include_directories(ca_lib
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ca_lib
  PUBLIC
    fmt::fmt
    nlohmann_json::nlohmann_json
)

target_compile_features(ca_lib PUBLIC cxx_std_20)
