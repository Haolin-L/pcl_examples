#include <iostream>
#include <vector>
#include <pcl/point_types.h>
#include <pcl/io/pcd_io.h>
#include <pcl/search/search.h>
#include <pcl/search/kdtree.h>
#include <pcl/features/normal_3d.h>
//#include <pcl/filters/filter_indices.h> //提供removeNaNFromPointCloud
#include <pcl/segmentation/region_growing.h>
#include <pcl/visualization/cloud_viewer.h>

int main()
{
    //initialize
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZRGB>());
    if(pcl::io::loadPCDFile<pcl::PointXYZRGB> ("../data/out_captured0406.pcd",*cloud) == -1)
    {
        std::cerr << "cloud read failed." << std::endl;
    }

    //estimate normal
    pcl::search::Search<pcl::PointXYZRGB>::Ptr tree (new pcl::search::KdTree<pcl::PointXYZRGB>());
    pcl::PointCloud<pcl::Normal>::Ptr normals (new pcl::PointCloud<pcl::Normal>());
    pcl::NormalEstimation<pcl::PointXYZRGB, pcl::Normal> normal_estimator;
    normal_estimator.setSearchMethod (tree);
    normal_estimator.setInputCloud (cloud);
    normal_estimator.setKSearch (50);
    normal_estimator.compute (*normals);        

    //segmentation
    pcl::RegionGrowing<pcl::PointXYZRGB, pcl::Normal> reg;
    std::vector<pcl::PointIndices> clusters;
    reg.setMinClusterSize (50);
    //reg.setMaxClusterSize (1000000);
    reg.setSearchMethod (tree);
    reg.setNumberOfNeighbours (30);
    reg.setInputCloud(cloud);
    reg.setInputNormals (normals);
    reg.setSmoothnessThreshold (3.0 / 180.0 * M_PI);//法线夹角阈值
    reg.setCurvatureThreshold (1.0);//曲率上限阈值[0,1],阈值以内的可以作为种子
    reg.extract(clusters);

    //info
    std::cout << "Number of Cluster is " << clusters.size() << std::endl;
    std::cout << "First cluster has " << clusters[0].indices.size() << std::endl;

    //extract largest cluster
    size_t max_size = 0;
    int max_idx = 0;
    for (size_t i = 0; i < clusters.size(); i++)
    {
        if (clusters[i].indices.size() > max_size )
        {
            max_size = clusters[i].indices.size();
            max_idx = static_cast<int>(i);//安全的类型转换
        }
    }
    std::cout << "largest indices " << max_idx
              << "size is  " << max_size << std::endl;

    //save pcd
    std::string output_filename = "/home/lhl/pcl/data/largest_cluster.pcd";
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr largest_cluster (new pcl::PointCloud<pcl::PointXYZRGB>());
    pcl::copyPointCloud(*cloud, clusters[max_idx].indices, *largest_cluster);
    if(pcl::io::savePCDFile (output_filename, *largest_cluster) == -1)
    {
        std::cerr << "saved failed" << std::endl;
    }

    //visualization
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud_colored = reg.getColoredCloud();
    //会给每个簇随机分配一个唯一的颜色
    pcl::visualization::CloudViewer viewer ("Region Growing Segmentation");
    viewer.showCloud(cloud_colored);
    while (!viewer.wasStopped ())
    {

    }
    
    return 0;
}