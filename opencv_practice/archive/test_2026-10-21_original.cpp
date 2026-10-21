#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <vector>

using namespace std;

int main(){

    cv :: Mat image = cv :: imread(
        "/home/yiixing/桌面/C_learning/opencv_practice/testp.jpeg"
    );

    if (image.empty())
    {
        std :: cerr << "图片读取失败，请检查路径\n";
        return 1;
    }

    std :: cout << "宽度" << image.cols
                << ",高度: "<< image.rows << '\n';

    cv::imshow("Original", image);

    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    cv::imshow("Gray", gray);

    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(5, 5), 0);
    cv::imshow("Blurred", blurred);

    cv::Mat edges;
    cv::Canny(blurred, edges, 50,200);
    cv::imshow("Edges", edges);

    std::vector<std::vector<cv::Point>> contours;

    cv::findContours(
        edges,
        contours,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    cv::Mat contour_view = image.clone();

    cv::drawContours(
        contour_view, contours, -1,
        cv::Scalar(255, 0, 255), 1
    );

    cv::imshow("Contours", contour_view);

    bool saved = cv::imwrite(
        "/home/yiixing/桌面/C_learning/opencv_practice/contours.png",
        contour_view
    );

    if (!saved)
    {
        std::cerr << "轮廓图保存失败\n";
        return 1;
    }

    std::cout << "外层轮廓数量：" << contours.size() << '\n';



    cv::waitKey(0);


}
