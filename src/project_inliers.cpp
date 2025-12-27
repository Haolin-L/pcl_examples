//投影到二维平面/其他模型,参数可自己设定
#include <iostream>
#include <pcl/io/pcd_io.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/ModelCoefficients.h>
#include <pcl/filters/project_inliers.h>

int main()
{
    //initialize
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZRGB>);
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud_projected (new pcl::PointCloud<pcl::PointXYZRGB>);    

    pcl::PCDReader reader;
    reader.read("../data/out_captured0406.pcd",*cloud);

    std::cerr << "cloud before projection: " << std::endl;
    for(const auto&point:*cloud)
    {
        std::cerr << " " << point.x
                  << " " << point.y
                  << " " << point.z
                  << std::endl;
    }

    //set coefficients
    pcl::ModelCoefficients::Ptr coefficients (new pcl::ModelCoefficients());
    coefficients->values.resize(4);
    coefficients->values[0] = coefficients->values[1] = 0;
    coefficients->values[2] = 1;
    coefficients->values[3] = 0;
    //z=0

    //create projection
    pcl::ProjectInliers<pcl::PointXYZRGB> proj;
    proj.setModelType(pcl::SACMODEL_PLANE);
    proj.setInputCloud(cloud);
    proj.setModelCoefficients(coefficients);
    proj.filter(*cloud_projected);

    std::cerr << "cloud after projection" << std::endl;
    for(const auto&point:*cloud_projected)
    {
        std::cerr << " " << point.x
                  << " " << point.y
                  << " " << point.z
                  << std::endl;
    }
    
    //保存
    pcl::PCDWriter writer;
    writer.write("../data/out_captured0406_projected.pcd",*cloud_projected,false);

    return 0;
}