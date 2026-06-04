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
    else if(input.find("笑话") != string::npos)
	    return"娱乐命令" ; 
	else if(input.find("学习") != string::npos) 
	    return"学习建议命令";
	else if(input.find("闹钟") != string::npos)
	    return"闹钟命令" ;
	else if(input.find("日历") != string::npos) 
	    return"日历命令" ;
	else if(input.find("备忘录") != string::npos) 
	    return"备忘录命令";
	else if(input.find("翻译") != string::npos)
	    return"文本翻译命令"; 
	else if(input.find("查看记录") != string::npos) 
	    return"查看记录命令"; 
	else if(input.find("清空记录") != string::npos)
	    return"清空记录命令";
	else if(input.find("退出") != string::npos) 
	    return"退出命令";
	else if(input.find("帮助") != string::npos) 
	    return"帮助命令"; 
	else if(input.find("设置") != string::npos)
	    return"系统设置命令"; 
    else
        return "普通聊天";
}

