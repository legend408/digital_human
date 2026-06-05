#include "SystemController.h"
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

static bool parseExpression(const string& input, double& a, char& op, double& b) {
    string expression;
    for (char ch : input) {
        if (ch != ' ' && ch != '\t') {
            expression += ch;
        }
    }

    if (!expression.empty() && expression.back() == '=') {
        expression.pop_back();
    }

    size_t opPos = string::npos;
    for (size_t i = 1; i < expression.size(); ++i) {
        char ch = expression[i];
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%') {
            opPos = i;
            op = ch;
            break;
        }
    }

    if (opPos == string::npos) {
        return false;
    }

    string left = expression.substr(0, opPos);
    string right = expression.substr(opPos + 1);
    if (left.empty() || right.empty()) {
        return false;
    }

    char* end = nullptr;
    a = strtod(left.c_str(), &end);
    if (end == left.c_str() || *end != '\0') {
        return false;
    }

    b = strtod(right.c_str(), &end);
    if (end == right.c_str() || *end != '\0') {
        return false;
    }

    return true;
}

void SystemController::showMenu() {
    cout << "\n====== 模拟数字人 ======\n";
    cout << "1. 查看数字人形象\n";
    cout << "2. 修改数字人信息\n";
    cout << "3. 文字聊天\n";
    cout << "4. 模拟语音识别\n";
    cout << "5. 功能命令中心\n";
    cout << "6. 查看聊天记录\n";
    cout << "7. 清空聊天记录\n";
    cout << "8. 系统说明\n";
    cout << "9. 修改数字人表情\n";
    cout << "0. 退出系统\n";
    cout << "选择功能: ";
}
void SystemController::handleChoice(int choice) {
    if (choice == 1) {
		human.showAvatar();
	}
    else if (choice == 2) {
        string name, gender, personality;
        int age;
        cout << "姓名: ";
		cin >> name;
        cout << "年龄: ";
        while (!(cin >> age) || age < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "年龄必须是非负整数，请重新输入: ";
        }
        cout << "性别: ";
        cin >> gender;
        cout << "性格: ";
		cin >> personality;
        human.setInfo(name, age, gender, personality);
		cout << "数字人信息修改成功！\n";
    }
    else if (choice == 9) {
        string emotion;
        human.showEmotion();
        cout << "请输入新的表情: ";
        cin >> emotion;
        human.changeEmotion(emotion);
        cout << "数字人表情修改成功！\n";
        human.showEmotion();
    }
    else if (choice == 3) {
        string input;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout <<"进入文字聊天模式，输入q可退出到主菜单\n\n";
		bool first =true;
		while(true){
			if(first){
				cout << "问问ChatGPT: ";
				first =false;
			}else {
			cout<<"回复ChatGPT: ";
			}
			
			getline(cin, input);
			if (input == "q"){
				cout<<"已退出文字聊天模式\n";
				break;
			}
			string reply = chatBot.getReply(input);
			cout << "ChatGPT 5.5: " << reply << endl;
			fileManager.saveRecord(input, reply);
		}

    }
    else if (choice == 4) {
    	cout <<"进入模拟语音识别，输入q可退出到主菜单\n\n";
    	cin.ignore(numeric_limits<streamsize>::max(), '\n');
    	while(true){
        string cmd = recognizer.listen();
        if (cmd == "q"){
				cout<<"已退出模拟语音识别\n";
				break;
			}
        string result = recognizer.recognize(cmd);
        cout << "识别结果: " << result << endl;
        fileManager.saveRecord(cmd, result);
		}
    }
    else if (choice == 5) {
	   	string func;
		cout << "进入功能命令中心，输入 q 返回主菜单。\n";
		while (true) {
			cout << "\n请输入命令：音乐 / 天气 / 计算器，输入 q 返回主菜单：";
			cin >> func;
			if (func == "q") {
				cout << "已退出功能命令中心，返回主菜单。\n";
				break;
			}
			if (func.find("音乐") != string::npos) {
				string songName;
                music.showSongList();
				while (true) {
					cout << "请输入歌曲名，或输入 暂停 / 停止 / 歌单，输入 q 返回功能命令中心：";
					cin >> songName;
					if (songName == "q") {
						cout << "已退出音乐模块，返回功能命令中心。\n";
						break;
					}
                    if (songName == "暂停") {
                        music.pauseMusic();
                    }
                    else if (songName == "停止") {
                        music.stopMusic();
                    }
                    else if (songName == "歌单") {
                        music.showSongList();
                    }
                    else {
					    music.playMusic(songName);
                    }
				}
			}
			else if (func.find("天气") != string::npos) {
				string city;
                weather.showSupportCity();
				while (true) {
					cout << "请输入城市，输入 q 返回功能命令中心：";
					cin >> city;
					if (city == "q") {
						cout << "已退出天气模块，返回功能命令中心。\n";
						break;
					}
					weather.queryWeather(city);
				}
			}
			else if (func.find("计算") != string::npos) {
				string expression;
                calculator.showOperator();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				while (true) {
					cout << "请输入算式，例如 5 + 3 或 89-9=，输入 q 返回功能命令中心：";
					getline(cin, expression);
					if (expression == "q") {
						cout << "已退出计算器模块，返回功能命令中心。\n";
						break;
					}

					double a;
					char op;
					double b;
					if (!parseExpression(expression, a, op, b)) {
						cout << "算式格式错误，请输入类似 5 + 3、89-9=、10/2、5%2 的运算。\n";
						continue;
					}

					calculator.calculate(a, b, op);
				}
			}
			else {
				cout << "暂时不支持这个功能命令。\n";
			}
		}
	}
    else if (choice == 6) {
			fileManager.showRecord();
    }
    else if (choice == 7) {
		fileManager.clearRecord();
        cout << "聊天记录已清空。\n";
    }
	else if (choice == 8) {
			cout << "本系统是基于 C++ 面向对象思想设计的数字人助手模拟系统。\n";
			cout << "系统包含数字人形象、模拟语音识别、文字聊天、天气查询、音乐播放、计算器和聊天记录保存功能。\n";
			cout << "负责本系统开发的小组成员以及对应任务有\n"
				"张峰源: 4模拟语音识别，\n"
				"梁家瑞: 1程序菜单入口，\n"
				"杜令伟: 5功能命令中心，\n"
				"公梓豪: 2数字人形象信息，\n"
				"李宗泽: 3文字聊天，\n"
				"翁绍成: 6聊天记录保存。\n";
   }
	else if (choice == 0) {
			cout << "系统已退出。\n";
    }
	else {
			cout << "无效选项，请重新输入。\n";
    }
}
void SystemController::run() {
	registerTools();
	while (true) {
        int choice = -1;
		showMenu();
		if (!(cin >> choice)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "请输入数字菜单选项。\n";
			continue;
		}
		handleChoice(choice);
        if (choice == 0) {
            break;
        }
    }
}

