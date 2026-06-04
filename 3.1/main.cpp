#include <iostream>
#include <string>
#include "SystemController.h"
using namespace std;
int main()
{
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
