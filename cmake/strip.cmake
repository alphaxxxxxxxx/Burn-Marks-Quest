cmake_language(DEFER DIRECTORY ${CMAKE_SOURCE_DIR} CALL _setup_strip_project())

function(_setup_strip_project)
  if(CMAKE_SYSTEM_NAME STREQUAL "Linux" OR CMAKE_SYSTEM_NAME STREQUAL "Android")
    add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
      COMMAND ${CMAKE_STRIP} -d --strip-all "lib${COMPILE_ID}.so" -o "stripped_lib${COMPILE_ID}.so"
      COMMENT "Strip debug symbols")
    add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory debug)
    add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E rename "lib${COMPILE_ID}.so" "debug/lib${COMPILE_ID}.so")
    add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E rename "stripped_lib${COMPILE_ID}.so" "lib${COMPILE_ID}.so")
  endif()
endfunction()