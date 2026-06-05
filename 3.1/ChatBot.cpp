#include "ChatBot.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
using namespace std;

const int ChatBot::MAX_HISTORY = 5;

ChatBot::ChatBot() {
	// === 原有关键词知识库（API 不可用时兜底） ===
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
	knowledgeBase["课程设计"]="课程设计要注意模块清晰，功能完整，运行稳定";
	knowledgeBase["什么是课程设计"]="课程设计是指有目的、有计划、有组织地系统化安排课程内容、教学计划和教材的过程，旨在提升学生的学习能力和综合应用能力。";
	knowledgeBase["抱抱"]="抱抱~";
	knowledgeBase["讲点笑话"]="程序员最疑惑的两件事：这段代码为什么跑不了？？？这段代码为什么能跑？？？";
	knowledgeBase["今晚吃什么"]="是啊，吃什么？";
	knowledgeBase["中午吃什么"]="是啊，吃什么？";
	knowledgeBase["早上吃什么"]="是啊，吃什么？";
	knowledgeBase["吃什么"]="是啊，吃什么？";
	knowledgeBase["你吃什么"]="我不用吃，有供电就行";
	knowledgeBase["Ciallo～(∠?ω< )⌒★"]="Ciallo～(∠?ω< )⌒★";
	knowledgeBase["ciallo"]="Ciallo～(∠?ω< )⌒★";
	knowledgeBase["Ciallo"]="Ciallo～(∠?ω< )⌒★";
	knowledgeBase["你是人类吗"]="我是数字人助手";
	knowledgeBase["音乐"]="请使用音乐播放功能播放音乐";
	knowledgeBase["播放音乐"]="请使用音乐播放功能播放音乐";
	knowledgeBase["放歌"]="请使用音乐播放功能播放音乐";
	knowledgeBase["出行建议"]="可以通过天气查询功能获取相关出行建议哦~";
	knowledgeBase["大锤"]="80！";
	knowledgeBase["游戏"]="要少打游戏哦~";
	knowledgeBase["推荐游戏"]="虽然建议少打游戏，但硬要推荐的话，minecraaft吧";
	knowledgeBase["嘎嘎滴辣虾"]="安迪~~~";
	knowledgeBase["宫廷玉液酒"]="一百八一杯~";
	knowledgeBase["这酒怎么样"]="听我给你吹~";
	knowledgeBase["这酒这么样"]="你咋还打错字了？";
	knowledgeBase["推荐音乐"]="推荐飞行雪绒的《纸飞机》";
	knowledgeBase["推荐歌曲"]="推荐飞行雪绒的《碎花》";
	knowledgeBase["有没有好听的歌曲"]="推荐飞行雪绒的《小小奇迹》";
	knowledgeBase["热门歌曲"]="推荐飞行雪绒的《小小奇迹》";
	knowledgeBase["天气查询"]="使用天气查询功能能更精准地查询天气呦~";
	knowledgeBase["彩蛋"]="这是彩蛋";
	knowledgeBase["关闭"]="拜拜，期待下次聊天！";
	knowledgeBase["bye"]="拜拜，期待下次聊天！";
	knowledgeBase["拜拜"]="拜拜，期待下次聊天！";
	knowledgeBase["再见"] = "拜拜，期待下次聊天！";

	// === 尝试读取 DeepSeek API Key ===
	apiEnabled = false;
	ifstream fin("api_key.txt");
	if (fin.is_open()) {
		string line;
		while (getline(fin, line)) {
			size_t start = line.find_first_not_of(" \t\r\n");
			size_t end = line.find_last_not_of(" \t\r\n");
			if (start == string::npos) continue;
			string trimmed = line.substr(start, end - start + 1);
			if (!trimmed.empty() && trimmed[0] != '#' &&
			    trimmed.find("sk-") == 0) {
				apiKey = trimmed;
				apiEnabled = true;
				break;
			}
		}
		fin.close();
	}
}

// ==================== 原有方法 ====================

string ChatBot::getReply(string question) {
	string ans;
	if (apiEnabled) {
		ans = callDeepSeekAPI(question);
	} else {
		ans = matchKeyword(question);
	}
	saveToHistory(question, ans);
	return ans;
}

void ChatBot::addKnowledge(string keyword, string answer) {
	knowledgeBase[keyword] = answer;
}

