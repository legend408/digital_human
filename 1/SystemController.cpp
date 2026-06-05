#include "SystemController.h"
#include <iostream>
#include <limits>
using namespace std;

static string stripSpaces(const string& s) {
	string r; for (char c : s) if (c != ' ') r += c; return r;
}

string toolDispatch(void* userData, string toolName, string args) {
	SystemController* self = (SystemController*)userData;
	stringstream capture;
	streambuf* oldCout = cout.rdbuf(capture.rdbuf());
	string compact = stripSpaces(args);

	if (toolName == "weather") {
		string marker = "\"city\":\"";
		size_t p = compact.find(marker);
		if (p != string::npos) {
			p += marker.length();
			string city;
			while (p < compact.length() && compact[p] != '"') city += compact[p++];
			self->weather.queryWeather(city);
		} else cout << "请输入城市名";
	}
	else if (toolName == "music") {
		string action, song;
		size_t ap = compact.find("\"action\":\"");
		if (ap != string::npos) { ap += 10; while (ap < compact.length() && compact[ap] != '"') action += compact[ap++]; }
		size_t sp = compact.find("\"song\":\"");
		if (sp != string::npos) { sp += 8; while (sp < compact.length() && compact[sp] != '"') song += compact[sp++]; }
		if (action == "歌单" || action == "list") self->music.showSongList();
		else if (action == "暂停" || action == "pause") self->music.pauseMusic();
		else if (action == "停止" || action == "stop") self->music.stopMusic();
		else if ((action == "play" || action.empty()) && !song.empty()) self->music.playMusic(song);
		else cout << "音乐操作参数不正确，可用: 歌单/暂停/停止/播放+歌曲名";
	}
	else if (toolName == "calculator") {
		string marker = "\"expr\":\"";
		size_t p = compact.find(marker);
		if (p != string::npos) {
			p += marker.length();
			string expr;
			while (p < compact.length() && compact[p] != '"') expr += compact[p++];
			string num1, num2; char op = 0; size_t i = 0;
			while (i < expr.length() && (isdigit(expr[i]) || expr[i]=='.' || expr[i]=='-')) num1 += expr[i++];
			if (i < expr.length()) { op = expr[i]; i++; }
			while (i < expr.length()) num2 += expr[i++];
			if (op && !num1.empty() && !num2.empty())
				self->calculator.calculate(stod(num1), stod(num2), op);
			else cout << "算式格式错误";
		} else cout << "请输入算式";
	}
	else if (toolName == "show_records") {
		self->fileManager.showRecord();
	}
	else if (toolName == "clear_records") {
		self->fileManager.clearRecord();
		cout << "聊天记录已清空。";
	}
	else if (toolName == "show_avatar") {
		self->human.showAvatar();
	}
	else if (toolName == "change_emotion") {
		string marker = "\"emotion\":\"";
		size_t p = compact.find(marker);
		if (p != string::npos) {
			p += marker.length();
			string emo;
			while (p < compact.length() && compact[p] != '"') emo += compact[p++];
			self->human.changeEmotion(emo);
			cout << "表情已改为: " << emo;
		} else cout << "请输入表情名";
	}
	else if (toolName == "system_info") {
		cout << "数字人助手 v2.0 - 基于 DeepSeek 大模型的 AI Agent\n"
		     << "可用功能: 天气查询 | 音乐播放 | 数学计算 | 聊天记录 | 数字人形象\n"
		     << "技术栈: C++17 + DeepSeek API + wttr.in 天气";
	}
	else {
		cout << "未知工具: " << toolName;
	}

	cout.rdbuf(oldCout);
	return capture.str();
}

void SystemController::registerTools() {
	chatBot.setToolCallback(this, toolDispatch);
}

void SystemController::showBanner() {
	cout << "\n"
	     << "+==========================================+\n"
	     << "|       数字人助手 - AI Agent              |\n"
	     << "+==========================================+\n"
	     << "| [天气] 查天气    [音乐] 播放音乐         |\n"
	     << "| [计算] 算数学    [记录] 查看/清空记录    |\n"
	     << "| [形象] 看数字人  [表情] 修改表情         |\n"
	     << "| [说明] 系统信息                          |\n"
	     << "+------------------------------------------+\n"
	     << "|  直接说话,AI自动判断该干什么              |\n"
	     << "|  输入 q 或 退出 结束对话                 |\n"
	     << "+==========================================+\n\n";
}

void SystemController::run() {
	registerTools();
	showBanner();

	cout << "数字人: 你好! 有什么可以帮你的? (输入 q 退出)\n" << endl;

	string input;
	while (true) {
		cout << "你> ";
		getline(cin, input);
		if (input.empty()) continue;
		if (input == "q" || input == "退出") break;

		string reply = chatBot.getReply(input);
		cout << "数字人> " << reply << endl;
		fileManager.saveRecord(input, reply);
	}
	cout << "\n再见! 期待下次聊天~" << endl;
}
