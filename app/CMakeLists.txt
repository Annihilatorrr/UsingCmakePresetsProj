set(APP_TARGET UsingCmakePresetsApp)


add_executable(${APP_TARGET}
main.cpp
)

target_link_libraries(${APP_TARGET} PRIVATE calculator)
target_compile_features(${APP_TARGET} PRIVATE cxx_std_20)

if (MSVC)
  target_compile_options(${APP_TARGET} PRIVATE /W4)
else()
  target_compile_options(${APP_TARGET} PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET ${APP_TARGET} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E echo "[USER] ------ Output generator expressions values ------"
  COMMAND ${CMAKE_COMMAND} -E echo "[USER]   Calculator DLL: $<TARGET_FILE:calculator>"
  COMMAND ${CMAKE_COMMAND} -E echo "[USER]   App dir:        $<TARGET_FILE_DIR:${APP_TARGET}>"
  COMMAND ${CMAKE_COMMAND} -E echo "[USER] -------------------------------------------------"
  COMMAND ${CMAKE_COMMAND} -E echo "[USER] Copying $<TARGET_FILE:calculator> -> $<TARGET_FILE_DIR:${APP_TARGET}>"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:calculator>
    $<TARGET_FILE_DIR:${APP_TARGET}>
)
 