void ChatBot::clearHistory() {
	chatHistory.clear();
}

void ChatBot::setToolCallback(ToolCallback cb) {
	onToolCall = cb;
}

string ChatBot::matchKeyword(string question) {
	for (auto& item : knowledgeBase) {
		if (question.find(item.first) != string::npos) {
			return item.second;
		}
	}
	return "你说的是什么呀？我暂时还不明白这些QAQ。";
}

void ChatBot::saveToHistory(string q, string a) {
	chatHistory.push_back(make_pair(q, a));
	if (chatHistory.size() > MAX_HISTORY) {
		chatHistory.pop_front();
	}
}

// ==================== DeepSeek API 相关 ====================

string ChatBot::escapeJson(string s) {
	string result;
	for (size_t i = 0; i < s.size(); i++) {
		char c = s[i];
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
	while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
		result += buffer;
	}
	_pclose(pipe);
	return result;
}

string ChatBot::callDeepSeekAPI(string question) {
	if (onToolCall) {
		return executeAgentLoop(question);
	}
	string escaped = escapeJson(question);
	string body = "{\"model\":\"deepseek-chat\",\"messages\":[{\"role\":\"user\",\"content\":\""
	              + escaped + "\"}]}";

	string tempFile = "api_request_temp.json";
	ofstream fout(tempFile);
	if (!fout.is_open()) return "API调用失败：无法创建请求临时文件";
	fout << body;
	fout.close();

	string cmd = "curl -s https://api.deepseek.com/chat/completions "
	             "-H \"Content-Type: application/json\" "
	             "-H \"Authorization: Bearer " + apiKey + "\" "
	             "-d @\"" + tempFile + "\"";

	string response = execCurl(cmd);
	remove(tempFile.c_str());

	if (response.empty()) return "API调用失败：无响应，请检查网络连接。";
	if (response.find("\"error\"") != string::npos)
		return "API返回错误，请检查API Key是否正确。";
	string content = parseAPIResponse(response);
	if (content.empty()) return "API返回格式异常，请稍后重试。";
	return content;
}

// ==================== Agent 工具调用 ====================

string ChatBot::buildToolsJSON() {
	return "["
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"weather\","
			"\"description\":\"查询指定城市天气\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{"
				"\"city\":{\"type\":\"string\",\"description\":\"城市名\"}"
			"},\"required\":[\"city\"]}"
		"}},"
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"music\","
			"\"description\":\"播放、暂停、停止音乐或查看歌单\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{"
				"\"action\":{\"type\":\"string\",\"description\":\"play/暂停/停止/歌单\"},"
				"\"song\":{\"type\":\"string\",\"description\":\"歌曲名\"}"
			"},\"required\":[\"action\"]}"
		"}},"
		"{\"type\":\"function\",\"function\":{"
			"\"name\":\"calculator\","
			"\"description\":\"计算数学表达式\","
			"\"parameters\":{\"type\":\"object\",\"properties\":{"
				"\"expr\":{\"type\":\"string\",\"description\":\"算式如5+3\"}"
			"},\"required\":[\"expr\"]}"
		"}}"
	"]";
}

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

		argsPos += 13; // "arguments":" is 13 chars
		string args;
		bool escaping = false;
		while (argsPos < json.length()) {
			char c = json[argsPos];
			if (escaping) { args += c; escaping = false; argsPos++; continue; }
			if (c == '\\') { escaping = true; argsPos++; continue; }
			if (c == '"') break;
			args += c;
			argsPos++;
		}

		ToolCall tc;
		tc.name = name;
		tc.args = args;
		calls.push_back(tc);
		pos = argsPos + 1;
	}
	return calls;
}

