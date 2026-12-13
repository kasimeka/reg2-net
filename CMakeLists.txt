cmake_minimum_required(VERSION 3.22)
project(reg2_net LANGUAGES C CXX)

add_library(reg2_enet STATIC
    third_party/enet/callbacks.c
    third_party/enet/compress.c
    third_party/enet/host.c
    third_party/enet/list.c
    third_party/enet/packet.c
    third_party/enet/peer.c
    third_party/enet/protocol.c
    third_party/enet/unix.c
    third_party/enet/win32.c
)
target_include_directories(reg2_enet PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/enet/include
)
set_target_properties(reg2_enet PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
if(UNIX)
    target_compile_definitions(reg2_enet PRIVATE
        HAS_SOCKLEN_T=1
        HAS_FCNTL=1
        HAS_POLL=1
        HAS_INET_PTON=1
        HAS_INET_NTOP=1
        HAS_MSGHDR_FLAGS=1
    )
endif()
if(WIN32)
    target_link_libraries(reg2_enet PUBLIC ws2_32 winmm)
endif()

add_library(reg2_net STATIC
    src/bitstream.cpp
    src/car_order.cpp
    src/crc32.cpp
    src/map_players.cpp
    src/protocol.cpp
    src/snapshot.cpp
    src/spawn_spots.cpp
)
target_include_directories(reg2_net PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/reg2_net
)
target_link_libraries(reg2_net PUBLIC reg2_enet)
target_compile_features(reg2_net PUBLIC cxx_std_20)

add_subdirectory(packages/reg2_transport)
add_subdirectory(packages/reg2_schema)

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    enable_testing()
    add_executable(test_reg2_schema packages/reg2_schema/tests/test_schema.cpp)
    target_link_libraries(test_reg2_schema PRIVATE reg2_schema)
    add_test(NAME reg2_schema COMMAND test_reg2_schema)
endif()
