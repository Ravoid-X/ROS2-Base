## 编译
colcon build --symlink-install
>--symlink-install 允许修改 python/yaml 文件后无需重新编译即可生效

>如果在 Jetson 上编译很慢，可以限制并行数

colcon build --symlink-install --parallel-workers 2