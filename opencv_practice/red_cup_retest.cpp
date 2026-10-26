#include "iostream"
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <vector>

int main()
{
    cv :: Mat image = cv :: imread("reds.png");

    cv::Mat result = image.clone();

    cv :: Mat hsv;

    cv :: cvtColor(image,hsv,cv::COLOR_BGR2HSV);

    cv :: Mat low_mask;

    cv :: inRange(
        hsv,
        cv :: Scalar(0,100,100),
        cv :: Scalar(10,255,255),
        low_mask
    );

    cv :: Mat high_mask;

    cv :: inRange(
        hsv,
        cv :: Scalar(170,100,100),
        cv :: Scalar(179,255,255),
        high_mask
    );

    cv :: Mat mask;

    cv :: bitwise_or(low_mask,high_mask,mask);

    cv :: imshow("all",mask);

    cv::Mat kernel = cv::getStructuringElement(
        cv::MORPH_RECT,
        cv::Size(9, 9)
    );

    cv :: Mat closed;
    cv::morphologyEx(mask, closed, cv::MORPH_CLOSE, kernel);

    std::vector<std::vector<cv::Point>> contours;

    cv::findContours(
        closed,
        contours,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    cv :: imshow("closed" , closed );

    std :: cout << contours.size() << "\n";

    if (contours.empty())
    {
        std::cout << "没有检测到红色轮廓\n";
        return 0;
    }

    double max_area = cv :: contourArea(contours[0]);

    int max_index = 0;

    if(contours.size() == 1)
    {
        std :: cout << max_area << '\n';
    }else
    {
        cv::Rect box = cv::boundingRect(contours[0]);

        cv::rectangle(result, box, cv::Scalar(0, 0, 255), 2);

        for(int i = 1;i < contours.size();i++)
        {
            if(contourArea(contours[i]) > max_area)
            {
                max_area = contourArea(contours[i]);

                max_index = i ;

            }

            if(contourArea(contours[i]) > 100)
            {
                cv::Rect box = cv::boundingRect(contours[i]);

                cv::rectangle(result, box, cv::Scalar(0, 75*i, 255), 2);
            }
        }
    }

    cv::Rect box = cv::boundingRect(contours[max_index]);

    cv::rectangle(result, box, cv::Scalar(255, 0, 0), 2);

    cv::imshow("result",result);

    bool saved = cv::imwrite("red_cup_result.png", result);

    cv :: waitKey(0);
}
