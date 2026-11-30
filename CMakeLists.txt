cmake_minimum_required(VERSION 3.24)
project(CppCurriculum LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(ENABLE_SANITIZERS)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# CMakeLists.txt を置いたレッスンだけがビルド対象になる。
# 追加した後は cmake --preset を再実行する。
file(GLOB lesson_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_SOURCE_DIR}/lessons/*")
foreach(dir IN LISTS lesson_dirs)
  if(EXISTS "${dir}/CMakeLists.txt")
    add_subdirectory("${dir}")
  endif()
endforeach()

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
