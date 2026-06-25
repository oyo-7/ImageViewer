#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QScrollArea>
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QPixmap>
#include <opencv2/opencv.hpp>

class MainWindow : public QMainWindow
{
    Q_OBJECT   // 有了这个宏，才能使用信号槽

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void openImage();          // 打开图片
    void saveImage();          // 保存图片
    void toGrayscale();        // 转为灰度图
    void toEdgeDetection();    // 边缘检测 (Canny)
    void resetImage();         // 恢复原始图片

private:
    void setupUI();            // 初始化界面
    void displayMat(const cv::Mat &mat); // 将 OpenCV Mat 显示在界面上

    QLabel *imageLabel;        // 用于显示图片的标签
    QScrollArea *scrollArea;   // 滚动区域，包裹 imageLabel

    cv::Mat currentMat;        // 当前显示的 OpenCV 图像数据 (BGR格式)
    cv::Mat originalMat;       // 备份原始图像，用于“重置”功能
};

#endif // MAINWINDOW_H