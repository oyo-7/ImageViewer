1. 安装 Qt 6 和 MinGW。
2. 自己编译一份 OpenCV（或者下载预编译版），记下 `install` 路径。
3. 用 Qt Creator 打开你的 `CMakeLists.txt`。
4. 在 Qt Creator 左侧点击“项目”，在 CMake 配置中，**添加一个变量**：
   - Name: `OpenCV_DIR`
   - Value: `E:/他的电脑/自己的路径/opencv-build/install/lib/cmake/opencv4`
5. 点击“运行 CMake”，构建，运行。