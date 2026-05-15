#include "ClearVulkanWindow.h"

#include <QEvent>
#include <QVulkanDeviceFunctions>
#include <QtLogging>

namespace {

class ClearVulkanRenderer final : public QVulkanWindowRenderer {
public:
    explicit ClearVulkanRenderer(ClearVulkanWindow *window)
        : m_window(window)
    {}

    void initResources() override
    {
        qInfo() << "Clear renderer initResources";
    }

    void initSwapChainResources() override
    {
        qInfo() << "Clear renderer initSwapChainResources"
                << "size:" << m_window->swapChainImageSize();
    }

    void releaseSwapChainResources() override
    {
        qInfo() << "Clear renderer releaseSwapChainResources";
    }

    void releaseResources() override
    {
        qInfo() << "Clear renderer releaseResources";
    }

    void startNextFrame() override
    {
        static int frameLogCount = 0;
        const bool logFrame = frameLogCount < 5;
        if (logFrame)
            qInfo() << "Clear renderer startNextFrame begin" << frameLogCount;

        auto *df = m_window->vulkanInstance()->deviceFunctions(m_window->device());
        VkCommandBuffer cmd = m_window->currentCommandBuffer();
        const QSize size = m_window->swapChainImageSize();

        VkClearValue clearValues[3]{};
        clearValues[0].color = clearValues[2].color = {{0.08f, 0.14f, 0.28f, 1.0f}};
        clearValues[1].depthStencil = {1.0f, 0};

        VkRenderPassBeginInfo renderPassBegin{};
        renderPassBegin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassBegin.renderPass = m_window->defaultRenderPass();
        renderPassBegin.framebuffer = m_window->currentFramebuffer();
        renderPassBegin.renderArea = {{0, 0}, {uint32_t(size.width()), uint32_t(size.height())}};
        renderPassBegin.clearValueCount = m_window->sampleCountFlagBits() > VK_SAMPLE_COUNT_1_BIT ? 3 : 2;
        renderPassBegin.pClearValues = clearValues;

        df->vkCmdBeginRenderPass(cmd, &renderPassBegin, VK_SUBPASS_CONTENTS_INLINE);
        df->vkCmdEndRenderPass(cmd);

        if (logFrame)
            qInfo() << "Clear renderer before frameReady" << frameLogCount;
        m_window->frameReady();
        m_window->markFrameRendered();
        if (logFrame) {
            qInfo() << "Clear renderer after frameReady" << frameLogCount;
            ++frameLogCount;
        }
    }

private:
    ClearVulkanWindow *m_window;
};

} // namespace

ClearVulkanWindow::ClearVulkanWindow(QWindow *parent)
    : QVulkanWindow(parent)
{}

void ClearVulkanWindow::requestRender()
{
    m_renderPending = true;
    requestUpdate();
}

void ClearVulkanWindow::markFrameRendered()
{
    m_renderPending = false;
}

bool ClearVulkanWindow::event(QEvent *event)
{
    if ((event->type() == QEvent::UpdateRequest || event->type() == QEvent::Paint) && !m_renderPending)
        return true;
    return QVulkanWindow::event(event);
}

QVulkanWindowRenderer *ClearVulkanWindow::createRenderer()
{
    qInfo() << "ClearVulkanWindow createRenderer";
    return new ClearVulkanRenderer(this);
}
