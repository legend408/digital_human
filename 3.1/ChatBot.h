#pragma once
#include <string>
#include <map>
#include <deque>
#include <utility>
#include <cstdio>
using namespace std;
class ChatBot
{
	public:
		ChatBot();
		string getReply(string question);
		void addKnowledge(string keyword,string answer);
		void clearHistory();
	private:
		map<string,string> knowledgeBase;
		deque<pair<string, string> >chatHistory;
	    static const int MAX_HISTORY;
	    string matchKeyword(string question);
	    void saveToHistory(string q,string a);

		// === DeepSeek API 相关 ===
		string apiKey;
		bool apiEnabled;
		string callDeepSeekAPI(string question);
		string callDeepSeekAPIStreaming(string question);
		string parseAPIResponse(string json);
		string parseStreamChunk(string json);
		static string escapeJson(string s);
		string execCurl(string cmd);
		string execCurlStreaming(string cmd);
};
	
    
