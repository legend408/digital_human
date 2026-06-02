#pragma once
#include <string>
using namespace std;
class WeatherService
{
public:
   // 显示支持查询的城市列表
    void showSupportCity();
	    // 查询指定城市天气
        void queryWeather(string city);
		};
