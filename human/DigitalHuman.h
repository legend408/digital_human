#pragma once
#include "Person.h"
#include <string>
using namespace std;
class DigitalHuman : public Person {
private:
    string personality;
	string emotion;
public:
	DigitalHuman();
	void showAvatar();
	void showEmotion();
	void changeEmotion(string newEmotion);
	void setInfo(string n, int a, string g, string p);
	void showInfo() override;
};
