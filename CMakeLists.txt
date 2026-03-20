cmake_minimum_required(VERSION 3.15...4.0)
project(linalg-engine LANGUAGES CXX)

if(APPLE)
    execute_process(
        COMMAND xcrun --sdk macosx --show-sdk-path
        OUTPUT_VARIABLE SDK_PATH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    set(CMAKE_CXX_FLAGS
        "${CMAKE_CXX_FLAGS} -stdlib=libc++ -isystem ${SDK_PATH}/usr/include/c++/v1"
    )
endif()




set(PYBIND11_FINDPYTHON ON)
find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(example 
    bindings/example_bind.cpp
    src/example.cpp
)

target_include_directories(example
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)

pybind11_add_module(linalg 
    bindings/linalg_bind.cpp
    src/linalg.cpp
)

target_include_directories(linalg
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)


install(TARGETS example DESTINATION .)
install(TARGETS linalg DESTINATION .)


