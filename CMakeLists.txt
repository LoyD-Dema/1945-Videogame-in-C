cmake_minimum_required(VERSION 4.0)
project(1945-Game LANGUAGES C)

file(GLOB_RECURSE SOURCES src/*.c)
add_executable(1945-App ${SOURCES})
target_include_directories(1945-App PRIVATE include include/engine include/utilities)

target_link_directories(1945-App PRIVATE lib)
target_link_libraries(1945-App PRIVATE raylibdll)

add_custom_command(
    TARGET 1945-App POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945-App>
)

add_custom_command(
    TARGET 1945-App POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:1945-App>/resources
)