# CMakeLists模块化组织

- #### `add_subdirectory(src)`

  ```bash
  ├── build
  │   ├── CMakeCache.txt
  │   ├── CMakeFiles
  │   ├── cmake_install.cmake
  │   ├── concatenate_clouds
  │   ├── extract_indices
  │   ├── iterative_closest_point
  │   ├── kdtree_search
  │   ├── Makefile
  │   ├── output_filename
  │   ├── passthrough
  │   ├── pcd_read
  │   ├── pcd_write
  │   ├── project_inliers
  │   ├── region_growing_segmentation
  │   ├── src
  │   ├── statistical_removal
  │   └── voxel_grid
  ├── CMakeLists.txt #顶层设计
  ├── config
  ├── data
  │   ├── largest_cluster.pcd
  │   ├── out_captured0406_07aligned.pcd
  │   ├── out_captured0406_07merged.pcd
  │   ├── out_captured0406_0.pcd
  │   ├── out_captured0406_1.pcd
  │   ├── out_captured0406_2.pcd
  │   ├── out_captured0406_3.pcd
  │   ├── out_captured0406_4.pcd
  │   ├── out_captured0406_5.pcd
  │   ├── out_captured0406_6.pcd
  │   ├── out_captured0406_downsampled.pcd
  │   ├── out_captured0406_inliers.pcd
  │   ├── out_captured0406_outliers.pcd
  │   ├── out_captured0406.pcd
  │   ├── out_captured0406_projed.pcd
  │   ├── out_captured0407_downsampled.pcd
  │   ├── out_captured0407.pcd
  │   ├── out_captured0408.pcd
  │   ├── out_captured0409.pcd
  │   └── out_captured0410.pcd
  ├── docs
  │   └── PCD的文件格式.md
  ├── README.md
  └── src
      ├── CMakeLists.txt #分层管理
      ├── concatenate_clouds.cpp
      ├── extract_indices.cpp
      ├── iterative_closest_point.cpp
      ├── kdtree_search.cpp
      ├── passthrough.cpp
      ├── pcd_read.cpp
      ├── pcd_write.cpp
      ├── project_inliers.cpp
      ├── region_growing_segmentation.cpp
      ├── statistical_removal.cpp
      └── voxel_grid.cpp
  
  
  ```

  

```bash
#顶层CMakeLists
-负责找依赖
cmake_minimum_required(VERSION 3.5 FATAL_ERROR) #cmake版本
project(pcl)

set(CMAKE_CXX_STANDARD 17) #要求使用C++17
set(CMAKE_CXX_STANDARD_REQUIRED ON) #要求必须使用,否则报错

find_package(PCL 1.2 REQUIRED) # 要求在系统中找PCL至少1.2的版本

add_subdirectory(src) #进入src目录
```



```bash
#子模块CMakeLists
- 负责编译
function(add_pcl_example name)
    add_executable(${name} ${name}.cpp) #生成可执行文件
    target_link_libraries(${name} ${PCL_LIBRARIES}) #找PCL库文件
    target_include_directories(${name} PRIVATE ${PCL_INCLUDE_DIRS}) #找PCL头文件
    target_compile_definitions(${name} PRIVATE ${PCL_DEFINITIONS}) #找PCL宏定义
    set_target_properties(${name} PROPERTIES CXX_STANDARD 17) #再次确定要使用C++17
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



### 这样设计的好处

>- 可维护性高,大型项目如果只用单一的CMake会冗长难读
>- 职责清晰:每个模块都只负责自己的逻辑构建
>- 复用性好:子模块可以被其他项目复用
>- 并行开发友好:不同开发者可以独立修改不同的模块的CMake配置