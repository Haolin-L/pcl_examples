# pcl_examples

> 一些pcl的常用示例代码

[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![Version](https://img.shields.io/github/v/release/your-username/your-repo?display_name=tag)](https://github.com/your-username/your-repo/releases)
[![Build Status](https://img.shields.io/github/actions/workflow/status/your-username/your-repo/ci.yml?branch=main)](https://github.com/your-username/your-repo/actions)

## 📌 简介

- 项目旨在提供一些常用的pcl示例代码, 包括但不限于:
  - 点云的读取和写入
  - 点云的可视化
  - 点云的滤波
  - 点云的分割
  - 点云的配准
- 代码清晰,注释下有详细的说明, 比官方文档更易理解           
  



## 🚀 快速开始

### 安装

```bash
# 更新包管理器
sudo apt update

# 安装PCL库和依赖
sudo apt install -y libpcl-dev pcl-tools

# 安装CMake和构建工具
sudo apt install -y cmake build-essential

# 安装OpenMP支持（可选）
sudo apt install -y libomp-dev

# 安装其他可能的依赖
sudo apt install -y libeigen3-dev libflann-dev libvtk7-dev
```

### 构建和运行项目
```bash
# 进入项目目录
cd /pcl_examples

# 创建构建目录
mkdir build && cd build

# 配置项目
cmake ..

# 编译项目
make -j$(nproc)

# 运行示例程序
./src/pcd_read                    # 读取点云文件
./src/pcd_write                   # 写入点云文件
./src/voxel_grid                  # 体素网格滤波
./src/statistical_removal        # 统计离群点移除
./src/region_growing_segmentation # 区域生长分割
./src/iterative_closest_point ../data/out_captured0406.pcd ../data/out_captured0406_0.pcd  # ICP配准
```

## 已知问题
- 代码中使用了一些魔法数字,导致代码的可读性和可维护性下降
- 未优化性能

## 未来工作
- 避免使用魔法数字,使用const常量来存储这些数字
- 优化性能,使用OpenMP并行计算

## 联系方式
- 邮箱: 3562353198@qq.com


 


