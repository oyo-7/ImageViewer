cmake_minimum_required(VERSION 3.16)
project(ImageViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)        # 自动处理 Qt 的元对象编译器
set(CMAKE_AUTOUIC ON)        # 自动处理 .ui 文件（虽然我们没用，但习惯性开启）

# 设置 OpenCV 路径（改为你自己的安装路径）
find_package(OpenCV REQUIRED)
# 查找 Qt6 和 OpenCV
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

# 添加可执行文件
add_executable(${PROJECT_NAME}
    main.cpp
    MainWindow.cpp
    MainWindow.h
)

# 链接库
target_link_libraries(${PROJECT_NAME}
    Qt6::Widgets
    ${OpenCV_LIBS}
)

# （可选）如果 OpenCV 头文件路径没自动包含，手动加一下
target_include_directories(${PROJECT_NAME} PRIVATE ${OpenCV_INCLUDE_DIRS})