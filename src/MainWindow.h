#pragma once
#include <QMainWindow>

class QVulkanWindow;
class VulkanWindow;
class QSlider;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(VulkanWindow *vkWin = nullptr, QWidget *parent = nullptr);
    void attachVulkanWindow(QVulkanWindow *vkWin);
    void showStatusMessage(const QString &message);

private slots:
    void openImage();
    void onVolumeLoaded(float minVal, float maxVal);

private:
    VulkanWindow *m_vkWin = nullptr;
    QSlider      *m_centerSlider;
    QSlider      *m_widthSlider;
    QLabel       *m_statusLabel;
};
