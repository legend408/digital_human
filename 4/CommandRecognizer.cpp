#include "CommandRecognizer.h"
#include <iostream>
using namespace std;

string CommandRecognizer::listen()
{
    cout << "请输入语音命令(模拟): ";
    string cmd;
    getline(cin, cmd);
    return cmd;
}

string CommandRecognizer::recognize(string input)
{
    // 包含关键词就匹配对应指令类型
    if(input.find("音乐") != string::npos)
        return "音乐命令";
    else if(input.find("天气") != string::npos)
        return "天气命令";
    else if(input.find("计算") != string::npos)
        return "计算命令";
    else
        return "普通聊天";
}

