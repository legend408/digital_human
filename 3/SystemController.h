#pragma once
#include "ChatBot.h"
#include <string>

using namespace std;
class SystemController
{
	public:
		SystemController();
			string processinput(string userMsg);
			
	private:
		ChatBot bot;
};
