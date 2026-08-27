#include<windows.h>
#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;

void clickVirtualMouse(){
    INPUT input = {0};

    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    SendInput(1, &input, sizeof(INPUT));

    ZeroMemory(&input,sizeof(INPUT));
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
    SendInput(1, &input , sizeof(INPUT));

    cout<<"CLICK!"<<endl;
}

int main() {
    // 0 refers to the default webcam. If you have multiple, try 1 or 2.
    cv::VideoCapture cap(0);

    // Check if the camera opened successfully
    if (!cap.isOpened()) {
        cerr << "Error: Could not open the webcam." << endl;
        return -1;
    }

    cout << "Webcam successfully opened!" << endl;
    cout<<"Press 'm' to teleport the mouse."<<endl;
    cout<<"Press 'c' to trigger a left-click."<<endl;
    cout<<"Press 'q' to quit."<<endl; 

    cv::Mat frame;

    // Infinite loop to capture frames continuously
    while (true) {
        // Read a new frame from the camera
        cap.read(frame);

        // If the frame is empty, something went wrong
        if (frame.empty()) {
            cerr << "Error: Captured an empty frame." << endl;
            break;
        }

        // Display the frame in a window named "OpenCV Test"
        cv::imshow("Virtual Mouse - Win32 Test", frame);

        cv::waitKey(1);

        if (GetAsyncKeyState('Q') & 0x8000) {
            std::cout << "Quitting..." << std::endl;
            break; 
        } 
        
        if (GetAsyncKeyState('M') & 0x8000) {
            SetCursorPos(500, 500);
            std::cout << "Mouse teleported!" << std::endl;
            Sleep(200); // Pause for 200ms so it doesn't spam the terminal 100 times a second
        }
        
        if (GetAsyncKeyState('C') & 0x8000) {
            clickVirtualMouse();
            Sleep(200); // Pause to prevent accidental double/triple clicking
        }
    }

    // Clean up: release the camera and close the window
    cap.release();
    cv::destroyAllWindows();

    return 0;
}