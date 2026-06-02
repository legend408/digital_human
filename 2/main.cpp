#include <iostream>
#include "DigitalHuman.h"
using namespace std;
int main() {
    DigitalHuman dh;
	dh.setInfo("小智", 18, "男", "活泼");
	dh.showAvatar();
	dh.showInfo();
	dh.showEmotion();
	dh.changeEmotion("微笑");
	dh.showEmotion();
	return 0;
}
