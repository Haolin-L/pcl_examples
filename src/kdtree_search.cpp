#include <pcl/point_cloud.h>
#include <pcl/kdtree/kdtree_flann.h>
#include <iostream>
#include <vector>
#include <ctime>

int main()
{
    //初始化
    srand(time(NULL));
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZ>);

    cloud->width = 1000;
    cloud->height = 1;
    cloud->points.resize (cloud->width * cloud->height);

    for(std::size_t i = 0; i < cloud->size(); i++)
    {
        (*cloud)[i].x = 1024 * rand()/(RAND_MAX+1.0f);
        (*cloud)[i].y = 1024 * rand()/(RAND_MAX+1.0f);
        (*cloud)[i].z = 1024 * rand()/(RAND_MAX+1.0f);
    }

    pcl::KdTreeFLANN<pcl::PointXYZ> kdtree;

    kdtree.setInputCloud(cloud);

    pcl::PointXYZ searchPoint;
    searchPoint.x = 1024 * rand()/(RAND_MAX+1.0f);
    searchPoint.y = 1024 * rand()/(RAND_MAX+1.0f);
    searchPoint.z = 1024 * rand()/(RAND_MAX+1.0f);



    //k近邻
    std::vector<int> pointIdxKNNSearch(2);//前k个索引
    std::vector<float> pointKNNSquaredDistance(2);//对应距离

    std::cout << "K nearest neighbor search at (" << searchPoint.x 
                << " " << searchPoint.y 
                << " " << searchPoint.z
                << ") with K=2" << std::endl;

    if(kdtree.nearestKSearch(searchPoint, 2, pointIdxKNNSearch, pointKNNSquaredDistance) > 0)
    {
        for(std::size_t i = 0; i < pointIdxKNNSearch.size(); i++)
        {
            std::cout << " " << (*cloud)[pointIdxKNNSearch[i]].x
                      << " " << (*cloud)[pointIdxKNNSearch[i]].y
                      << " " << (*cloud)[pointIdxKNNSearch[i]].z
                      << "Squared Distanced is  " << pointKNNSquaredDistance[i] << std::endl;
        }
    }

    //半径搜索
    std::vector<int> pointIdxRadiusSearch;
    std::vector<float> pointRadiusSquaredDistance;

    float radius = 256.0f * rand()/(RAND_MAX+1.0f);
    
    std::cout << "Neighbors within radius search at (" << searchPoint.x 
        << " " << searchPoint.y 
        << " " << searchPoint.z
        << ") with radius=" << radius << std::endl;

    if(kdtree.radiusSearch(searchPoint, radius, pointIdxRadiusSearch, pointRadiusSquaredDistance) > 0)
    {
        for(std::size_t i = 0; i < pointIdxRadiusSearch.size(); i++)
        {
            std::cout << " " << (*cloud)[pointIdxRadiusSearch[i]].x
                      << " " << (*cloud)[pointIdxRadiusSearch[i]].y
                      << " " << (*cloud)[pointIdxRadiusSearch[i]].z
                      << "Squared Distanced is  " << pointRadiusSquaredDistance[i] << std::endl;
        }
    }

    return 0;
}