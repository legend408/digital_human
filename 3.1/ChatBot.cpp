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
			// 去除首尾空白
			size_t start = line.find_first_not_of(" \t\r\n");
			size_t end = line.find_last_not_of(" \t\r\n");
			if (start == string::npos) continue;
			string trimmed = line.substr(start, end - start + 1);
			// 跳过注释行，只接受以 sk- 开头的有效 key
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
	// 未注册工具回调时，走普通聊天（无 tools）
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
	string content = parseAPIResponse(response);
	if (content.empty()) {
		if (response.find("\"error\"") != string::npos)
			return "API返回错误，请检查API Key是否正确。";
		return "API返回格式异常，请稍后重试。";
	}
	return content;
}

// ==================== Agent 工具调用 ====================

string ChatBot::buildToolsJSON() {
	// 定义三个可用工具
	return "["
		"{"
			"\"type\":\"function\","
			"\"function\":{"
				"\"name\":\"weather\","
				"\"description\":\"查询指定城市的天气\","
				"\"parameters\":{"
					"\"type\":\"object\","
					"\"properties\":{"
						"\"city\":{\"type\":\"string\",\"description\":\"城市名，如北京\"}"
					"},"
					"\"required\":[\"city\"]"
				"}"
			"}"
		"},"
		"{"
			"\"type\":\"function\","
			"\"function\":{"
				"\"name\":\"music\","
				"\"description\":\"播放、暂停、停止音乐或查看歌单\","
				"\"parameters\":{"
					"\"type\":\"object\","
					"\"properties\":{"
						"\"action\":{\"type\":\"string\",\"description\":\"play/暂停/停止/歌单\"},"
						"\"song\":{\"type\":\"string\",\"description\":\"歌曲名\"}"
					"},"
					"\"required\":[\"action\"]"
				"}"
			"}"
		"},"
		"{"
			"\"type\":\"function\","
			"\"function\":{"
				"\"name\":\"calculator\","
				"\"description\":\"执行数学运算\","
				"\"parameters\":{"
					"\"type\":\"object\","
					"\"properties\":{"
						"\"expr\":{\"type\":\"string\",\"description\":\"算式，如 5+3\"}"
					"},"
					"\"required\":[\"expr\"]"
				"}"
			"}"
		"}"
	"]";
}

vector<ToolCall> ChatBot::parseToolCalls(string json) {
	vector<ToolCall> calls;
	// 解析 assistant 消息中的 tool_calls 数组
	// {"choices":[{"message":{"tool_calls":[{"function":{"name":"weather","arguments":"{\"city\":\"北京\"}"}}]}}]}
	string marker = "\"tool_calls\":[";
	size_t pos = json.find(marker);
	if (pos == string::npos) return calls;

	pos += marker.length();
	// 逐个提取 function.name 和 function.arguments
	while (pos < json.length()) {
		// 找下一个 "name":
		size_t namePos = json.find("\"name\":\"", pos);
		if (namePos == string::npos || namePos > json.find("]", pos)) break;

		namePos += 8;
		string name;
		while (namePos < json.length() && json[namePos] != '"') {
			name += json[namePos++];
		}
		if (name.empty()) break;

		// 找 "arguments":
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
			args += c;
			argsPos++;
		}

		ToolCall tc;
		tc.name = name;
		tc.args = args;
		calls.push_back(tc);

		// 跳过已处理的部分
		pos = argsPos + 1;
	}
	return calls;
}

string ChatBot::executeAgentLoop(string question) {
	// 构造 messages：system + 用户输入
	string messages = "[";

	// system prompt
	messages += "{\"role\":\"system\",\"content\":\"你是数字人助手，能用工具查询天气、播放音乐、计算数学。"
	             "当用户问天气时调用weather工具，问音乐时调用music工具，问计算时调用calculator工具。用中文回复。\"}";

	// 把 chatHistory 也加进去（如果有）
	for (size_t i = 0; i < chatHistory.size(); i++) {
		messages += ",{\"role\":\"user\",\"content\":\"" + escapeJson(chatHistory[i].first) + "\"}";
		messages += ",{\"role\":\"assistant\",\"content\":\"" + escapeJson(chatHistory[i].second) + "\"}";
	}

	messages += ",{\"role\":\"user\",\"content\":\"" + escapeJson(question) + "\"}";
	messages += "]";

	string tools = buildToolsJSON();

	const int MAX_ROUNDS = 3; // 最多 3 轮 Agent 循环
	string finalAnswer;

	for (int round = 0; round < MAX_ROUNDS; round++) {
		// 构造带 tools 的请求体
		string body = "{\"model\":\"deepseek-chat\",\"messages\":" + messages
		              + ",\"tools\":" + tools + "}";

		string tempFile = "api_request_temp.json";
		ofstream fout(tempFile);
		if (!fout.is_open()) return "Agent调用失败：无法创建请求临时文件";
		fout << body;
		fout.close();

		string cmd = "curl -s https://api.deepseek.com/chat/completions "
		             "-H \"Content-Type: application/json\" "
		             "-H \"Authorization: Bearer " + apiKey + "\" "
		             "-d @\"" + tempFile + "\"";

		string response = execCurl(cmd);
		remove(tempFile.c_str());

		if (response.empty()) return "Agent调用失败：无响应。";
		if (response.find("\"error\"") != string::npos)
			return "Agent调用失败，请检查API Key。";

		// 检查是否有 tool_calls
		if (response.find("\"tool_calls\":[") != string::npos) {
			vector<ToolCall> calls = parseToolCalls(response);
			if (calls.empty()) return "Agent解析工具调用失败。";

			// 执行工具并将结果注入 messages
			for (size_t i = 0; i < calls.size(); i++) {
				string result;
				if (onToolCall) {
					result = onToolCall(calls[i].name, calls[i].args);
				} else {
					result = "工具未注册";
				}

				cout << "\n[Agent 调用工具: " << calls[i].name << "(" << calls[i].args << ")]" << endl;

				// 注入 assistant 的 tool_call 消息
				messages += ",{\"role\":\"assistant\",\"content\":null,\"tool_calls\":[{"
				           "\"id\":\"call_" + to_string(round) + "_" + to_string(i) + "\","
				           "\"type\":\"function\","
				           "\"function\":{\"name\":\"" + calls[i].name + "\","
				           "\"arguments\":\"" + escapeJson(calls[i].args) + "\"}}]}";

				// 注入 tool 返回结果
				messages += ",{\"role\":\"tool\",\"tool_call_id\":\"call_"
				           + to_string(round) + "_" + to_string(i) + "\","
				           + "\"content\":\"" + escapeJson(result) + "\"}";
			}
			// 继续下一轮循环，让 LLM 根据工具结果生成最终回复
			continue;
		}

		// 没有 tool_calls，解析 content
		finalAnswer = parseAPIResponse(response);
		if (!finalAnswer.empty()) break;
	}

	if (finalAnswer.empty()) {
		finalAnswer = "Agent思考后没有给出回复，请再试一次。";
	}
	return finalAnswer;
}

string ChatBot::parseAPIResponse(string json) {
	// 查找 "content":" 标记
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
			break;  // 到达 content 结束位置
		} else {
			content += json[i];
		}
	}
	return content;
}
