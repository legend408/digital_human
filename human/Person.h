#pragma once
#include <string>
using namespace std;
class Person {
protected:
    string name;
	int age;
	string gender;
public:
	Person();
	Person(string n, int a, string g);
	virtual void showInfo();
};
