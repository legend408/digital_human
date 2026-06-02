#include <iostream>
#include <string>
#include "WeatherService.h"
#include "MusicPlayer.h"
#include "Calculator.h"
using namespace std;
int main()
{
	    WeatherService weather;
		    MusicPlayer music;
			    Calculator calc;
				    int choice;
					    while (true)
						    {
							        // 主菜单
								cout << "\n===== 多功能助手 =====" << endl;
								cout << "1. 天气查询" << endl;
								cout << "2. 音乐播放" << endl;
								cout << "3. 计算器" << endl;
								cout << "0. 退出程序" << endl;
								cout << "请输入你的选择：";
								cin >> choice;
								if (choice == 0)
							{
								cout << "程序退出，再见~" << endl;
								break;
							}
								switch (choice)
							{
								case 1:
							{
								string city;
								weather.showSupportCity();
								cout << "请输入要查询的城市：";
								cin >> city;
								weather.queryWeather(city);
								break;
					        }
								case 2:
							{
							    string song;
								music.showSongList();
								cout << "请输入要播放的歌曲：";
								cin >> song;
								music.playMusic(song);
								break;
							}
								case 3:
							{
							    double a, b;
								char op;
								calc.showOperator();
								cout << "请输入运算（格式：a 运算符 b，如 10 + 5）：";
								cin >> a >> op >> b;
								calc.calculate(a, b, op);
								break;
							}
								default:
								cout << "无效选项，请重新输入！" << endl;
								break;
							}
							 }
return 0;
}

