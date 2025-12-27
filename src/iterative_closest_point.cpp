#include <iostream>
#include <pcl/io/pcd_io.h>
#include <pcl/registration/icp.h>

int main(int argc, char** argv)
{
    //initialize
    if(argc!=3)
    {
        std::cerr << "Usage: " << argv[0] << "<source.pcd> <target.pcd>" << std::endl;
        return -1;
    }

    pcl::PointCloud<pcl::PointXYZRGB>::Ptr source (new pcl::PointCloud<pcl::PointXYZRGB>());
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr target (new pcl::PointCloud<pcl::PointXYZRGB>());
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr aligned (new pcl::PointCloud<pcl::PointXYZRGB>());
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr merged (new pcl::PointCloud<pcl::PointXYZRGB>());

    if(pcl::io::loadPCDFile<pcl::PointXYZRGB>(argv[1],*source) == -1)
    {
        std::cerr << "Error loading source point cloud " << argv[1] << std::endl;
        return -1;
    }
    if(pcl::io::loadPCDFile<pcl::PointXYZRGB>(argv[2],*target) == -1)
    {
        std::cerr << "Error loading target point cloud " << argv[2] << std::endl;
        return -1;
    }

    std::cout << "loaded " << source->size() << "points from source" << std::endl;
    std::cout << "loaded " << target->size() << "points from target" << std::endl;

    //icp
    pcl::IterativeClosestPoint<pcl::PointXYZRGB,pcl::PointXYZRGB> icp;
    icp.setInputSource(source);
    icp.setInputTarget(target);

    icp.setMaxCorrespondenceDistance(0.1);//对应点的最大距离
    icp.setMaximumIterations(50);
    icp.setTransformationEpsilon(1e-8);//变换的收敛阈值
    icp.setEuclideanFitnessEpsilon(1e-6);//误差的收敛阈值

    icp.align(*aligned);

    //concatenate
    *merged = *aligned + *target;

    if(icp.hasConverged())
    {
        std::cout << "\nICP converged" << std::endl;
        std::cout << "Fitness score: " << icp.getFitnessScore() << std::endl;
        std::cout << "Final transformation: \n" << icp.getFinalTransformation() << std::endl;

        pcl::io::savePCDFileASCII("../data/out_captured0406_07aligned.pcd",*aligned);
        pcl::io::savePCDFileASCII("../data/out_captured0406_07merged.pcd",*merged);
    }
    else
    {
        std::cerr << "icp did not converged" << std::endl;
        return -1;
    }

    return 0;


}