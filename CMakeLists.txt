cmake_minimum_required(VERSION 3.20)
project(displayer LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(source
  main.c
  terminal.c
)
add_executable(${PROJECT_NAME} ${source})
target_include_directories(${PROJECT_NAME} PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_options(
  ${PROJECT_NAME} PRIVATE
  # $<$<AND:$<CONFIG:Debug>,$<C_COMPILER_ID:GNU,Clang>>:-Wall -Wextra -Wpedantic>
  -Wall -Wextra -Wpedantic
)


