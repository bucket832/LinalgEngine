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

# Target-specific compiler flags
target_compile_options(linalg PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-O3 -Wall -Wextra -march=native>
    $<$<CXX_COMPILER_ID:MSVC>:/O2 /W4>
)


target_include_directories(linalg
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)


install(TARGETS example DESTINATION .)
install(TARGETS linalg DESTINATION .)


execute_process(
    COMMAND xcrun --sdk macosx --show-sdk-path
    OUTPUT_VARIABLE SDK_PATH
    OUTPUT_STRIP_TRAILING_WHITESPACE
)


find_package(Python3 COMPONENTS Interpreter REQUIRED)

set(STUB_DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}/.venv/lib/python3.14/site-packages") # Define your destination path


add_custom_command(
    TARGET linalg POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E env PYTHONPATH=$<TARGET_FILE_DIR:linalg>
            ${Python3_EXECUTABLE} -m pybind11_stubgen linalg
            -o "${STUB_DESTINATION}" 
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Generating stubs in ${STUB_DESTINATION}..."
)
















