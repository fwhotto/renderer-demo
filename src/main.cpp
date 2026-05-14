#include <QApplication>
#include <QMainWindow>
#include <QMenuBar>
#include <QFileDialog>
#include <QStatusBar>
#include <QLabel>

#include <itkImageFileReader.h>
#include <itkImage.h>
#include <itkNrrdImageIOFactory.h>

#include <sstream>

static QString loadImageInfo(const QString &path)
{
    itk::NrrdImageIOFactory::RegisterOneFactory();
    using PixelType = float;
    constexpr unsigned int Dim = 3;
    using ImageType = itk::Image<PixelType, Dim>;
    using ReaderType = itk::ImageFileReader<ImageType>;

    auto reader = ReaderType::New();
    reader->SetFileName(path.toStdString());

    try {
        reader->Update();
    } catch (const itk::ExceptionObject &e) {
        return QString("ITK error: %1").arg(e.GetDescription());
    }

    auto *img = reader->GetOutput();
    auto size    = img->GetLargestPossibleRegion().GetSize();
    auto spacing = img->GetSpacing();
    auto origin  = img->GetOrigin();

    std::ostringstream oss;
    oss << "File:    " << path.toStdString() << "\n\n"
        << "Size:    " << size[0] << " x " << size[1] << " x " << size[2] << " voxels\n"
        << "Spacing: " << spacing[0] << " x " << spacing[1] << " x " << spacing[2] << " mm\n"
        << "Origin:  " << origin[0]  << ", " << origin[1]  << ", " << origin[2];

    return QString::fromStdString(oss.str());
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Medical Image Renderer");
    window.resize(1280, 720);

    auto *central = new QLabel("Open a medical image via File > Open Image...", &window);
    central->setAlignment(Qt::AlignCenter);
    central->setFont(QFont("Menlo", 13));
    window.setCentralWidget(central);

    auto *fileMenu  = window.menuBar()->addMenu("File");
    auto *openAction = fileMenu->addAction("Open Image...");

    QObject::connect(openAction, &QAction::triggered, [&window, central]() {
        QString path = QFileDialog::getOpenFileName(
            &window,
            "Open Medical Image",
            {},
            "Medical Images (*.nrrd *.nii *.nii.gz *.dcm *.mhd *.mha);;All Files (*)"
        );
        if (path.isEmpty())
            return;

        window.statusBar()->showMessage("Loading " + path + " …");
        QApplication::processEvents();

        QString info = loadImageInfo(path);
        central->setText(info);
        window.statusBar()->showMessage("Loaded: " + path);
    });

    window.statusBar()->showMessage("Ready");
    window.show();
    return app.exec();
}
