#include <iostream>
#include <pcl/ModelCoefficients.h>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/method_types.h>
#include <pcl/sample_consensus/model_types.h>
#include <pcl/segmentation/sac_segmentation.h>
#include <pcl/filters/extract_indices.h>
#include <pcl/filters/voxel_grid.h>

int main()
{
    //initialize
    pcl::PCLPointCloud2::Ptr cloud_blob (new pcl::PCLPointCloud2()), 
                            cloud_filtered_blob(new pcl::PCLPointCloud2());
    pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud_filtered (new pcl::PointCloud<pcl::PointXYZRGB>()),
                                           cloud_p (new pcl::PointCloud<pcl::PointXYZRGB>()),
                                           cloud_f (new pcl::PointCloud<pcl::PointXYZRGB>());

    pcl::PCDReader reader;
    reader.read ("../data/out_captured0407.pcd",*cloud_blob);
    
    std::cerr << "cloud before filter " << cloud_blob->width * cloud_blob->height << std::endl;

    //voxel grid
    pcl::VoxelGrid<pcl::PCLPointCloud2> sor;
    sor.setInputCloud (cloud_blob);
    sor.setLeafSize (0.01f,0.01f,0.01f);
    sor.filter (*cloud_filtered_blob);

    //convert from PCLPointCloud2 to PointXYZRGB
    pcl::fromPCLPointCloud2 (*cloud_filtered_blob,*cloud_filtered);

    std::cerr << "cloud after filter " << cloud_filtered->width * cloud_filtered->height << std::endl;

    //save file
    pcl::PCDWriter writer;
    writer.write<pcl::PointXYZRGB> ("../data/out_captured0407_downsampled.pcd",*cloud_filtered,false);

    //seg
    pcl::ModelCoefficients::Ptr coefficients (new pcl::ModelCoefficients());
    pcl::PointIndices::Ptr inliers (new pcl::PointIndices());
    pcl::SACSegmentation<pcl::PointXYZRGB> seg;
    seg.setModelType (pcl::SACMODEL_PLANE);
    seg.setMethodType (pcl::SAC_RANSAC);
    seg.setMaxIterations (1000);
    seg.setDistanceThreshold (0.01);

    //extract
    pcl::ExtractIndices<pcl::PointXYZRGB> extract;
    int i = 0, nr_points = (int)cloud_filtered->size();
    while (cloud_filtered->size() > 0.3 * nr_points)
    {
        seg.setInputCloud (cloud_filtered);
        seg.segment (*inliers, *coefficients);
        if(inliers->indices.size() == 0)
        {
            std::cerr << "couldn't estimate a planar model";
            break;
        }
        extract.setInputCloud (cloud_filtered);
        extract.setIndices (inliers);
        extract.setNegative (false);
        extract.filter (*cloud_p);

        std::stringstream ss;
        ss << "../data/out_captured0406_" << i << ".pcd";
        writer.write<pcl::PointXYZRGB> (ss.str (), *cloud_p, false);

        extract.setNegative(true);
        extract.filter(*cloud_f);
        cloud_filtered.swap(cloud_f);
        i++;
    }

    return 0;


}