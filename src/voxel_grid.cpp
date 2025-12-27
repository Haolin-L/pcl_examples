/**
 * @brief 对点云进行体素下采样
 * @param cloud 输入点云
 * @return 下采样后的点云
 */
#include <iostream>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl/point_cloud.h>
#include <pcl/filters/voxel_grid.h>

int main()
{
    //initialize
    pcl::PCLPointCloud2::Ptr cloud (new pcl::PCLPointCloud2());
    pcl::PCLPointCloud2::Ptr cloud_filtered (new pcl::PCLPointCloud2());
    /*
    pcl::PointCloud<T>,需要知道点云的具体类型,,强类型
    pcl::PCLPointCloud2,自动匹配,不需要知道点云的具体类型,但只用于读取,无法用于需要调用具体点数据的算法
    */    
    pcl::PCDReader reader;
    reader.read("../data/out_captured0406.pcd",*cloud);

    std::cerr << "cloud before filter " << cloud->width * cloud->height
              << "data points (" << pcl::getFieldsList (*cloud)   
              << " )" << std::endl;

    //voxel_grid
    pcl::VoxelGrid<pcl::PCLPointCloud2> sor;
    sor.setInputCloud(cloud);
    sor.setLeafSize(0.01f,0.01f,0.01f);
    sor.filter(*cloud_filtered);

    std::cerr << "cloud after filter " << cloud_filtered->width * cloud_filtered->height
              << "data points (" << pcl::getFieldsList (*cloud_filtered)   
              << " )" << std::endl;

    //保存          
    pcl::PCDWriter writer;
    writer.write("../data/out_captured0406_downsampled.pcd",*cloud_filtered,
                Eigen::Vector4f::Zero(), Eigen::Quaternionf::Identity(),false);
    /*
    void write(
    const std::string& file_name,
    const pcl::PCLPointCloud2& cloud,
    const Eigen::Vector4f& origin = Eigen::Vector4f::Zero(),平移量
    const Eigen::Quaternionf& orientation = Eigen::Quaternionf::Identity(),旋转量
    bool binary = false ASCII码格式
    );
    */

    return 0;
}