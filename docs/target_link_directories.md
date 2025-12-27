# target_link_directories

```bash
#include_directories
include_directories(${PCL_INCLUDE_DIRS})  # 全局生效！

add_executable(a a.cpp)
add_executable(b b.cpp)   # ← b 也被迫包含 PCL 头文件！
add_executable(c c.cpp)   # ← c 也是！

#target_link_directories
add_executable(a a.cpp)
target_include_directories(a PRIVATE ${PCL_INCLUDE_DIRS})  # 只 a 用

add_executable(b b.cpp)  # b 完全干净
```





># 好处
>
>- 依赖显示声明
>- 作用域分离:private表示只给目标用
>- 支持传递依赖:可支持public/private