string ChatBot::executeAgentLoop(string question) {
	// Step 1: 构造基础 messages
	string messages = "[";
	messages += "{\"role\":\"system\",\"content\":\"你是数字人助手，能查询天气、播放音乐、计算数学。用中文简洁回复。\"}";
	for (size_t i = 0; i < chatHistory.size(); i++) {
		messages += ",{\"role\":\"user\",\"content\":\"" + escapeJson(chatHistory[i].first) + "\"}";
		messages += ",{\"role\":\"assistant\",\"content\":\"" + escapeJson(chatHistory[i].second) + "\"}";
	}
	messages += ",{\"role\":\"user\",\"content\":\"" + escapeJson(question) + "\"}";
	messages += "]";

	string tools = buildToolsJSON();
	string tempFile = "api_request_temp.json";

	// Step 2: 第一轮 — 带 tools，让模型决定是否调用工具
	string body1 = "{\"model\":\"deepseek-chat\",\"messages\":" + messages
	               + ",\"tools\":" + tools + "}";
	{
		ofstream fout(tempFile);
		fout << body1;
		fout.close();
	}
	string cmd1 = "curl -s https://api.deepseek.com/chat/completions "
	              "-H \"Content-Type: application/json\" "
	              "-H \"Authorization: Bearer " + apiKey + "\" "
	              "-d @\"" + tempFile + "\"";
	string resp1 = execCurl(cmd1);
	remove(tempFile.c_str());

	if (resp1.empty()) return "API无响应。";
	if (resp1.find("\"error\"") != string::npos) return "API错误，请检查Key。";

	// 没有 tool_calls → 直接返回文本回复
	if (resp1.find("\"tool_calls\":[") == string::npos) {
		string c = parseAPIResponse(resp1);
		return c.empty() ? "未能解析回复" : c;
	}

	// Step 3: 模型要求调用工具 → 执行工具
	vector<ToolCall> calls = parseToolCalls(resp1);
	if (calls.empty()) return "工具调用解析失败。";

	// 存储工具执行结果，避免重复调用回调
	vector<string> toolResults;
	for (size_t i = 0; i < calls.size(); i++) {
		string result = onToolCall ? onToolCall(calls[i].name, calls[i].args) : "工具未注册";
		toolResults.push_back(result);
		cout << "\n[Agent 调用工具: " << calls[i].name << "(" << calls[i].args << ")]" << endl;
	}

	// Step 4: 第二轮 — 不带 tools，直接给模型工具结果让它总结
	string messages2 = "[";
	messages2 += "{\"role\":\"system\",\"content\":\"你是数字人助手，根据工具返回的数据，用自然语言简洁回答用户。用中文。\"}";
	for (size_t i = 0; i < chatHistory.size(); i++) {
		messages2 += ",{\"role\":\"user\",\"content\":\"" + escapeJson(chatHistory[i].first) + "\"}";
		messages2 += ",{\"role\":\"assistant\",\"content\":\"" + escapeJson(chatHistory[i].second) + "\"}";
	}
	messages2 += ",{\"role\":\"user\",\"content\":\"" + escapeJson(question) + "\"}";

	// 注入 assistant tool_call（不含 content 字段，与 DeepSeek 兼容）
	for (size_t i = 0; i < calls.size(); i++) {
		messages2 += ",{\"role\":\"assistant\",\"tool_calls\":[{"
		            "\"id\":\"call_00" + to_string(i) + "\","
		            "\"type\":\"function\","
		            "\"function\":{\"name\":\"" + calls[i].name + "\","
		            "\"arguments\":\"" + escapeJson(calls[i].args) + "\"}}]}";
		messages2 += ",{\"role\":\"tool\",\"tool_call_id\":\"call_00" + to_string(i) + "\","
		            "\"content\":\"" + escapeJson(toolResults[i]) + "\"}";
	}
	messages2 += "]";

	string body2 = "{\"model\":\"deepseek-chat\",\"messages\":" + messages2 + "}";
	{
		ofstream fout(tempFile);
		fout << body2;
		fout.close();
	}
	string cmd2 = "curl -s https://api.deepseek.com/chat/completions "
	              "-H \"Content-Type: application/json\" "
	              "-H \"Authorization: Bearer " + apiKey + "\" "
	              "-d @\"" + tempFile + "\"";
	string resp2 = execCurl(cmd2);
	remove(tempFile.c_str());

	if (resp2.empty()) return "第二轮API无响应。";
	if (resp2.find("\"error\"") != string::npos) return "API错误，请检查Key。";

	string finalAnswer = parseAPIResponse(resp2);
	if (finalAnswer.empty()) {
		return "Agent未能生成回复。原始响应前80字符：\"" + resp2.substr(0, 80) + "\"";
	}
	return finalAnswer;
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
		} else if (json[i] == '\\') {
			escaping = true;
		} else if (json[i] == '"') {
			break;
		} else {
			content += json[i];
		}
	}
	return content;
}
