add_executable(ca_launcher
  main.cpp
)

target_link_libraries(ca_launcher
  PRIVATE
    fmt::fmt
    SDL2::SDL2
    SDL2_ttf::SDL2_ttf
)

if (WIN32)
  target_link_libraries(ca_launcher PRIVATE SDL2::SDL2main)
endif()

target_compile_definitions(ca_launcher PRIVATE SDL_MAIN_HANDLED)
target_compile_features(ca_launcher PRIVATE cxx_std_20)

if (WIN32)
  add_custom_command(TARGET ca_launcher POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:SDL2::SDL2>
      $<TARGET_FILE_DIR:ca_launcher>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:SDL2_ttf::SDL2_ttf>
      $<TARGET_FILE_DIR:ca_launcher>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:fmt::fmt>
      $<TARGET_FILE_DIR:ca_launcher>
  )
endif()
