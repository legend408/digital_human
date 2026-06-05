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
class SystemController {
private:
	DigitalHuman human;
    ChatBot chatBot;
    CommandRecognizer recognizer;
    WeatherService weather;
    MusicPlayer music;
    Calculator calculator;
    FileManager fileManager;
public:
    void run();
    void showMenu();
    void handleChoice(int choice);
    void registerTools();
};

