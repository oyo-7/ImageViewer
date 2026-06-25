#include "MainWindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDebug>
#include <QVBoxLayout>
#include <QPushButton> // 虽然我们用菜单，但以防万一
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    // 1. 设置中央控件：一个滚动区域
    scrollArea = new QScrollArea;
    scrollArea->setBackgroundRole(QPalette::Dark);
    scrollArea->setWidgetResizable(true); // 允许缩放时调整

    imageLabel = new QLabel;
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setBackgroundRole(QPalette::Base);
    imageLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    imageLabel->setScaledContents(false); // 不拉伸，保持原始比例

    scrollArea->setWidget(imageLabel);
    setCentralWidget(scrollArea);

    // 2. 创建菜单栏
    auto *fileMenu = menuBar()->addMenu("文件(&F)");
    auto *processMenu = menuBar()->addMenu("处理(&P)");

    // --- 文件菜单 ---
    QAction *openAction = new QAction("打开(&O)", this);
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);
    fileMenu->addAction(openAction);

    QAction *saveAction = new QAction("保存(&S)", this);
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveImage);
    fileMenu->addAction(saveAction);

    fileMenu->addSeparator();
    QAction *exitAction = new QAction("退出(&X)", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(exitAction);

    // --- 处理菜单 ---
    QAction *grayAction = new QAction("灰度化", this);
    connect(grayAction, &QAction::triggered, this, &MainWindow::toGrayscale);
    processMenu->addAction(grayAction);

    QAction *edgeAction = new QAction("边缘检测 (Canny)", this);
    connect(edgeAction, &QAction::triggered, this, &MainWindow::toEdgeDetection);
    processMenu->addAction(edgeAction);

    QAction *resetAction = new QAction("重置原图", this);
    connect(resetAction, &QAction::triggered, this, &MainWindow::resetImage);
    processMenu->addAction(resetAction);

    // 3. 工具栏（快捷按钮）
    QToolBar *toolBar = addToolBar("工具栏");
    toolBar->addAction(openAction);
    toolBar->addAction(saveAction);
    toolBar->addSeparator();
    toolBar->addAction(grayAction);
    toolBar->addAction(edgeAction);
    toolBar->addAction(resetAction);

    // 4. 状态栏提示
    statusBar()->showMessage("就绪，请打开一张图片");
}

// 【核心转换函数】将 OpenCV 的 Mat 显示在 Qt 的 Label 上
void MainWindow::displayMat(const cv::Mat &mat)
{
    if (mat.empty()) {
        imageLabel->setText("图片为空");
        return;
    }

    // 注意：OpenCV 默认是 BGR，必须转为 RGB 才能在 Qt 中显示正确颜色
    cv::Mat rgbMat;
    if (mat.channels() == 3) {
        cv::cvtColor(mat, rgbMat, cv::COLOR_BGR2RGB);
    } else {
        rgbMat = mat; // 灰度图直接显示
    }

    // 构造 QImage，注意数据的步长 (step)
    QImage qimg(rgbMat.data, rgbMat.cols, rgbMat.rows,
                static_cast<int>(rgbMat.step), // step 可能不是单纯的 cols*channels，必须用这个
                (rgbMat.channels() == 3) ? QImage::Format_RGB888 : QImage::Format_Grayscale8);

    // 转换为 QPixmap 并缩放以适应窗口（但保持比例）
    QPixmap pixmap = QPixmap::fromImage(qimg);
    // 如果图片太大，缩放到窗口的合适大小，但保留滚轮查看原始大小的能力
    // 这里我们保持原始像素，让滚动条来发挥
    imageLabel->setPixmap(pixmap);
    imageLabel->adjustSize(); // 调整 label 大小以适应图片

    // 显示图片尺寸在状态栏
    statusBar()->showMessage(QString("图片尺寸: %1 x %2")
                                 .arg(mat.cols).arg(mat.rows));
}

// ---------- 槽函数实现 ----------
void MainWindow::openImage()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "选择图片", "", "Image Files (*.png *.jpg *.jpeg *.bmp *.tif)");
    if (fileName.isEmpty()) return;

    // 使用 OpenCV 读取
    cv::Mat img = cv::imread(fileName.toStdString());
    if (img.empty()) {
        QMessageBox::warning(this, "错误", "无法加载图片！");
        return;
    }

    originalMat = img.clone(); // 备份原始
    currentMat = img.clone();
    displayMat(currentMat);
    setWindowTitle("图像查看器 - " + fileName);
}

void MainWindow::saveImage()
{
    if (currentMat.empty()) {
        QMessageBox::warning(this, "错误", "没有图片可保存！");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "保存图片", "", "PNG (*.png);;JPEG (*.jpg *.jpeg)");
    if (fileName.isEmpty()) return;

    // 保存时注意：currentMat 可能是 BGR 或 灰度，cv::imwrite 直接支持
    cv::imwrite(fileName.toStdString(), currentMat);
    statusBar()->showMessage("图片已保存: " + fileName);
}

void MainWindow::toGrayscale()
{
    if (currentMat.empty()) return;
    if (currentMat.channels() == 1) {
        statusBar()->showMessage("已经是灰度图了");
        return;
    }

    cv::Mat gray;
    cv::cvtColor(currentMat, gray, cv::COLOR_BGR2GRAY);
    currentMat = gray; // 修改当前数据
    displayMat(currentMat);
    statusBar()->showMessage("已转换为灰度图");
}

void MainWindow::toEdgeDetection()
{
    if (currentMat.empty()) return;

    cv::Mat gray, edges;
    // Canny 算法需要灰度图，如果不是灰度图则转换
    if (currentMat.channels() == 3) {
        cv::cvtColor(currentMat, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = currentMat.clone();
    }

    // 使用 Canny 边缘检测，阈值 50 和 150
    cv::Canny(gray, edges, 50, 150);
    currentMat = edges; // 替换当前数据
    displayMat(currentMat);
    statusBar()->showMessage("已完成边缘检测 (Canny)");
}

void MainWindow::resetImage()
{
    if (originalMat.empty()) {
        statusBar()->showMessage("没有原始图片可恢复");
        return;
    }
    currentMat = originalMat.clone();
    displayMat(currentMat);
    statusBar()->showMessage("已恢复到原始图片");
}
