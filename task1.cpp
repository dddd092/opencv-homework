#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {

    Mat img = imread("1.jpg"); 
    if (img.empty()) {
        cout << "无法读取图片 2.png，请确保图片和源码在同一个文件夹下！" << endl;
        return -1;
    }

    Mat hsv, mask_blue, mask_red, mask_red1, mask_red2;
    cvtColor(img, hsv, COLOR_BGR2HSV);

    
    inRange(hsv, Scalar(100, 100, 100), Scalar(130, 255, 255), mask_blue);
    inRange(hsv, Scalar(0, 100, 100), Scalar(10, 255, 255), mask_red1);
    inRange(hsv, Scalar(160, 100, 100), Scalar(180, 255, 255), mask_red2);
    bitwise_or(mask_red1, mask_red2, mask_red);

    
    vector<vector<Point>> contours_blue;
    findContours(mask_blue, contours_blue, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    for (size_t i = 0; i < contours_blue.size(); i++) {
        if (contourArea(contours_blue[i]) > 100) {
            RotatedRect rect = minAreaRect(contours_blue[i]);
            Point2f vertices[4];
            rect.points(vertices);
            for (int j = 0; j < 4; j++) {
                line(img, vertices[j], vertices[(j + 1) % 4], Scalar(0, 255, 255), 2);
            }
        }
    }

    
    vector<vector<Point>> contours_red;
    findContours(mask_red, contours_red, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    for (size_t i = 0; i < contours_red.size(); i++) {
        if (contourArea(contours_red[i]) > 100) {
            RotatedRect rect = minAreaRect(contours_red[i]);
            Point2f vertices[4];
            rect.points(vertices);
            for (int j = 0; j < 4; j++) {
                line(img, vertices[j], vertices[(j + 1) % 4], Scalar(0, 255, 0), 2);
            }
        }
    }

    //imshow("Task 1 Result", img);
    
    imwrite("result_task1.png", img); 
    cout << "任务一完成，结果图已保存为 result_task1.png" << endl;

   // waitKey(0);
    return 0;
}