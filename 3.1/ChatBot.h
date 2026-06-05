#pragma once
#include <string>
#include <map>
#include <deque>
#include <utility>
#include <cstdio>
#include <vector>
using namespace std;

struct ToolCall {
	string name;      // 工具名
	string args;      // 参数 JSON
};

// 工具回调: (toolName, argsJSON) → 执行结果
typedef string (*ToolCallback)(string, string);
// 用户数据指针, 绕过 std::function 与 windows.h 的冲突
typedef string (*ToolCallbackUser)(void*, string, string);

class ChatBot
{
	public:
		ChatBot();
		string getReply(string question);
		void addKnowledge(string keyword,string answer);
		void clearHistory();
		void setToolCallback(void* userData, ToolCallbackUser cb);
	private:
		map<string,string> knowledgeBase;
		deque<pair<string, string> >chatHistory;
	    static const int MAX_HISTORY;
	    string matchKeyword(string question);
	    void saveToHistory(string q,string a);

		// === DeepSeek API 相关 ===
		string apiKey;
		bool apiEnabled;
		void* toolUserData;
		ToolCallbackUser onToolCall;
		string callDeepSeekAPI(string question);
		string parseAPIResponse(string json);
		static string escapeJson(string s);
		string execCurl(string cmd);

		// === Agent 工具调用 ===
		string buildToolsJSON();
		vector<ToolCall> parseToolCalls(string json);
		string executeAgentLoop(string question);
};
