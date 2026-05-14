# 3D renderer for medical images and related data

## Tech stack

For this project we will use C++ and the Vulkan graphics API, since we are on macOS for this machine we should setup moltenVK for this. For the build system we will use Cmake. The package manager will be conan. For the UI we will us Qt. For image IO we can use ITK. 

## MVP

The first thing we should work towards is a volumetric render of a CT image. So probably the following steps.
1. Setup a basic gui for loading an image 
2. Read an image using itk
3. Use vulkan to do a volumetric rendering