#pragma once
#include <string>
#include <map>
#include <deque>
#include <utility>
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
};
	
    
