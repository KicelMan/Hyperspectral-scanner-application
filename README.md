# Hyperspectral Imaging System

This is a software for hyperspectral imaging system. The system is designed to capture images with a camera and a LED controller. The software provides a user interface to configure the camera and LED controller, capture images, and save the results.

## Features

* Capture images with a camera and a LED controller
* Configure the camera and LED controller
* Save the results as a RAW file
* Save the results as a .hdr file
* Display the captured images and their histograms
* Support for multiple channels

## Requirements

* Camera with Pylon API support
* LED controller with serial port support
* Qt 6.2 or higher
* OpenCV 4.5 or higher
* spdlog 1.9 or higher
* nlohmann/json 3.11.3 or higher

## Build and Installation

1. Clone the repository
2. Create a build directory and navigate to it
3. Run `cmake ..` to generate the build files
4. Run `cmake --build .` to build the project
5. Run `make install` to install the project

## Usage

1. Run the application
2. Configure the camera and LED controller
3. Capture images
4. Save the results as a RAW file

## Limitations

* The software is designed for use with a specific camera and LED controller
* The software does not support all the features of the camera and LED controller
* The software is not optimized for performance
* The software is not tested on all the platforms

## Contributing

Contributions are welcome. Please open an issue or a pull request if you would like to contribute.

## License

The software is licensed under the ETU Hyper Lab license. See the LICENSE file for more information.
