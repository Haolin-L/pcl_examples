#include <iostream>
#include <pcl/point_types.h>
#include <pcl/point_cloud.h>
#include <pcl/filters/passthrough.h>

int main()
{
    //初始化
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZ>);
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_filtered (new pcl::PointCloud<pcl::PointXYZ>);

    cloud->width = 5;
    cloud->height = 1;
    cloud->points.resize(cloud->width * cloud->height);

    for(auto&point:*cloud)
    {
        point.x = 1024 * rand()/(RAND_MAX+1.0f);
        point.y = 1024 * rand()/(RAND_MAX+1.0f);
        point.z = 1024 * rand()/(RAND_MAX+1.0f);
    }

    std::cerr << "cloud before filtered " << std::endl;
    for(const auto&point:*cloud)
    {
        std::cerr << " " << point.x
                  << " " << point.y
                  << " " << point.z
                  << std::endl;
    }

    //passthrough
    pcl::PassThrough<pcl::PointXYZ> pass;
    pass.setInputCloud(cloud);
    pass.setFilterFieldName("z");
    pass.setFilterLimits(0.0,1.0);
    //pass.setNegative(true);true意味着保留0-0.8以外的
    pass.filter(*cloud_filtered);

    std::cerr << "cloud after filtered " << std::endl;
    for(const auto&point:*cloud_filtered)
    {
        std::cerr << " " << point.x
                  << " " << point.y
                  << " " << point.z
                  << std::endl;
    }

    return 0;
}