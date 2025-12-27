#include <iostream>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>

int main()
{
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZ>);

    if(pcl::io::loadPCDFile<pcl::PointXYZ> ("../data/out_captured0406.pcd", *cloud) == -1)
    {
        PCL_ERROR("Cound't read file out_captured0406.pcd\n");
        return (-1);
    }

    std::cout << "Loaded"
              << cloud->width * cloud->height
              << "data points from this pcd file"
              << std::endl;

    for(const auto& point: *cloud)
    {
        std::cout << " " << point.x
                  << " " << point.y
                  << " " << point.z;
    }

    return 0;

}