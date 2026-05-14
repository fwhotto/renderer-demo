from conan import ConanFile
from conan.tools.cmake import cmake_layout


class RendererDemo(ConanFile):
    name = "renderer-demo"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"

    def requirements(self):
        self.requires("vulkan-headers/1.3.268.0")
        self.requires("vulkan-loader/1.3.268.0")
        self.requires("qt/6.7.1")
        self.requires("itk/5.3.0")

    def layout(self):
        cmake_layout(self)
