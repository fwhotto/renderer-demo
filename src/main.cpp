#include <QApplication>
#include <QMainWindow>
#include <QMenuBar>
#include <QFileDialog>
#include <QStatusBar>
#include <QLabel>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Medical Image Renderer");
    window.resize(1280, 720);

    auto *fileMenu = window.menuBar()->addMenu("File");

    auto *openAction = fileMenu->addAction("Open Image...");
    QObject::connect(openAction, &QAction::triggered, [&window]() {
        QString path = QFileDialog::getOpenFileName(
            &window,
            "Open Medical Image",
            {},
            "Medical Images (*.nii *.nii.gz *.dcm *.mhd *.mha);;All Files (*)"
        );
        if (!path.isEmpty())
            window.statusBar()->showMessage("Loaded: " + path);
    });

    auto *central = new QLabel("Open a medical image via File > Open Image...", &window);
    central->setAlignment(Qt::AlignCenter);
    window.setCentralWidget(central);
    window.statusBar()->showMessage("Ready");

    window.show();
    return app.exec();
}
