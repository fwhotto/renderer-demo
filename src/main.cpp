#include <QApplication>
#include <QStringList>
#include <QTimer>
#include <QVulkanInstance>
#include <QtLogging>
#include "ClearVulkanWindow.h"
#include "MainWindow.h"
#include "VulkanWindow.h"

#include <memory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("renderer-demo");

    qInfo() << "Qt platform:" << QGuiApplication::platformName();

    const bool noVulkan = app.arguments().contains("--no-vulkan");
    const bool clearOnly = app.arguments().contains("--vulkan-clear-only");
    const bool topLevelClear = app.arguments().contains("--vulkan-top-level-clear");

    std::unique_ptr<QVulkanInstance> inst;
    std::unique_ptr<QVulkanWindow> vkWin;
    if (!noVulkan) {
        inst = std::make_unique<QVulkanInstance>();
#ifndef NDEBUG
        inst->setLayers({"VK_LAYER_KHRONOS_validation"});
#endif
        if (!inst->create())
            qFatal("Failed to create Vulkan instance: %d", inst->errorCode());
        qInfo() << "Vulkan instance created";

        vkWin.reset((clearOnly || topLevelClear)
            ? static_cast<QVulkanWindow *>(new ClearVulkanWindow())
            : static_cast<QVulkanWindow *>(new VulkanWindow()));
        vkWin->setVulkanInstance(inst.get());
    }

    MainWindow mainWin(topLevelClear ? nullptr : qobject_cast<VulkanWindow *>(vkWin.get()));
    if (!topLevelClear && vkWin && !qobject_cast<VulkanWindow *>(vkWin.get()))
        mainWin.attachVulkanWindow(vkWin.get());
    mainWin.move(80, 80);
    if (noVulkan) {
        mainWin.showStatusMessage("Started with --no-vulkan; Qt shell only");
        qInfo() << "Skipping Vulkan initialization";
    } else if (clearOnly || topLevelClear) {
        mainWin.showStatusMessage("Starting clear-only Vulkan renderer...");
        qInfo() << "Using clear-only Vulkan renderer"
                << (topLevelClear ? "as top-level window" : "embedded");
    }
    mainWin.show();
    qInfo() << "Main window requested visible:" << mainWin.isVisible()
            << "geometry:" << mainWin.geometry();

    if (topLevelClear && vkWin) {
        vkWin->setTitle("renderer-demo clear Vulkan top-level");
        vkWin->resize(800, 600);
        vkWin->show();
        qInfo() << "Top-level Vulkan window shown";
    }

    auto *heartbeat = new QTimer(&mainWin);
    QObject::connect(heartbeat, &QTimer::timeout, &mainWin, []() {
        qInfo() << "UI heartbeat";
    });
    heartbeat->start(1000);

    QTimer::singleShot(100, &mainWin, [&mainWin]() {
        mainWin.showNormal();
        mainWin.raise();
        mainWin.activateWindow();
        if (auto *handle = mainWin.windowHandle())
            handle->requestActivate();
        qInfo() << "Main window activated:" << mainWin.isVisible()
                << "geometry:" << mainWin.geometry();
    });

    return app.exec();
}
