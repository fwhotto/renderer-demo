#include "MainWindow.h"
#include "VulkanWindow.h"
#include "VolumeLoader.h"

#include <QApplication>
#include <QAction>
#include <QDockWidget>
#include <QFileDialog>
#include <QLabel>
#include <QMenuBar>
#include <QSlider>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(VulkanWindow *vkWin, QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Medical Image Renderer");
    resize(1280, 800);

    auto *placeholder = new QLabel("Initializing Vulkan renderer...", this);
    placeholder->setAlignment(Qt::AlignCenter);
    setCentralWidget(placeholder);

    // Dock with window/level sliders.
    auto *dock       = new QDockWidget("Window / Level", this);
    auto *dockWidget = new QWidget(dock);
    auto *layout     = new QVBoxLayout(dockWidget);

    layout->addWidget(new QLabel("Center"));
    m_centerSlider = new QSlider(Qt::Horizontal, dockWidget);
    m_centerSlider->setRange(-1000, 3000);
    m_centerSlider->setValue(400);
    layout->addWidget(m_centerSlider);

    layout->addWidget(new QLabel("Width"));
    m_widthSlider = new QSlider(Qt::Horizontal, dockWidget);
    m_widthSlider->setRange(1, 4000);
    m_widthSlider->setValue(2000);
    layout->addWidget(m_widthSlider);

    layout->addStretch();
    dock->setWidget(dockWidget);
    addDockWidget(Qt::RightDockWidgetArea, dock);

    // Status bar info label.
    m_statusLabel = new QLabel("Open a NRRD image via File > Open Image...");
    statusBar()->addWidget(m_statusLabel);

    // Menu.
    auto *fileMenu   = menuBar()->addMenu("File");
    auto *openAction = fileMenu->addAction("Open Image...");
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);

    // Slider → camera state.
    connect(m_centerSlider, &QSlider::valueChanged, this, [this](int v) {
        if (!m_vkWin)
            return;
        m_vkWin->cameraStateRef().windowCenter = static_cast<float>(v);
        m_vkWin->requestRender();
    });
    connect(m_widthSlider, &QSlider::valueChanged, this, [this](int v) {
        if (!m_vkWin)
            return;
        m_vkWin->cameraStateRef().windowWidth = static_cast<float>(v);
        m_vkWin->requestRender();
    });

    if (vkWin)
        attachVulkanWindow(vkWin);
}

void MainWindow::attachVulkanWindow(QVulkanWindow *vkWin)
{
    m_vkWin = qobject_cast<VulkanWindow *>(vkWin);

    qInfo() << "Creating Vulkan window container";
    QWidget *container = QWidget::createWindowContainer(vkWin, this);
    container->setMinimumSize(640, 480);
    qInfo() << "Setting Vulkan central widget";
    setCentralWidget(container);
    qInfo() << "Vulkan central widget set";

    if (m_vkWin) {
        connect(m_vkWin, &VulkanWindow::volumeLoaded, this, &MainWindow::onVolumeLoaded);
        showStatusMessage("Open a NRRD image via File > Open Image...");
    } else {
        showStatusMessage("Clear-only Vulkan renderer attached");
    }
}

void MainWindow::showStatusMessage(const QString &message)
{
    m_statusLabel->setText(message);
}

void MainWindow::openImage()
{
    QString path = QFileDialog::getOpenFileName(
        this, "Open Medical Image", {},
        "Medical Images (*.nrrd *.nii *.nii.gz *.dcm *.mhd *.mha);;All Files (*)"
    );
    if (path.isEmpty())
        return;

    m_statusLabel->setText("Loading " + path + " …");
    QApplication::processEvents();

    auto result = VolumeLoader::load(path.toStdString());
    if (!result) {
        m_statusLabel->setText("Failed to load: " + path);
        return;
    }
    if (!m_vkWin) {
        m_statusLabel->setText("Loaded image, but Vulkan renderer is not available");
        return;
    }
    m_statusLabel->setText(QString("Loaded %1×%2×%3 voxels")
        .arg(result->size[0]).arg(result->size[1]).arg(result->size[2]));
    m_vkWin->setVolumeData(std::move(*result));
}

void MainWindow::onVolumeLoaded(float minVal, float maxVal)
{
    // Set sliders to the data range; default to soft-tissue window.
    int center = static_cast<int>((minVal + maxVal) * 0.5f);
    m_centerSlider->setRange(static_cast<int>(minVal), static_cast<int>(maxVal));
    m_centerSlider->setValue(400);
    m_widthSlider->setRange(1, static_cast<int>(maxVal - minVal));
    m_widthSlider->setValue(2000);
    (void)center;
}
