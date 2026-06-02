#include "SystemController.h"

SystemController::SystemController()
{
	bot.addKnowledge("吃饭","按时吃饭，身体健康！");
	bot.addKnowledge("睡觉","早点休息，不要熬夜~");
	 
}
string SystemController::processinput(string userMsg)
{
	return bot.getReply(userMsg);
}
