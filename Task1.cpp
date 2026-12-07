#include <bits/stdc++.h>
#include <cstdio>
#include <opencv2/core.hpp>
#include <opencv2/core/hal/interface.h>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <opencv4/opencv2/highgui.hpp>
#include <opencv4/opencv2/opencv.hpp>
#include <vector>     
using namespace cv;
using namespace std;

int B = 0, G = 107, R = 0, H = 0, S = 0, V = 26;
static void onHSVTrackbar(int, void *) {
  char title[160];
  snprintf(title, sizeof(title), "BGR change:  B:%d  G:%d  R:%d", B, G, R);
  setWindowTitle("BGR change", title);
}

void creathdt() {
  namedWindow("BGR change", WINDOW_NORMAL);
  resizeWindow("BGR change", 420, 260);
  cv::createTrackbar("B", "BGR change", &B, 255, onHSVTrackbar);
  cv::createTrackbar("G", "BGR change", &G, 255, onHSVTrackbar);
  cv::createTrackbar("R", "BGR change", &R, 255, onHSVTrackbar);
  cv::createTrackbar("H", "BGR change", &H, 180, onHSVTrackbar);
  cv::createTrackbar("S", "BGR change", &S, 255, onHSVTrackbar);
  cv::createTrackbar("V", "BGR change", &V, 255, onHSVTrackbar);
}

int main() {
  Mat Task1 = imread("coins.png");
  Mat task2 = imread("shapes.png");
  if (Task1.empty() || task2.empty()) {
    cerr << "图片读取失败: " << endl;
    return -1;
  }




  //第一题：霍夫圆检测加上高斯模糊即可解决
  Mat GrayTask1;
  cvtColor(Task1, GrayTask1, COLOR_BGR2GRAY);
  GaussianBlur(GrayTask1, GrayTask1, Size(9, 9), 0, 0);
  vector<Vec3f> circles;
  HoughCircles(GrayTask1, circles, HOUGH_GRADIENT, 1.2, 45, 100, 30, 20, 60);
  for (const Vec3f &c : circles) {
    Point center(cvRound(c[0]), cvRound(c[1]));
    int r = cvRound(c[2]);
    circle(Task1, center, r, Scalar(255, 0, 255), 2); // 外轮廓
    circle(Task1, center, 3, Scalar(0, 255, 0), -1);  // 圆心
  }





  //第二题：霍夫直线检测加上高斯模糊即可解决
  Mat GrayTask2;
  cvtColor(task2, GrayTask2, COLOR_BGR2GRAY);
  threshold(GrayTask2, GrayTask2, 250, 255, THRESH_BINARY_INV);
 // GaussianBlur(GrayTask2, GrayTask2, Size(9, 9), 0, 0);

  //erode(GrayTask2, GrayTask2, getStructuringElement(MORPH_RECT, Size(5, 5)));

  vector<vector<Point>> contours;

  findContours(GrayTask2, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
  for (const auto &contour : contours) {
    Rect boundingBox = boundingRect(contour);
    drawContours(task2, vector<vector<Point>>{contour}, -1, Scalar(0, 255, 0), 2);
    vector<Point> poly;
    approxPolyDP(contour, poly, 0.02 * arcLength(contour, true), true);
    int edgeCount = poly.size();
    string shapeName;
    if (edgeCount == 3) {
      shapeName = "Triangle";
    } else if (edgeCount == 4) {
      double aspectRatio = (double)boundingBox.width / boundingBox.height;
      if (aspectRatio >= 0.95 && aspectRatio <= 1.05) {
        shapeName = "Square";
      } else {
        shapeName = "Rectangle";
      }
    } else if (edgeCount == 5) {
      shapeName = "Pentagon";
    } else if (edgeCount == 6) {
      shapeName = "Hexagon";
    } else {
      shapeName = "Circle";
    }
    putText(task2, shapeName, Point(boundingBox.x, boundingBox.y - 10), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 2);
  }




  imshow("GTask2", GrayTask2);
  imshow("End2", task2);    
  imshow("GTask1", GrayTask1);
  imshow("End", Task1);
  waitKey(0);
}
// clang++ Task1.cpp -O2 -o Task1 `pkg-config --cflags --libs opencv4`