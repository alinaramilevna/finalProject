//
//  main.cpp
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#include "Camera.h"
#include <opencv2/highgui.hpp>
#include <iostream>

int main() {
    try {
        Camera cam;
        cam.open(0);

        cv::Mat frame;

        while (true) {
            frame = cam.read();

            if (frame.empty()) {
                std::cerr << "Failed to read frame\n";
                break;
            }

            cv::imshow("AirCanvas - Camera", frame);

            // esc для выхода
            if (cv::waitKey(1) == 27) {
                break;
            }
        }

        cam.close();
        cv::destroyAllWindows();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
