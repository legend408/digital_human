#include "ChatBot.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
using namespace std;

const int ChatBot::MAX_HISTORY = 5;

ChatBot::ChatBot() {
	knowledgeBase["你好"] = "你好，我是数字人助手！";
	knowledgeBase["学习"] = "学习要每天坚持哦~";
	knowledgeBase["天气"] = "请使用天气查询功能获取天气。";
	knowledgeBase["你是谁"]="我是基于C++设计的智能数字人助手";
	knowledgeBase["自我介绍一下"]="你好，我是数字人助手！";
	knowledgeBase["你能做什么"]="我可以聊天，识别命令，查询天气，播放音乐，计算和保存记录";
	knowledgeBase["笑话"]="程序员最疑惑的两件事：这段代码为什么跑不了？？？这段代码为什么能跑？？？";
	knowledgeBase["来点笑话"]="程序员最疑惑的两件事：这段代码为什么跑不了？？？这段代码为什么能跑？？？";
	knowledgeBase["讲个笑话"]="程序员最疑惑的两件事：这段代码为什么跑不了？？？这段代码为什么能跑？？？";
	knowledgeBase["C++"]="C++是一种支持面向对象编程的高级语言";
	knowledgeBase["学习建议"]="建议你每天制订小目标，先完成基础任务，再逐步提升";
	knowledgeBase["抱抱"]="抱抱~";
	knowledgeBase["今晚吃什么"]="是啊，吃什么？";
	knowledgeBase["中午吃什么"]="是啊，吃什么？";
	knowledgeBase["早上吃什么"]="是啊，吃什么？";
	knowledgeBase["吃什么"]="是啊，吃什么？";
	knowledgeBase["你是人类吗"]="我是数字人助手";
	knowledgeBase["游戏"]="要少打游戏哦~";
	knowledgeBase["拜拜"]="拜拜，期待下次聊天！";
	knowledgeBase["再见"] = "拜拜，期待下次聊天！";

	// 读取 API Key
	apiEnabled = false;
	ifstream fin("api_key.txt");
	if (fin.is_open()) {
		string line;
		while (getline(fin, line)) {
			size_t start = line.find_first_not_of(" \t\r\n");
			size_t end = line.find_last_not_of(" \t\r\n");
			if (start == string::npos) continue;
			string trimmed = line.substr(start, end - start + 1);
			if (!trimmed.empty() && trimmed[0] != '#' && trimmed.find("sk-") == 0) {
				apiKey = trimmed; apiEnabled = true; break;
			}
		}
		fin.close();
	}
}

string ChatBot::getReply(string question) {
	string ans;
	if (apiEnabled) ans = callDeepSeekAPI(question);
	else ans = matchKeyword(question);
	saveToHistory(question, ans);
	return ans;
}

void ChatBot::addKnowledge(string keyword, string answer) { knowledgeBase[keyword] = answer; }
void ChatBot::clearHistory() { chatHistory.clear(); }
void ChatBot::setToolCallback(void* userData, ToolCallbackUser cb) {
	toolUserData = userData;
	onToolCall = cb;
}

string ChatBot::matchKeyword(string question) {
	for (auto& item : knowledgeBase)
		if (question.find(item.first) != string::npos) return item.second;
	return "你说的是什么呀？我暂时还不明白这些QAQ。";
}

void ChatBot::saveToHistory(string q, string a) {
	chatHistory.push_back(make_pair(q, a));
	if (chatHistory.size() > MAX_HISTORY) chatHistory.pop_front();
}

// ==================== JSON 工具 ====================

string ChatBot::escapeJson(string s) {
	string result;
	for (char c : s) {
		switch (c) {
			case '"':  result += "\\\""; break;
			case '\\': result += "\\\\"; break;
			case '\n': result += "\\n";  break;
			case '\r': result += "\\r";  break;
			case '\t': result += "\\t";  break;
			default:   result += c;      break;
		}
	}
	return result;
}

string ChatBot::execCurl(string cmd) {
	string result;
	FILE* pipe = _popen(cmd.c_str(), "r");
	if (!pipe) return "";
	char buffer[256];
	while (fgets(buffer, sizeof(buffer), pipe) != NULL) result += buffer;
	_pclose(pipe);
	return result;
}

