find_package(yaml-cpp REQUIRED)

set(USE_OPENMP FALSE)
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
    target_include_directories(${name} 
        PRIVATE 
            ${PCL_INCLUDE_DIRS}
    )
    target_compile_definitions(${name} PRIVATE ${PCL_DEFINITIONS})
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