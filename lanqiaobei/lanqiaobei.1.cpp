/*
 * lanqiaobei.1.cpp
 *
 *  Created on: 2025年4月25日
 *      Author: Lenovo
 */
#include <iostream>
#include <ctime>
#include <unordered_map>

// 定义汉字笔画数映射表
std::unordered_map<char, int> strokeCount = {
    {'0', 13}, {'1', 1}, {'2', 2}, {'3', 3}, {'4', 5},
    {'5', 4}, {'6', 4}, {'7', 2}, {'8', 2}, {'9', 2}
};

// 计算日期对应汉字的笔画总数
int calculateStrokeCount(int year, int month, int day) {
    int sum = 0;
    // 处理年份
    while (year > 0) {
        sum += strokeCount[year % 10 + '0'];
        year /= 10;
    }
    // 处理月份
    sum += strokeCount[month / 10 + '0'];
    sum += strokeCount[month % 10 + '0'];
    // 处理日期
    sum += strokeCount[day / 10 + '0'];
    sum += strokeCount[day % 10 + '0'];
    return sum;
}

// 判断是否为闰年
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// 获取每个月的天数
int getDaysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

int main() {
    int basketballDays = 0;
    // 从 2000 年 1 月 1 日开始
    for (int year = 2000; year <= 2024; ++year) {
        int startMonth = (year == 2000) ? 1 : 1;
        int endMonth = (year == 2024) ? 4 : 12;
        for (int month = startMonth; month <= endMonth; ++month) {
            int startDay = (year == 2000 && month == 1) ? 1 : 1;
            int endDay = (year == 2024 && month == 4) ? 13 : getDaysInMonth(year, month);
            for (int day = startDay; day <= endDay; ++day) {
                int strokeSum = calculateStrokeCount(year, month, day);
                if (strokeSum > 50) {
                    ++basketballDays;
                }
            }
        }
    }
    std::cout << basketballDays << std::endl;
    return 0;
}


