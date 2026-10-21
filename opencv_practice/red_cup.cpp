#include <iostream>
// 补充：提供 std::cout（标准输出）和 std::cerr（标准错误输出）。
#include <opencv2/core.hpp>//核库，可以用来导入图片
// 订正：core 是核心模块，提供 cv::Mat 等基础类型；读取图片的 imread 属于 imgcodecs。
#include <opencv2/imgcodecs.hpp>//和核库一起装的，大概是一些图片处理的工具包
// 订正：imgcodecs 负责图片文件的编码、解码和读写，例如 imread、imwrite。
#include <opencv2/imgproc.hpp>//好像是做Canny的时候装的，可能是和处理之后的判断有关的库
// 订正：imgproc 是图像处理模块，包含颜色转换、高斯模糊、Canny 和轮廓处理等功能。
// 补充：#include 包含头文件中的声明，不会安装库；头文件路径和链接依赖由 CMake 配置。
#include <opencv2/highgui.hpp>

#include <vector>

int main()
{
    // VS Code 已将运行目录设置为 opencv_practice。
    // 补充："testp.jpeg" 是相对路径，从程序的当前工作目录查找，不会自动搜索上级目录。
    // 可执行文件存放位置与当前工作目录是两回事，启动程序不会自动切换目录：
    // 在 opencv_practice 中执行 ./build/red_cup，仍从 opencv_practice 找图，可以成功。
    // 先 cd build 再执行 ./red_cup，则从 build 找图；图片在上一级时会失败。
    // ../testp.jpeg 明确表示当前工作目录的上一级中的文件；不是相对本源文件定位。
    // 在“运行 OpenCV 练习（CMake）”中，cwd 已固定为 opencv_practice。
    cv::Mat image = cv::imread("testp.jpeg");//定义并且导入图片，不过这里路径为什么这么简单？
    // 补充：声明 image 并用 imread 的返回值初始化；图片被解码为内存中的像素数据。
    // 对当前图片，imread 默认读取为 BGR 三通道；失败时通常返回空的 Mat。

    // empty() 检查图像是否为空；非空之后再继续处理。
    if (image.empty())
    {
        std::cerr << "图片读取失败，请检查运行目录下的 testp.jpeg" << '\n';
        // cerr 只输出错误；return 1 才结束 main，并向调用方报告失败。
        return 1;
    }

    cv::Mat hsv;//定义一个变量用来存储hsv处理之后的图片
    // 补充：这里先创建空的 Mat，下一行转换成功后才获得图像数据。
    cv::cvtColor(image, hsv, cv::COLOR_BGR2HSV);//把image处理成hsv格式，并且存到hsv变量里面
    // 订正：“HSV 格式”在这里指颜色空间，不是 JPEG、PNG 这样的图片文件格式。
    // image 是输入，hsv 是输出；原始 image 保留。
    // H 是色相，S 是饱和度，V 是明度；本例 8 位转换结果的范围为 H:0~179，S/V:0~255。

    // cols 是列数（宽），rows 是行数（高），单位都是像素。
    std::cout << "宽度：" << image.cols << "，高度：" << image.rows << '\n';
    std::cout << "HSV 转换完成，下一步练习颜色筛选。\n";
    // main 返回 0 表示正常结束；当前副本不创建图片窗口。
    // 版本订正：上一行记录副本初建时的状态；当前已在末尾显示红杯框选结果。

    cv :: Mat mask_low;

    cv::inRange(
        hsv,
        cv::Scalar(0, 100, 50),
        cv::Scalar(10, 255, 255),
        mask_low
    );

    cv::Mat mask_high;
    cv::inRange(
        hsv,
        cv::Scalar(170, 100, 50),
        cv::Scalar(179, 255, 255),
        mask_high
    );

    cv::Mat mask;
    cv::bitwise_or(mask_low, mask_high, mask);

    cv::Mat kernel = cv::getStructuringElement(
        cv::MORPH_RECT,
        cv::Size(3, 3)
    );

    cv::Mat closed;
    cv::morphologyEx(mask, closed, cv::MORPH_CLOSE, kernel);

    std::vector<std::vector<cv::Point>> contours;

    cv::findContours(
        closed,
        contours,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    if (contours.empty())
    {
        std::cerr << "没有找到红色区域\n";
        return 1;
    }

    // 当前示例只提取到一条外轮廓；这里取第一条，不是对任意图片都有效的目标选择算法。
    cv::Rect box = cv::boundingRect(contours[0]);

    cv::Mat result = image.clone();
    cv::rectangle(result, box, cv::Scalar(0, 0, 255), 2);

    bool saved = cv::imwrite("red_cup_result.png", result);

    if (!saved)
    {
        std::cerr << "框选图保存失败\n";
        return 1;
    }

    std::cout << "已保存 red_cup_result.png\n";

    std::cout << "红色区域的外层轮廓数量："
            << contours.size() << '\n';


    cv :: imshow("Red cup", result);
    cv::waitKey(0);

    return 0;

}