string ChatBot::callDeepSeekAPI(string question) {
	if (onToolCall) return executeAgentLoop(question);
	string body = "{\"model\":\"deepseek-chat\",\"messages\":[{\"role\":\"user\",\"content\":\""
	              + escapeJson(question) + "\"}]}";
	string tempFile = "api_request_temp.json";
	ofstream fout(tempFile); fout << body; fout.close();
	string cmd = "curl -s https://api.deepseek.com/chat/completions "
	             "-H \"Content-Type: application/json\" "
	             "-H \"Authorization: Bearer " + apiKey + "\" "
	             "-d @\"" + tempFile + "\"";
	string response = execCurl(cmd); remove(tempFile.c_str());
	if (response.empty()) return "API无响应。";
	if (response.find("\"error\"") != string::npos) return "API错误,请检查Key。";
	string c = parseAPIResponse(response);
	return c.empty() ? "API返回格式异常。" : c;
}

// ==================== Agent 工具定义 ====================

string ChatBot::buildToolsJSON() {
	return "["
		// 天气
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"weather\",\"description\":\"查询任意城市实时天气\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{"
				"\"city\":{\"type\":\"string\",\"description\":\"城市名,中英文均可\"}"
			"},\"required\":[\"city\"]}"
		"}},"
		// 音乐
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"music\",\"description\":\"播放/暂停/停止音乐或查看歌单\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{"
				"\"action\":{\"type\":\"string\",\"description\":\"play/暂停/停止/歌单\"},"
				"\"song\":{\"type\":\"string\",\"description\":\"歌曲名\"}"
			"},\"required\":[\"action\"]}"
		"}},"
		// 计算器
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"calculator\",\"description\":\"执行数学运算\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{"
				"\"expr\":{\"type\":\"string\",\"description\":\"算式如5+3\"}"
			"},\"required\":[\"expr\"]}"
		"}},"
		// 查看聊天记录
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"show_records\",\"description\":\"显示聊天历史记录\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{},\"required\":[]}"
		"}},"
		// 清空聊天记录
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"clear_records\",\"description\":\"清空聊天历史记录\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{},\"required\":[]}"
		"}},"
		// 数字人形象
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"show_avatar\",\"description\":\"显示数字人形象和当前信息\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{},\"required\":[]}"
		"}},"
		// 修改表情
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"change_emotion\",\"description\":\"修改数字人表情\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{"
				"\"emotion\":{\"type\":\"string\",\"description\":\"表情,如开心/难过/生气/惊讶/微笑\"}"
			"},\"required\":[\"emotion\"]}"
		"}},"
		// 系统信息
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"system_info\",\"description\":\"查看系统信息和使用说明\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{},\"required\":[]}"
		"}}"
	"]";
}

// ==================== Tool Call 解析 ====================

vector<ToolCall> ChatBot::parseToolCalls(string json) {
	vector<ToolCall> calls;
	string marker = "\"tool_calls\":[";
	size_t pos = json.find(marker);
	if (pos == string::npos) return calls;
	pos += marker.length();
	while (pos < json.length()) {
		size_t namePos = json.find("\"name\":\"", pos);
		if (namePos == string::npos || namePos > json.find("]", pos)) break;
		namePos += 8;
		string name;
		while (namePos < json.length() && json[namePos] != '"') name += json[namePos++];
		if (name.empty()) break;

		size_t argsPos = json.find("\"arguments\":\"", namePos);
		if (argsPos == string::npos || argsPos > json.find("]", pos)) break;
		argsPos += 14;
		string args;
		bool escaping = false;
		while (argsPos < json.length()) {
			char c = json[argsPos];
			if (escaping) { args += c; escaping = false; argsPos++; continue; }
			if (c == '\\') { escaping = true; argsPos++; continue; }
			if (c == '"') break;
			args += c; argsPos++;
		}
		ToolCall tc; tc.name = name; tc.args = args;
		calls.push_back(tc);
		pos = argsPos + 1;
	}
	return calls;
}

// ==================== Agent 执行循环 ====================

