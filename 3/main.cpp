#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "SystemController.h"
using namespace std;
int main()
{
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif
	SystemController sysCtrl;
	string input;
	cout <<"======简易聊天机器人======"<<endl;
	cout <<"请输入聊天内容， 输入 退出 结束程序"<<endl;
	while (true)
	{
		cout <<"\n你:";
		getline(cin,input);
		if(input == "退出")
		{
			cout<<"机器人：再见！"<<endl;
			break;
		}
		string res =
	sysCtrl.processinput(input);
	cout <<"机器人："<< res <<endl; 
	 } 
	 return 0;
}
