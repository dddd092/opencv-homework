#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    
    Mat img = imread("2.jpg"); 
    if (img.empty()) {
        cout << "无法读取图片 2.jpg，请确保图片和源码在同一个文件夹下！" << endl;
        return -1;
    }

    Mat gray, binary;
    cvtColor(img, gray, COLOR_BGR2GRAY);

    
    threshold(gray, binary, 160, 255, THRESH_BINARY); 

    
    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    dilate(binary, binary, kernel); 
    vector<vector<Point>> contours;
    findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);
        Rect rect = boundingRect(contours[i]);
        double aspect_ratio = 0;
        if (rect.width > 0) {
            aspect_ratio = (double)rect.height / rect.width;
        }

        
        if (area > 50 && (aspect_ratio > 2.0 || aspect_ratio < 0.5)) {
            rectangle(img, rect, Scalar(0, 255, 0), 2);
        }
    }

   // imshow("Task 2 Result", img);
    imwrite("result_task2.png", img); 
    cout << "任务二完成，结果图已保存为 result_task2.png" << endl;

    //waitKey(0);
    return 0;
}