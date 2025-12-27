# Config.cmake

```bash
#Config.cmake
Config.cmake 是代码调用第三方库时其提供的关于如何调用库文件头文件的使用指南,不会设置编译选项,由自己设置
#编译选项
-Debug,输出info,运行慢
-Release,优化代码,运行快
#编译方式
cmake -DCMAKE_BUILD_TYPE=Release ..   # 自动加 -O3 -DNDEBUG
cmake -DCMAKE_BUILD_TYPE=Debug ..     # 自动加 -g -O0
```

