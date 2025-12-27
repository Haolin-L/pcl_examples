#include <iostream>
#include <pcl/io/pcd_io.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/filters/statistical_outlier_removal.h>

int main()
{
    //initialize
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZRGB>);
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud_filtered (new pcl::PointCloud<pcl::PointXYZRGB>);

    pcl::PCDReader reader;
    reader.read<pcl::PointXYZRGB> ("../data/out_captured0406.pcd",*cloud);

    std::cerr << "cloud before filter " << std::endl;
    std::cerr << *cloud << std::endl;

    //statistical remove
    pcl::StatisticalOutlierRemoval<pcl::PointXYZRGB> sor;
    sor.setInputCloud(cloud);
    sor.setMeanK(50);
    sor.setStddevMulThresh(1.0);
    sor.filter(*cloud_filtered);
    //公式,某个点离他k个最近邻居的平均距离>全局均值+全局标准差*阈值,则判定孤立

    std::cerr << "cloud after filter " << std::endl;
    std::cerr << *cloud_filtered << std::endl;

    pcl::PCDWriter writer;
    writer.write<pcl::PointXYZRGB>("../data/out_captured0406_inliers.pcd",*cloud_filtered,false);

    sor.setNegative(true);
    sor.filter(*cloud_filtered);
    writer.write<pcl::PointXYZRGB>("../data/out_captured0406_outliers.pcd",*cloud_filtered,false);

    return 0;

}