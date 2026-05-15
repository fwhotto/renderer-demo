#pragma once

#include <QVulkanWindow>

class ClearVulkanWindow : public QVulkanWindow {
    Q_OBJECT
public:
    explicit ClearVulkanWindow(QWindow *parent = nullptr);

    QVulkanWindowRenderer *createRenderer() override;
    void requestRender();
    void markFrameRendered();

protected:
    bool event(QEvent *event) override;

private:
    bool m_renderPending = true;
};
