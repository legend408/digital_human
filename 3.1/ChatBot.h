#pragma once
#include <string>
#include <map>
#include <deque>
#include <utility>
#include <cstdio>
#include <functional>
using namespace std;

// 工具回调：SystemController 注册自己的服务逻辑
// 参数: toolName, argsJSON  →  返回: 工具执行结果字符串
using ToolCallback = function<string(string, string)>;

struct ToolCall {
	string name;      // 工具名: weather / music / calculator
	string args;      // 参数 JSON: {"city":"北京"} / {"song":"晴天"} / {"expr":"5+3"}
};

class ChatBot
{
	public:
		ChatBot();
		string getReply(string question);
		void addKnowledge(string keyword,string answer);
		void clearHistory();
		void setToolCallback(ToolCallback cb);
	private:
		map<string,string> knowledgeBase;
		deque<pair<string, string> >chatHistory;
	    static const int MAX_HISTORY;
	    string matchKeyword(string question);
	    void saveToHistory(string q,string a);

		// === DeepSeek API 相关 ===
		string apiKey;
		bool apiEnabled;
		ToolCallback onToolCall;
		string callDeepSeekAPI(string question);
		string parseAPIResponse(string json);
		static string escapeJson(string s);
		string execCurl(string cmd);

		// === Agent 工具调用 ===
		string buildToolsJSON();
		vector<ToolCall> parseToolCalls(string json);
		string executeAgentLoop(string question);
};
	
    
