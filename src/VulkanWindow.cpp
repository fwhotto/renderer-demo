#include "VulkanWindow.h"
#include "VolumeRenderer.h"

#include <QEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QtLogging>
#include <algorithm>
#include <cmath>

VulkanWindow::VulkanWindow(QWindow *parent)
    : QVulkanWindow(parent)
{}

QVulkanWindowRenderer *VulkanWindow::createRenderer()
{
    qInfo() << "VulkanWindow createRenderer";
    return new VolumeRenderer(this);
}

void VulkanWindow::setVolumeData(VolumeData data)
{
    m_pending = std::move(data);
    requestRender();
}

void VulkanWindow::requestRender()
{
    m_renderPending = true;
    requestUpdate();
}

void VulkanWindow::markFrameRendered()
{
    m_renderPending = false;
}

bool VulkanWindow::event(QEvent *event)
{
    if ((event->type() == QEvent::UpdateRequest || event->type() == QEvent::Paint) && !m_renderPending)
        return true;
    return QVulkanWindow::event(event);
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
    if (e->button() == Qt::LeftButton || e->button() == Qt::MiddleButton || e->button() == Qt::RightButton) {
        m_activeButton = e->button();
        e->accept();
    }
}

void VulkanWindow::mouseReleaseEvent(QMouseEvent *e)
{
    if (e->button() == m_activeButton) {
        m_activeButton = Qt::NoButton;
        e->accept();
    }
}

void VulkanWindow::mouseMoveEvent(QMouseEvent *e)
{
    if (m_activeButton == Qt::NoButton)
        return;

    QPointF delta = e->position() - m_lastMouse;
    m_lastMouse   = e->position();

    if (m_activeButton == Qt::LeftButton) {
        m_cam.azimuth   += static_cast<float>(delta.x()) * 0.005f;
        m_cam.elevation += static_cast<float>(delta.y()) * 0.005f;
        m_cam.elevation  = std::clamp(m_cam.elevation,
                                      -static_cast<float>(M_PI) * 0.49f,
                                       static_cast<float>(M_PI) * 0.49f);
    } else if (m_activeButton == Qt::MiddleButton) {
        const QSize sz = size();
        const float minDimension = static_cast<float>(std::max(1, std::min(sz.width(), sz.height())));
        const float panScale = 2.0f * m_cam.distance * std::tan(45.0f * static_cast<float>(M_PI) / 360.0f) / minDimension;

        const float sinA = std::sin(m_cam.azimuth);
        const float cosA = std::cos(m_cam.azimuth);
        const float sinE = std::sin(m_cam.elevation);
        const float cosE = std::cos(m_cam.elevation);

        const QVector3D right(cosA, 0.0f, -sinA);
        const QVector3D up(-sinA * sinE, cosE, -cosA * sinE);
        const QVector3D pan = right * static_cast<float>(-delta.x()) * panScale
                            + up    * static_cast<float>( delta.y()) * panScale;

        m_cam.targetX += pan.x();
        m_cam.targetY += pan.y();
        m_cam.targetZ += pan.z();
    } else if (m_activeButton == Qt::RightButton) {
        m_cam.distance *= std::pow(1.01f, static_cast<float>(delta.y()));
        m_cam.distance  = std::clamp(m_cam.distance, 0.2f, 20.0f);
    }

    requestRender();
    e->accept();
}

void VulkanWindow::wheelEvent(QWheelEvent *e)
{
    float delta = e->angleDelta().y() / 120.0f;
    m_cam.distance *= std::pow(0.9f, delta);
    m_cam.distance  = std::clamp(m_cam.distance, 0.2f, 20.0f);
    requestRender();
    e->accept();
}
