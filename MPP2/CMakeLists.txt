cmake_minimum_required(VERSION 3.15)

set(CMAKE_TOOLCHAIN_FILE "D:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
set(VCPKG_TARGET_TRIPLET "x64-windows" CACHE STRING "")

project(MPP2)

# ================== 手动指定路径（临时方案） ==================
# 直接告诉 CMake 头文件位置
set(Boost_INCLUDE_DIR "D:/vcpkg/installed/x64-windows/include")
set(nlohmann_json_DIR "D:/vcpkg/installed/x64-windows/share/nlohmann_json")

find_package(Boost MODULE REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(MPP2 
    MPP2.cpp 
    MPP2.h
)

set_property(TARGET MPP2 PROPERTY CXX_STANDARD 20)

target_link_libraries(MPP2 PRIVATE 
    Boost::boost 
    nlohmann_json::nlohmann_json
)

# 手动添加 include 目录（保险起见）
target_include_directories(MPP2 PRIVATE 
    ${Boost_INCLUDE_DIR}
)