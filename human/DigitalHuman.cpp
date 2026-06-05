  #include "DigitalHuman.h"
#include <iostream>
using namespace std;
DigitalHuman::DigitalHuman() {
    personality = "友好";
	emotion = "开心";
}
void DigitalHuman::showAvatar() {
    cout << "========== 数字人形象 ==========" << endl;
    cout << "  O  " << endl;
	cout << " /|\\" << endl;
	cout << " / \\" << endl;
	cout << "你好，我是数字人助手！" << endl;
	cout << "========== 数字人资料 ==========" << endl;
	showInfo();
	cout << "===============================" << endl;
}
void DigitalHuman::showEmotion() {
   cout << "当前表情: " << emotion << endl;
}
void DigitalHuman::changeEmotion(string newEmotion) {
    emotion = newEmotion;
}
void DigitalHuman::setInfo(string n, int a, string g, string p) {
    name = n;
	age = a;
	gender = g;
	personality = p;
}
void DigitalHuman::showInfo() {
    Person::showInfo();
	cout << "性格: " << personality
	     << " 表情: " << emotion << endl;
}
