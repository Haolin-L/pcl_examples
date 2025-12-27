# Option

```bash
#parent CMakeLists.txt
cmake_minimum_required(VERSION 3.5 FATAL_ERROR)
project(pcl)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_WITH_OPENMP "Enable OpenMP parallelization" ON) #需放在add_subdirectory(src)前

find_package(PCL 1.12 REQUIRED COMPONENTS common io filters segmentation)

set(BUILD_WITH_OPENMP ${BUILD_WITH_OPENMP} CACHE BOOL "Enable OpenMP") #设为缓存变量,统一作用域

add_subdirectory(src)

#child CMakeLists.txt
set(USE_OPENMP FALSE) #表示实际状态,和用户意图(BUILD_WITH_OPENMP)分离,防止变量遮蔽
if(BUILD_WITH_OPENMP)
    find_package(OpenMP QUIET)
    if(OpenMP_CXX_FOUND)
        set(USE_OPENMP TRUE)
        set(OPENMP_LIBS OpenMP::OpenMP_CXX)
    else()
        message(WARNING "OpenMP not found, building without parallelization.")
    endif()
endif()

function(add_pcl_example name)
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name}
        PRIVATE
            ${PCL_LIBRARIES}
            $<$<BOOL:${USE_OPENMP}>:${OPENMP_LIBS}>
    )
    target_include_directories(${name} PRIVATE ${PCL_INCLUDE_DIRS})
    target_compile_definitions(${name} PRIVATE ${PCL_DEFINITIONS})
    set_target_properties(${name} PROPERTIES CXX_STANDARD 17)
endfunction()

add_pcl_example(pcd_read)
add_pcl_example(pcd_write)
add_pcl_example(concatenate_clouds)
add_pcl_example(kdtree_search)
add_pcl_example(passthrough)
add_pcl_example(voxel_grid)
add_pcl_example(statistical_removal)
add_pcl_example(project_inliers)
add_pcl_example(extract_indices)
add_pcl_example(iterative_closest_point)
add_pcl_example(region_growing_segmentation)
```



```bash
cmake .. #默认开启
cmake -DBUILD_WITH_OPENMP=OFF .. #显示关闭

```





># option作用
>
>让用户在cmake时可以通过命令行开关来自行选择是否开启某些可选功能/依赖/构建行为



| 类型     | 特点                                      | 生命周期                 |
| -------- | ----------------------------------------- | ------------------------ |
| 缓存变量 | 存储在CMakeCache.txt,全局可用             | 从第一次cmake到删除build |
| 普通变量 | 作用域是当前CMakeLists.txt和include头文件 | 当前cmake有效            |

```bahs
#变量遮蔽
- parent CMakeLists.txt
option(BUILD_WITH_OPENMP "..." ON)
add_subdirectory(src)
- child CMakeLists.txt
set(BUILD_WITH_OPENMP OFF)   
#此时child的变量会遮蔽parent的同名变量(不管是缓存变量还是普通变量),且不会将OFF传回parent,这意味着父亲仍然以为on,而儿子却以为是off,作用域污染
```

