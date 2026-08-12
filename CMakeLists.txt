cmake_minimum_required(VERSION 3.16)

project(TinyCarRenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(vendored/SDL)

add_executable(TinyCarRenderer
    src/main.cpp
)

target_link_libraries(TinyCarRenderer PRIVATE SDL3::SDL3)

if(WIN32)
    add_custom_command(
        TARGET TinyCarRenderer POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy
            $<TARGET_FILE:SDL3::SDL3-shared>
            $<TARGET_FILE_DIR:TinyCarRenderer>
        VERBATIM
    )
endif()