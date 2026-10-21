#include<stdio.h>
#include<iostream>
#include "math_utils.h"//测试文本，用来查看修改main文件注释会不会改变静态库的连接

using namespace std ;

int main(void){

    int a , b;

    std :: cout << "请输入两个整数"<<"\n";

    std :: cin >> a >> b;

    std :: cout << "最大的数字是：" << max_value(a,b) << '\n';

}
