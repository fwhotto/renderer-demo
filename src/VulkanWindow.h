#pragma once
#include <QVulkanWindow>
#include <optional>
#include "VolumeLoader.h"

struct CameraState {
    float azimuth      = 0.0f;
    float elevation    = 0.3f;
    float distance     = 2.5f;
    float targetX      = 0.0f;
    float targetY      = 0.0f;
    float targetZ      = 0.0f;
    float windowCenter = 400.0f;
    float windowWidth  = 2000.0f;
    float stepScale    = 1.0f;
};

class VulkanWindow : public QVulkanWindow {
    Q_OBJECT
public:
    explicit VulkanWindow(QWindow *parent = nullptr);

    QVulkanWindowRenderer *createRenderer() override;

    void setVolumeData(VolumeData data);
    void requestRender();
    void markFrameRendered();

    const CameraState &cameraState() const { return m_cam; }
    CameraState       &cameraStateRef()    { return m_cam; }
    std::optional<VolumeData> takePendingVolume();

signals:
    void volumeLoaded(float minVal, float maxVal);

protected:
    bool event(QEvent *event) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void wheelEvent(QWheelEvent *e) override;

private:
    CameraState               m_cam;
    QPointF                   m_lastMouse;
    Qt::MouseButton           m_activeButton = Qt::NoButton;
    bool                      m_renderPending = true;
    std::optional<VolumeData> m_pending;
};
