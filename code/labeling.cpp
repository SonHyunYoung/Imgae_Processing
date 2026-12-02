#include "opencv2/opencv.hpp"
#include <iostream>

using namespace cv;
using namespace std;

// 레이블 영상을 색칠해서 반환
Mat colorize(const Mat& labels, int n) {
	vector<Vec3b> colors(n);
	colors[0] = Vec3b(0, 0, 0);                       // 배경은 검정
	for (int i = 1; i < n; i++)
		colors[i] = Vec3b(rand() % 256, rand() % 256, rand() % 256);

	Mat color = Mat::zeros(labels.size(), CV_8UC3);
	for (int y = 0; y < labels.rows; y++)
		for (int x = 0; x < labels.cols; x++)
			color.at<Vec3b>(y, x) = colors[labels.at<int>(y, x)];
	return color;
}

int main() {
	uchar data[100] = {
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 255, 0, 0, 0, 0, 255, 0, 0,
		0, 0, 255, 0, 255, 255, 255, 255, 0, 0,
		0, 0, 255, 255, 0, 0, 0, 255, 255, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 255, 0, 0, 0, 255, 0, 255,
		0, 0, 0, 255, 255, 255, 0, 0, 255, 255,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 255,
		0, 255, 255, 255, 255, 255, 255, 255, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 255, 0, 0 };

	Mat input_img(10, 10, CV_8U, data);

	Mat labels4, stats4, cent4;
	Mat labels8, stats8, cent8;
	int n4 = connectedComponentsWithStats(input_img, labels4, stats4, cent4, 4);
	int n8 = connectedComponentsWithStats(input_img, labels8, stats8, cent8, 8);

	cout << "4-이웃: 객체 " << n4 - 1 << "개" << endl;
	cout << "8-이웃: 객체 " << n8 - 1 << "개" << endl;

	srand(1);                                   // 실행할 때마다 같은 색
	Mat color4 = colorize(labels4, n4);
	srand(1);
	Mat color8 = colorize(labels8, n8);

	// 작은 영상이라 확대해서 표시 (색칠한 뒤에 확대해야 색이 안 섞임)
	Mat big_in, big4, big8;
	resize(input_img, big_in, Size(), 50, 50, INTER_NEAREST);
	resize(color4, big4, Size(), 50, 50, INTER_NEAREST);
	resize(color8, big8, Size(), 50, 50, INTER_NEAREST);

	imshow("input", big_in);
	imshow("4-neighbor", big4);
	imshow("8-neighbor", big8);

	waitKey(0);
	return 0;
}
