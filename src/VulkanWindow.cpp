#include "VulkanWindow.h"
#include "VolumeRenderer.h"

#include <QMouseEvent>
#include <QWheelEvent>
#include <cmath>

VulkanWindow::VulkanWindow(QWindow *parent)
    : QVulkanWindow(parent)
{}

QVulkanWindowRenderer *VulkanWindow::createRenderer()
{
    return new VolumeRenderer(this);
}

void VulkanWindow::setVolumeData(VolumeData data)
{
    m_pending = std::move(data);
    requestUpdate();
}

std::optional<VolumeData> VulkanWindow::takePendingVolume()
{
    auto v = std::move(m_pending);
    m_pending.reset();
    return v;
}

void VulkanWindow::mousePressEvent(QMouseEvent *e)
{
    m_lastMouse = e->position();
    m_dragging  = true;
}

void VulkanWindow::mouseMoveEvent(QMouseEvent *e)
{
    if (!m_dragging)
        return;
    QPointF delta = e->position() - m_lastMouse;
    m_lastMouse   = e->position();

    m_cam.azimuth   += static_cast<float>(delta.x()) * 0.005f;
    m_cam.elevation += static_cast<float>(delta.y()) * 0.005f;
    m_cam.elevation  = std::clamp(m_cam.elevation,
                                  -static_cast<float>(M_PI) * 0.49f,
                                   static_cast<float>(M_PI) * 0.49f);
    requestUpdate();
}

void VulkanWindow::wheelEvent(QWheelEvent *e)
{
    float delta = e->angleDelta().y() / 120.0f;
    m_cam.distance *= std::pow(0.9f, delta);
    m_cam.distance  = std::clamp(m_cam.distance, 0.5f, 10.0f);
    requestUpdate();
}
