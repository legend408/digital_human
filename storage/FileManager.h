#pragma once
#include <string>

using namespace std;

class FileManager {
public:
    // 保存聊天记录
    void saveRecord(string user, string bot);
    // 显示所有聊天记录
    void showRecord();
    // 清空聊天记录
    void clearRecord();
};