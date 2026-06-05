#include "WeatherService.h"
#include <iostream>
using namespace std;
    void WeatherService::showSupportCity()
{
    cout << "\n【支持查询的城市】：北京、上海、广州、深圳、成都、杭州\n" << endl;
}
    void WeatherService::queryWeather(string city)
{
    cout << "================天气查询=================" << endl;
    if (city == "北京")
{
    cout << "城市:北京 | 天气:晴 | 温度:25℃ | 风向:微风 | 空气质量:优 | 出行建议:适合外出 | 穿衣建议:建议穿薄外套" << endl;
}
    else if (city == "上海")
{
	cout << "城市:上海 | 天气:多云 | 温度:27℃ | 风向:东南风 | 空气质量:良 | 出行建议:适宜逛街 | 穿衣建议:短袖+薄防晒衫" << endl;
}
    else if (city == "广州")
{
    cout << "城市:广州 | 天气:小雨 | 温度:28℃ | 风向:南风 | 空气质量:轻度污染 | 出行建议:尽量减少户外出行 | 穿衣建议:短袖夏装" << endl;
}
    else if (city == "深圳")
{
    cout << "城市:深圳 | 天气:阴天 | 温度:26℃ | 风向:无持续风向 | 空气质量:良 | 出行建议:正常出行 | 穿衣建议:短袖" << endl;
}
	else if (city == "成都")
{
	cout << "城市:成都 | 天气:阴转多云 | 温度:23℃ | 风向:北风 | 空气质量:良 | 出行建议:正常通勤 | 穿衣建议:薄长袖" << endl;
}
    else if (city == "杭州")
{
    cout << "城市:杭州 | 天气:雷阵雨 | 温度:24℃ | 风向:东风 | 空气质量:优 | 出行建议:备好雨具出行 | 穿衣建议:薄外套" << endl;
}
    else
{
	cout << "抱歉，暂未收录【" << city << "】的天气数据！" << endl;
}
    cout << "==========================================" << endl;
}
