#pragma once
#include "DigitalHuman.h"
#include "ChatBot.h"
#include "CommandRecognizer.h"
#include "WeatherService.h"
#include "MusicPlayer.h"
#include "Calculator.h"
#include "FileManager.h"
#include <string>
#include <sstream>
using namespace std;

// 前向声明全局回调（定义在 SystemController.cpp 中）
string toolDispatch(void*, string, string);

class SystemController {
	friend string toolDispatch(void*, string, string);
private:
	DigitalHuman human;
	ChatBot chatBot;
	CommandRecognizer recognizer;
	WeatherService weather;
	MusicPlayer music;
	Calculator calculator;
	FileManager fileManager;

	void registerTools();
	void showBanner();
public:
	void run();
};