string ChatBot::executeAgentLoop(string question) {
	string messages = "[";
	messages += "{\"role\":\"system\",\"content\":\"你是数字人助手,性格友好。你可以查询天气、播放音乐、计算数学、"
	             "查看/清空聊天记录、显示数字人形象、修改表情、介绍系统。用中文简洁回复。\"}";
	for (size_t i = 0; i < chatHistory.size(); i++) {
		messages += ",{\"role\":\"user\",\"content\":\"" + escapeJson(chatHistory[i].first) + "\"}";
		messages += ",{\"role\":\"assistant\",\"content\":\"" + escapeJson(chatHistory[i].second) + "\"}";
	}
	messages += ",{\"role\":\"user\",\"content\":\"" + escapeJson(question) + "\"}";
	messages += "]";

	string tools = buildToolsJSON();
	string tempFile = "api_request_temp.json";

	// Round 1: 带 tools
	string body1 = "{\"model\":\"deepseek-chat\",\"messages\":" + messages + ",\"tools\":" + tools + "}";
	{ ofstream fout(tempFile); fout << body1; fout.close(); }
	string cmd1 = "curl -s https://api.deepseek.com/chat/completions "
	              "-H \"Content-Type: application/json\" "
	              "-H \"Authorization: Bearer " + apiKey + "\" "
	              "-d @\"" + tempFile + "\"";
	string resp1 = execCurl(cmd1); remove(tempFile.c_str());

	if (resp1.empty()) return "API无响应。";
	if (resp1.find("\"error\"") != string::npos) return "API错误。";

	// 无 tool_calls → 直接返回
	if (resp1.find("\"tool_calls\":[") == string::npos) {
		string c = parseAPIResponse(resp1);
		return c.empty() ? "未能解析回复" : c;
	}

	// 执行工具
	vector<ToolCall> calls = parseToolCalls(resp1);
	if (calls.empty()) return "工具调用解析失败。";

	vector<string> toolResults;
	for (size_t i = 0; i < calls.size(); i++) {
		string result = onToolCall ? onToolCall(toolUserData, calls[i].name, calls[i].args) : "工具未注册";
		toolResults.push_back(result);
		cout << "\n[Agent: " << calls[i].name;
		if (!calls[i].args.empty()) cout << "(" << calls[i].args << ")";
		cout << "]" << endl;
	}

	// Round 2: 不带 tools, 总结结果
	string messages2 = "[";
	messages2 += "{\"role\":\"system\",\"content\":\"你是数字人助手,根据工具返回的数据用自然语言简洁回复用户。用中文。\"}";
	for (size_t i = 0; i < chatHistory.size(); i++) {
		messages2 += ",{\"role\":\"user\",\"content\":\"" + escapeJson(chatHistory[i].first) + "\"}";
		messages2 += ",{\"role\":\"assistant\",\"content\":\"" + escapeJson(chatHistory[i].second) + "\"}";
	}
	messages2 += ",{\"role\":\"user\",\"content\":\"" + escapeJson(question) + "\"}";

	for (size_t i = 0; i < calls.size(); i++) {
		messages2 += ",{\"role\":\"assistant\",\"tool_calls\":[{"
		            "\"id\":\"c" + to_string(i) + "\","
		            "\"type\":\"function\","
		            "\"function\":{\"name\":\"" + calls[i].name + "\","
		            "\"arguments\":\"" + escapeJson(calls[i].args) + "\"}}]}";
		messages2 += ",{\"role\":\"tool\",\"tool_call_id\":\"c" + to_string(i) + "\","
		            "\"content\":\"" + escapeJson(toolResults[i]) + "\"}";
	}
	messages2 += "]";

	string body2 = "{\"model\":\"deepseek-chat\",\"messages\":" + messages2 + "}";
	{ ofstream fout(tempFile); fout << body2; fout.close(); }
	string cmd2 = "curl -s https://api.deepseek.com/chat/completions "
	              "-H \"Content-Type: application/json\" "
	              "-H \"Authorization: Bearer " + apiKey + "\" "
	              "-d @\"" + tempFile + "\"";
	string resp2 = execCurl(cmd2); remove(tempFile.c_str());

	if (resp2.empty()) return "API无响应。";
	if (resp2.find("\"error\"") != string::npos) return "API错误。";

	string fa = parseAPIResponse(resp2);
	return fa.empty() ? ("未生成回复。原始:" + resp2.substr(0, 80)) : fa;
}

string ChatBot::parseAPIResponse(string json) {
	string marker = "\"content\":\"";
	size_t pos = json.find(marker);
	if (pos == string::npos) return "";
	pos += marker.length();
	string content;
	bool escaping = false;
	for (size_t i = pos; i < json.length(); i++) {
		if (escaping) {
			switch (json[i]) {
				case 'n': content += '\n'; break;
				case 't': content += '\t'; break;
				case 'r': content += '\r'; break;
				case '\\': content += '\\'; break;
				case '"': content += '"'; break;
				default: content += json[i]; break;
			}
			escaping = false;
		} else if (json[i] == '\\') escaping = true;
		else if (json[i] == '"') break;
		else content += json[i];
	}
	return content;
}
