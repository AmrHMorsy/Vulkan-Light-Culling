cmake_minimum_required(VERSION 3.21)

project(LightCullingDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(Eigen3 CONFIG REQUIRED)
find_package(spirv_cross_core CONFIG REQUIRED)
find_package(spirv_cross_glsl CONFIG REQUIRED)

set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/Resources/external/imgui")
set(IMGUI_FILE_DIR "${CMAKE_SOURCE_DIR}/Resources/external/ImGuiFileDialog")

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_FILE_DIR}/ImGuiFileDialog.cpp
)

set(IMGUI_BACKEND_SOURCES
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp
)

file(GLOB_RECURSE SRC CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

file(GLOB MESH_OPTIMIZER_SRC CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/Resources/external/include/MeshOptimizer/*.cpp"
)

set(SOURCE_FILES
    ${SRC}
    ${IMGUI_SOURCES}
    ${IMGUI_BACKEND_SOURCES}
    ${MESH_OPTIMIZER_SRC}
)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/Resources/external"
    "${CMAKE_SOURCE_DIR}/Resources/external/include"
    ${IMGUI_DIR}
    ${IMGUI_FILE_DIR}
    "${PROJECT_SOURCE_DIR}/Resources/external/stb_image"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Vulkan::Vulkan
    assimp::assimp
    glfw
    Eigen3::Eigen
    spirv-cross-core
    spirv-cross-glsl
)

target_compile_options(${PROJECT_NAME} PRIVATE -w)

target_compile_definitions(LightCullingDemo PRIVATE
    PROJECT_ROOT="${PROJECT_SOURCE_DIR}"
)
