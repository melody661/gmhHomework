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
int edgeCount = 0;
Mat T1, T2, T3, mask1, mask2, mask3;
Mat sample1, sample2, sample3;
Mat T1p1, T2p2, T3p3;
int B = 0, G = 107, R = 0, Bmax = 255, Gmax = 255, Rmax = 255;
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
  cv::createTrackbar("H", "BGR change", &Bmax, 255, onHSVTrackbar);
  cv::createTrackbar("S", "BGR change", &Gmax, 255, onHSVTrackbar);
  cv::createTrackbar("V", "BGR change", &Rmax, 255, onHSVTrackbar);
}
int main() {
  T1 = imread("test1.png");
  T2 = imread("test2.png");
  T3 = imread("test3.png");

  // //T1的轮廓检测
      sample1 = imread("Mask1.png");
      cvtColor(sample1, sample1, COLOR_BGR2GRAY);
      vector<vector<Point>> contours1;
      findContours(sample1, contours1, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
      T1p1 = Mat::zeros(T1.size(), T1.type());
      for (const auto &contour : contours1) {
          if (contourArea(contour) < 1500) continue; // 忽略小轮廓
          vector<Point> poly;
          approxPolyDP(contour, poly, 0.02 * arcLength(contour, true), true);
          edgeCount = poly.size();
         // cout<<edgeCount<<endl;
          if(edgeCount ==4){
              drawContours(T1, vector<vector<Point>>{contour}, -1, Scalar(0,
              0, 255), 5); Mat mask = Mat::zeros(sample1.size(), CV_8UC1);
              drawContours(mask, vector<vector<Point>>{contour}, -1,
              Scalar(255), FILLED); T1.copyTo(T1p1, mask);
          }
      }

  // T2的轮廓检测
   sample2 = imread("Mask2.png");
   cvtColor(sample2, sample2, COLOR_BGR2GRAY);
   vector<vector<Point>> contours2;
   findContours(sample2, contours2, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
   T2p2 = Mat::zeros(T2.size(), T2.type());
   for (const auto &contour : contours2) {
       if (contourArea(contour) < 1500) continue; // 忽略小轮廓
       vector<Point> poly;
       approxPolyDP(contour, poly, 0.02 * arcLength(contour, true), true);
       edgeCount = poly.size();
       //cout<<edgeCount<<endl;
       if(edgeCount ==4){
           drawContours(T2, vector<vector<Point>>{contour}, -1, Scalar(0, 0,
           255), 5); Mat mask = Mat::zeros(sample2.size(), CV_8UC1);
           drawContours(mask, vector<vector<Point>>{contour}, -1,
           Scalar(255), FILLED); T2.copyTo(T2p2, mask);
       }
   }

  // T3的轮廓检测
  sample3 = imread("Mask3.png");
  cvtColor(sample3, sample3, COLOR_BGR2GRAY);
  vector<vector<Point>> contours3;
  findContours(sample3, contours3, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
  T3p3 = Mat::zeros(T3.size(), T3.type());
  for (const auto &contour : contours3) {
    if (contourArea(contour) < 1500)
      continue; // 忽略小轮廓
    vector<Point> poly;
    approxPolyDP(contour, poly, 0.02 * arcLength(contour, true), true);
    edgeCount = poly.size();
    // cout<<edgeCount<<endl;
    if (edgeCount == 4) {
      drawContours(T3, vector<vector<Point>>{contour}, -1, Scalar(0, 0, 255),
                   5);
      Mat mask = Mat::zeros(sample3.size(), CV_8UC1);
      drawContours(mask, vector<vector<Point>>{contour}, -1, Scalar(255),
                   FILLED);
      T3.copyTo(T3p3, mask);
    }
  }

  imshow("Contours on T1", T1);
  imshow("Masked T1", T1p1);
  imshow("Contours on T2", T2);
  imshow("Masked T2", T2p2);
  imshow("Contours on T3", T3);
  imshow("Masked T3", T3p3);
  waitKey(0);

  creathdt();
  while (1) {
    inRange(T3, Scalar(B, G, R), Scalar(Bmax, Gmax, Rmax), mask3);
    imshow("mask2", mask3);
    waitKey(1);
  }
}
// clang++ Task2.cpp -O2 -o Task2 `pkg-config --cflags --libs opencv4`