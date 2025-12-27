# Doxygen

```bash
#安装
sudo apt update
sudo apt install doxygen
sudo apt install graphviz (生成调用图,继承图)
#使用
cd your_workspace
doxygen -g Doxyfile && \
sed -i "s|^INPUT.*= .*|INPUT = .|; \
        s|^RECURSIVE.*= .*|RECURSIVE = YES|; \
        s|^EXTRACT_ALL.*= .*|EXTRACT_ALL = YES|; \
        s|^HAVE_DOT.*= .*|HAVE_DOT = YES|" Doxyfile && \
doxygen Doxyfile && \
echo "✅ 文档生成成功！运行以下命令查看："; \
echo "cd html && python3 -m http.server 8000"

#查询
http://localhost:8000
```



># 为什么要用Doxygen
>
>- 自动生成专业文档
>- 和代码同步更新
>- 支持关系可视化
>- 提升代码可读性和可维护性
>- 团队协作友好
>- 免费开源,跨平台,支持多种语言(C/C++首选,java,python)



### 常见命令

| 命令                | 作用                          |
| ------------------- | ----------------------------- |
| @brief              | 简短描述(必写)                |
| @details            | 详细说明(可多行)              |
| @param[in]          | 输入参数                      |
| @param[out]         | 输出参数                      |
| @param[in][out]     | 输入输出参数                  |
| @return             | 返回值说明                    |
| @note               | 注意事项                      |
| @warning            | 警告                          |
| @see                | 参考其他类/函数               |
| @code...@endcode    | 插入代码示例                  |
| @ingroup group_name | 归入分组(需先定义`\defgroup`) |



### 示例

- #### 普通函数

```bash
/**
 * @brief 计算点云的包围盒对角线长度
 * @param[in] cloud 输入点云（必须非空）
 * @return 包围盒的空间对角线长度；若点云为空则返回 -1
 * @note 该函数仅使用 XYZ 坐标，忽略其他字段
 * 
 * @code
 * auto bbox_len = computeBoundingBoxDiagonal(cloud);
 * if (bbox_len > 0) {
 *     std::cout << "Scene size: " << bbox_len << " meters\n";
 * }
 * @endcode
 */
float computeBoundingBoxDiagonal(const pcl::PointCloud<pcl::PointXYZ>::ConstPtr& cloud);
```



- #### 类+构造函数+成员函数

```bash
/**
 * @brief 点云平面分割器
 * @details 使用 RANSAC 算法拟合并移除最大平面，
 * 可用于地面滤波或桌面物体提取。
 */
class PlaneSegmenter {
public:
    /**
     * @brief 构造函数
     * @param[in] distance_threshold 点到平面的最大距离（单位：米），默认 0.02
     */
    explicit PlaneSegmenter(float distance_threshold = 0.02f);

    /**
     * @brief 执行平面分割
     * @param[in] input 输入点云
     * @param[out] plane_cloud 提取的平面点云（可为 nullptr）
     * @param[out] rest_cloud 非平面点云（可为 nullptr）
     * @return 是否成功找到平面
     * @warning 若输入点数 < 3，将返回 false
     */
    bool segment(
        const pcl::PointCloud<pcl::PointXYZ>::ConstPtr& input,
        pcl::PointCloud<pcl::PointXYZ>::Ptr& plane_cloud,
        pcl::PointCloud<pcl::PointXYZ>::Ptr& rest_cloud);

private:
    float threshold_;
};
```



- #### 模板类

```bash
/**
 * @brief 通用点云滤波器基类（模板）
 * @tparam PointT 点类型，如 pcl::PointXYZ, pcl::PointXYZRGB
 * 
 * 用户可继承此类实现自定义滤波逻辑。
 */
template<typename PointT>
class CloudFilter {
public:
    /**
     * @brief 虚函数：执行滤波
     * @param[in] input 输入点云
     * @return 滤波后的点云指针
     */
    virtual typename pcl::PointCloud<PointT>::Ptr apply(
        const typename pcl::PointCloud<PointT>::ConstPtr& input) = 0;

    virtual ~CloudFilter() = default;
};
```



- #### 命名空间+分组

```bash
/**
 * @defgroup filtering 点云滤波模块
 * @brief 包含统计滤波、体素滤波、半径滤波等去噪方法
 * @{
 */

namespace pcl_utils {

/**
 * @brief 使用半径滤波移除孤立点
 * @param[in] cloud 输入点云
 * @param[in] radius 搜索半径（米）
 * @param[in] min_neighbors 最小邻域点数
 * @return 滤波后点云
 * @ingroup filtering
 */
pcl::PointCloud<pcl::PointXYZ>::Ptr radiusOutlierRemoval(
    const pcl::PointCloud<pcl::PointXYZ>::ConstPtr& cloud,
    float radius = 0.05f,
    int min_neighbors = 5);

} // namespace pcl_utils

/** @} */ // end of group
```



- #### 文件头注释(一般放在.h顶部)

```bash
/**
 * @file registration.h
 * @brief 点云配准工具集
 * @author Your Name
 * @date 2025-12-26
 * @version 1.0
 * 
 * 支持 ICP、NDT 等主流配准算法，提供统一接口。
 */
```



- #### 宏定义注释

```bash
/**
 * @brief 默认体素分辨率（单位：米）
 * @details 适用于室内场景（~1cm 精度）
 */
#define DEFAULT_VOXEL_SIZE 0.01f
```





># tips
>
>- 所有注释写在 **`.h` 头文件**中效果最好（用户只需看头文件就知道怎么用）。
>- 即使不写 `@details`，只要写了 `@brief` + 参数说明，文档就非常有用。
>- 用 `@code ... @endcode` 插入示例，能极大提升可用性

# 

