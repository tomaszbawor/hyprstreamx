cmake_minimum_required(VERSION 3.25)

# Keep clangd (and other tooling) working out of the box.
# This writes build/compile_commands.json at configure time.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE BOOL "Export compile commands" FORCE)

project(cmake_c_project C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(ENABLE_CLANG_TIDY "Run clang-tidy as part of the build" OFF)
find_program(CLANG_TIDY_EXE NAMES clang-tidy)

set(CLANG_TIDY_EXTRA_ARGS "")
if(CMAKE_C_IMPLICIT_INCLUDE_DIRECTORIES)
  foreach(dir IN LISTS CMAKE_C_IMPLICIT_INCLUDE_DIRECTORIES)
    # Nix toolchains often rely on wrapper-provided implicit include paths.
    # clang-tidy doesn't see those automatically, so we pass them explicitly.
    list(APPEND CLANG_TIDY_EXTRA_ARGS "--extra-arg=-isystem${dir}")
  endforeach()
endif()

if(ENABLE_CLANG_TIDY)
  if(CLANG_TIDY_EXE)
    set(CMAKE_C_CLANG_TIDY "${CLANG_TIDY_EXE};--config-file=${CMAKE_SOURCE_DIR}/.clang-tidy;${CLANG_TIDY_EXTRA_ARGS}")
  else()
    message(WARNING "ENABLE_CLANG_TIDY=ON but clang-tidy was not found")
  endif()
endif()

add_library(sock_read src/sock_read.c)
target_include_directories(sock_read PUBLIC ${CMAKE_SOURCE_DIR}/include)


add_executable(app src/main.c)
target_link_libraries(app PRIVATE sock_read)

if(CLANG_TIDY_EXE)
  add_custom_target(tidy
    COMMAND "${CLANG_TIDY_EXE}" -p "${CMAKE_BINARY_DIR}" --config-file=${CMAKE_SOURCE_DIR}/.clang-tidy ${CLANG_TIDY_EXTRA_ARGS}
      "${CMAKE_SOURCE_DIR}/src/main.c"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "Running clang-tidy"
    VERBATIM
  )
endif()
