add_executable(ca_gui
  main.cpp
)

target_link_libraries(ca_gui
  PRIVATE
    ca_lib
    fmt::fmt
    CLI11::CLI11
    SDL2::SDL2
    SDL2_ttf::SDL2_ttf
)

if (WIN32)
  target_link_libraries(ca_gui PRIVATE SDL2::SDL2main)
endif()

target_compile_definitions(ca_gui PRIVATE SDL_MAIN_HANDLED)

target_compile_features(ca_gui PRIVATE cxx_std_20)

if (WIN32)
  add_custom_command(TARGET ca_gui POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:SDL2_ttf::SDL2_ttf>
      $<TARGET_FILE_DIR:ca_gui>
  )
endif()

if (WIN32)
  add_custom_command(TARGET ca_gui POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:SDL2::SDL2>
      $<TARGET_FILE_DIR:ca_gui>
  )
endif()
