add_library(reg2_transport STATIC
    src/enet_transport.cpp
    src/conditioner.cpp
)
target_include_directories(reg2_transport PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/reg2_transport
)
target_link_libraries(reg2_transport PUBLIC reg2_net)
target_compile_features(reg2_transport PUBLIC cxx_std_20)
