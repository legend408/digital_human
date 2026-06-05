#include "Person.h"
#include <iostream>
using namespace std;
Person::Person() {
    name = "未知";
	age = 0;
	gender = "未知";
}
Person::Person(string n, int a, string g) {
    name = n;
	age = a;
	gender = g;
}
void Person::showInfo() {
    cout << "姓名: " << name
	     << " 年龄: " << age          
		 << " 性别: " << gender << endl;
}
