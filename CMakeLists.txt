#Copyright(c) JK Workshop - All rights reseved
#Author : Jarry Yang

cmake_minimum_required(VERSION 4.1)

project(LibJKxx LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Tests Src/Main.cpp)

target_include_directories(Tests
 PRIVATE
   "C:/Program Files/MSYS2/clang64/include/c++/v1"
   "$ENV{VK_SDK_PATH}/Include"
   "$ENV{JK_API_DIR}/Include/JK"
   "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_directories(Tests
 PRIVATE
   "C:/VulkanSDK/1.4.321.1/Lib"
   "C:/JK Workshop/API/Lib"
)

target_link_libraries(Tests
 PRIVATE
   vulkan-1.lib
)

target_compile_options(Tests
 PRIVATE
   -O3 -Wall -Werror -msse -mavx -mavx2 -mfma
)

set_target_properties(Tests
 PROPERTIES
   RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/Bin
   LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/Lib
   ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/Lib
)
