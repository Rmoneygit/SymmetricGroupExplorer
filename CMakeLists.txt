cmake_minimum_required(VERSION 3.31.0)

project(SymmetricGroupExplorer)

message("FLEX_EXECUTABLE = ${FLEX_EXECUTABLE}")
message("BISON_EXECUTABLE = ${BISON_EXECUTABLE}")

find_package(imgui CONFIG REQUIRED)
find_package(cpptrace CONFIG REQUIRED)
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)
find_package(GTest REQUIRED)

# Set the specific ImGui version to use
set(IMGUI_VERSION_TAG "v1.91.8")

# Share the backend directory (ignored by git) across build trees and clean builds.
set(IMGUI_BACKENDS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/imgui_backends")

file(MAKE_DIRECTORY "${IMGUI_BACKENDS_DIR}")

# Helper macro to download if file is missing
macro(download_imgui_backend_file filename)
    set(url "https://raw.githubusercontent.com/ocornut/imgui/${IMGUI_VERSION_TAG}/backends/${filename}")
    set(dest "${IMGUI_BACKENDS_DIR}/${filename}")
    if(EXISTS "${dest}")
        file(SIZE "${dest}" backend_size)
    else()
        set(backend_size 0)
    endif()
    if(backend_size EQUAL 0)
        message(STATUS "Downloading ImGui backend file: ${filename}")
        # Download into a temporary file first and then copy into the final file
        # if the download succeeds. The .part file extension is a common convention
        # for incomplete downloads.
        set(temp_file "${CMAKE_CURRENT_BINARY_DIR}/${filename}.part")
        file(DOWNLOAD "${url}" "${temp_file}" SHOW_PROGRESS STATUS status LOG log)
        list(GET status 0 status_code)
        if(NOT status_code EQUAL 0)
            file(REMOVE "${temp_file}")
            message(FATAL_ERROR "Failed to download ${filename}: ${log}")
        endif()
        file(RENAME "${temp_file}" "${dest}")
    endif()
endmacro()

# Download required backend files
download_imgui_backend_file("imgui_impl_win32.cpp")
download_imgui_backend_file("imgui_impl_win32.h")
download_imgui_backend_file("imgui_impl_dx12.cpp")
download_imgui_backend_file("imgui_impl_dx12.h")

set(GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${GENERATED_DIR}")
flex_target(CycleNotationScanner src/sym/cycle_notation_scanner.l "${GENERATED_DIR}/cycle_notation_scanner.generated.cpp"
    DEFINES_FILE "${GENERATED_DIR}/cycle_notation_scanner.generated.hpp" OPTIONS --wincompat)
bison_target(CycleNotationParser src/sym/cycle_notation_parser.y "${GENERATED_DIR}/cycle_notation_parser.generated.cpp"
    DEFINES_FILE "${GENERATED_DIR}/cycle_notation_parser.generated.hpp")
add_flex_bison_dependency(CycleNotationScanner CycleNotationParser)

message("FLEX_CycleNotationScanner_OUTPUTS: " + ${FLEX_CycleNotationScanner_OUTPUTS})
message("BISON_CycleNotationParser_OUTPUTS: " + ${BISON_CycleNotationParser_OUTPUTS})

# Add the executable, including the backend files
add_executable(SymmetricGroupExplorer "src/symui/main.cpp"
                  ${IMGUI_BACKENDS_DIR}/imgui_impl_win32.cpp
                  ${IMGUI_BACKENDS_DIR}/imgui_impl_dx12.cpp
                  "src/sym/errors.cpp"
                  "src/sym/symmetric_group.cpp"
                  "src/sym/input_processing.cpp"
                  "src/symui/windows.cpp"
                  "src/symui/error_presentation.cpp"
                  "src/sym/cycle_notation_parser.cpp"
                  "src/sym/data_types.cpp"
                  ${FLEX_CycleNotationScanner_OUTPUTS}
                  ${BISON_CycleNotationParser_OUTPUTS}
              )

target_link_libraries(SymmetricGroupExplorer PRIVATE imgui::imgui cpptrace::cpptrace gtest::gtest)

# Add include directories for ImGui backends
target_include_directories(SymmetricGroupExplorer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
    ${IMGUI_BACKENDS_DIR}
)

# Link necessary Windows and DirectX libraries
target_link_libraries(SymmetricGroupExplorer PRIVATE d3d12 dxgi dxguid)

# CXX_STANDARD: Specifies that the project should be compiled using C++23.
# CXX_STANDARD_REQUIRED: Specifies that the build is not allowed to "decay" to a previous standard
# if the requested is not available.
# CXX_EXTENSIONS: Specifies to turn off compiler-specific extensions to the C++ language
set_target_properties(SymmetricGroupExplorer PROPERTIES 
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

if(MSVC)
    add_compile_options(/utf-8)
endif()

# Copy the assets subdirectory to the build executable's output directory
# 
# CMAKE_COMMAND: The full path to the cmake executable
# cmake -E flag: Tells Cmake to run  one of its command-line utility commands instead of configuring or building a project
# copy_directory: One of Cmake's commands. Instructs Cmake to copy the contents of one directory to another
add_custom_command(TARGET SymmetricGroupExplorer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:SymmetricGroupExplorer>/assets"
)

# Build target for unit test suite
include(CTest)

if(BUILD_TESTING)
    add_executable(SymTest
        "test/PermutationOrdering.cpp"
        "test/SymmetricGroup.cpp"
        "src/sym/data_types.cpp"
        "src/sym/symmetric_group.cpp")

    set_target_properties(SymTest PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )

    target_link_libraries(SymTest PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(SymTest)

    # Add include directories
    target_include_directories(SymTest PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_BINARY_DIR}
    )
endif()

message("CMAKE_BINARY_DIR: ${CMAKE_BINARY_DIR}")