void SystemController::registerTools() {
	chatBot.setToolCallback([this](string toolName, string args) -> string {
		stringstream capture;
		streambuf* oldCout = cout.rdbuf(capture.rdbuf());

		// 去除 args 中的空格，兼容 LLM 生成的 {"city": "北京"} 和 {"city":"北京"}
		string compact;
		for (char c : args) if (c != ' ') compact += c;

		if (toolName == "weather") {
			string marker = "\"city\":\"";
			size_t p = compact.find(marker);
			if (p != string::npos) {
				p += marker.length();
				string city;
				while (p < compact.length() && compact[p] != '"') city += compact[p++];
				weather.queryWeather(city);
			} else {
				cout << "参数错误，请输入城市名";
			}
		}
		else if (toolName == "music") {
			string action, song;
			size_t ap = compact.find("\"action\":\"");
			if (ap != string::npos) {
				ap += 10;
				while (ap < compact.length() && compact[ap] != '"') action += compact[ap++];
			}
			size_t sp = compact.find("\"song\":\"");
			if (sp != string::npos) {
				sp += 8;
				while (sp < compact.length() && compact[sp] != '"') song += compact[sp++];
			}
			if (action == "歌单" || action == "list") {
				music.showSongList();
			} else if (action == "暂停" || action == "pause") {
				music.pauseMusic();
			} else if (action == "停止" || action == "stop") {
				music.stopMusic();
			} else if ((action == "play" || action.empty()) && !song.empty()) {
				music.playMusic(song);
			} else {
				cout << "音乐操作参数不正确，可用: 歌单/暂停/停止/播放+歌曲名";
			}
		}
		else if (toolName == "calculator") {
			string marker = "\"expr\":\"";
			size_t p = compact.find(marker);
			if (p != string::npos) {
				p += marker.length();
				string expr;
				while (p < compact.length() && compact[p] != '"') expr += compact[p++];
				size_t i = 0;
				string num1, num2;
				char op = 0;
				while (i < expr.length() && (isdigit(expr[i]) || expr[i]=='.' || expr[i]=='-')) num1 += expr[i++];
				if (i < expr.length()) { op = expr[i]; i++; }
				while (i < expr.length()) num2 += expr[i++];
				if (op && !num1.empty() && !num2.empty()) {
					double a = stod(num1), b = stod(num2);
					calculator.calculate(a, b, op);
				} else {
					cout << "算式格式错误，请输入类似 5+3 的运算";
				}
			} else {
				cout << "参数错误，请输入算式";
			}
		}
		else {
			cout << "未知工具: " << toolName;
		}

		cout.rdbuf(oldCout);
		return capture.str();
	});
}













