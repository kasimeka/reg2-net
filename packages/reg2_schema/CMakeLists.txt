cmake_minimum_required(VERSION 3.16)
project(reg2_schema LANGUAGES CXX)

add_library(reg2_schema STATIC
    src/schema.cpp
    src/decoder.cpp
)
target_include_directories(reg2_schema PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(reg2_schema PUBLIC reg2_net)
target_compile_features(reg2_schema PUBLIC cxx_std_20)
