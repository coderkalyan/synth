cmake_minimum_required(VERSION 3.28)
project(synth)

include(FetchContent)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# set(CMAKE_CXX_FLAGS "-Wall -Wextra -Werror -fno-exceptions -fno-rtti")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS} -g -fsanitize=address -fsanitize=undefined")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(synth)

target_include_directories(synth PRIVATE src/)
target_sources(synth
    PRIVATE
    src/main.cpp
)

# Add fmtlib dependency.
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG        e69e5f977d458f2650bb346dadf2ad30c5320281) # 10.2.1
FetchContent_MakeAvailable(fmt)
target_link_libraries(synth PRIVATE fmt::fmt)

# Add slang parser dependency.
set(SLANG_INCLUDE_TOOLS ON)
set(SLANG_INCLUDE_INSTALL ON)
set(SLANG_USE_THREADS OFF)
FetchContent_Declare(
  slang
  GIT_REPOSITORY https://github.com/MikePopoloski/slang.git
  # GIT_TAG v9.1
  GIT_SHALLOW ON
)
FetchContent_MakeAvailable(slang)
target_link_libraries(synth PRIVATE slang::slang)
