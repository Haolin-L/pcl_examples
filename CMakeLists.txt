cmake_minimum_required(VERSION 3.5 FATAL_ERROR)
project(pcl_examples)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_WITH_OPENMP "Enable OpenMP parallelization" ON)

find_package(PCL 1.10 REQUIRED COMPONENTS common io filters segmentation visualization)

set(BUILD_WITH_OPENMP ${BUILD_WITH_OPENMP} CACHE BOOL "Enable OpenMP")

add_subdirectory(src)

