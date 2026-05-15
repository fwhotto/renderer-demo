#include <QApplication>
#include <QStringList>
#include <QTimer>
#include <QVulkanInstance>
#include <QtLogging>
#include "MainWindow.h"
#include "VulkanWindow.h"

#include <memory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("renderer-demo");

    qInfo() << "Qt platform:" << QGuiApplication::platformName();

    MainWindow mainWin;
    mainWin.move(80, 80);
    mainWin.show();
    mainWin.raise();
    mainWin.activateWindow();
    qInfo() << "Main window requested visible:" << mainWin.isVisible()
            << "geometry:" << mainWin.geometry();

    const bool noVulkan = app.arguments().contains("--no-vulkan");
    if (noVulkan) {
        mainWin.showStatusMessage("Started with --no-vulkan; Qt shell only");
        qInfo() << "Skipping Vulkan initialization";
    }

    QTimer::singleShot(100, &mainWin, [&mainWin]() {
        mainWin.showNormal();
        mainWin.raise();
        mainWin.activateWindow();
        if (auto *handle = mainWin.windowHandle())
            handle->requestActivate();
        qInfo() << "Main window activated:" << mainWin.isVisible()
                << "geometry:" << mainWin.geometry();
    });

    std::unique_ptr<QVulkanInstance> inst;
    if (!noVulkan) {
        QTimer::singleShot(500, &mainWin, [&mainWin, &inst]() {
            inst = std::make_unique<QVulkanInstance>();
#ifndef NDEBUG
            inst->setLayers({"VK_LAYER_KHRONOS_validation"});
#endif
            if (!inst->create()) {
                mainWin.showStatusMessage(QString("Failed to create Vulkan instance: %1").arg(inst->errorCode()));
                qWarning() << "Failed to create Vulkan instance:" << inst->errorCode();
                return;
            }
            qInfo() << "Vulkan instance created";

            auto *vkWin = new VulkanWindow();
            vkWin->setVulkanInstance(inst.get());
            mainWin.attachVulkanWindow(vkWin);
            qInfo() << "Vulkan window attached";
        });
    }

    return app.exec();
}
