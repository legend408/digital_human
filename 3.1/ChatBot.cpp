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
		ans = callDeepSeekAPIStreaming(question);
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

// ==================== SSE 流式回复（逐字打印） ====================

string ChatBot::execCurlStreaming(string cmd) {
	string fullContent;
	FILE* pipe = _popen(cmd.c_str(), "r");
	if (!pipe) return "";

	char buffer[4096];
	while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
		string line(buffer);

		// SSE 事件以 "data: " 开头
		if (line.find("data: ") != 0) continue;

		string data = line.substr(6); // 去掉 "data: "
		// 去除末尾的 \r\n
		while (!data.empty() && (data.back() == '\r' || data.back() == '\n')) {
			data.pop_back();
		}

		// 流结束标志
		if (data == "[DONE]") break;
		if (data.empty()) continue;

		// 解析 chunk 中的增量内容
		string chunk = parseStreamChunk(data);
		if (!chunk.empty()) {
			fullContent += chunk;
			cout << chunk << flush;  // 逐字打印到终端
		}
	}
	_pclose(pipe);
	return fullContent;
}

string ChatBot::callDeepSeekAPIStreaming(string question) {
	// 构造带 stream:true 的请求体
	string escaped = escapeJson(question);
	string body = "{\"model\":\"deepseek-chat\",\"messages\":[{\"role\":\"user\",\"content\":\""
	              + escaped + "\"}],\"stream\":true}";

	// 写入临时文件
	string tempFile = "api_request_temp.json";
	ofstream fout(tempFile);
	if (!fout.is_open()) {
		return "API调用失败：无法创建请求临时文件";
	}
	fout << body;
	fout.close();

	// curl -N 关闭输出缓冲，确保 SSE 数据实时到达
	string cmd = "curl -s -N https://api.deepseek.com/chat/completions "
	             "-H \"Content-Type: application/json\" "
	             "-H \"Authorization: Bearer " + apiKey + "\" "
	             "-d @\"" + tempFile + "\"";

	// 先输出一行提示
	cout << endl;

	// 执行流式请求
	string fullContent = execCurlStreaming(cmd);
	remove(tempFile.c_str());

	if (fullContent.empty()) {
		return "API调用失败：无响应，请检查网络连接。";
	}

	cout << endl; // 回复结束，换行
	return fullContent;
}

string ChatBot::parseStreamChunk(string json) {
	// SSE chunk 格式: {"choices":[{"delta":{"content":"文本"},"index":0}]}
	// 注意：streaming 模式下字段是 delta，非 streaming 是 message
	string marker = "\"delta\":{\"content\":\"";
	size_t pos = json.find(marker);
	if (pos == string::npos) return "";

	pos += marker.length();
	string content;
	bool escaping = false;

	for (size_t i = pos; i < json.length(); i++) {
		char c = json[i];
		if (escaping) {
			switch (c) {
				case '"':  content += '"';  break;
				case '\\': content += '\\'; break;
				case 'n':  content += '\n'; break;
				case 'r':  content += '\r'; break;
				case 't':  content += '\t'; break;
				default:   content += c;    break;
			}
			escaping = false;
		} else if (c == '\\') {
			escaping = true;
		} else if (c == '"') {
			break;
		} else {
			content += c;
		}
	}
	return content;
}

string ChatBot::callDeepSeekAPI(string question) {
	// 转义用户输入
	string escaped = escapeJson(question);

	// 构造 JSON 请求体
	string body = "{\"model\":\"deepseek-chat\",\"messages\":[{\"role\":\"user\",\"content\":\""
	              + escaped + "\"}]}";

	// 写入临时文件，避免命令行转义问题
	string tempFile = "api_request_temp.json";
	ofstream fout(tempFile);
	if (!fout.is_open()) {
		return "API调用失败：无法创建请求临时文件";
	}
	fout << body;
	fout.close();

	// 构造 curl 命令
	string cmd = "curl -s https://api.deepseek.com/chat/completions "
	             "-H \"Content-Type: application/json\" "
	             "-H \"Authorization: Bearer " + apiKey + "\" "
	             "-d @\"" + tempFile + "\"";

	// 执行请求
	string response = execCurl(cmd);

	// 清理临时文件
	remove(tempFile.c_str());

	// 解析响应
	if (response.empty()) {
		return "API调用失败：无响应，请检查网络连接。";
	}

	string content = parseAPIResponse(response);
	if (content.empty()) {
		// API 返回了内容但解析失败，可能是报错
		if (response.find("\"error\"") != string::npos) {
			return "API返回错误，请检查API Key是否正确。";
		}
		return "API返回格式异常，请稍后重试。";
	}

	return content;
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
