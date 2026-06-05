#include "FileManager.h"
#include <fstream>
#include <iostream>

using namespace std;

void FileManager::saveRecord(string user, string bot) {
    // 使用 ios::app 模式追加写入文件，避免覆盖之前的记录
    ofstream fout("chat_record.txt", ios::app);
    if (fout.is_open()) {
        fout << "用户: " << user << endl;
        fout << "数字人: " << bot << endl;
        fout << "------------------------" << endl;
        fout.close();
    } else {
        cout << "系统提示: 无法打开文件保存聊天记录！" << endl;
    }
}

void FileManager::showRecord() {
    ifstream fin("chat_record.txt");
    string line;
    
    if (fin.is_open()) {
        cout << "\n====== 历史聊天记录 ======\n";
        bool hasContent = false;
        
        // 逐行读取并输出
        while (getline(fin, line)) {
            cout << line << endl;
            hasContent = true;
        }
        
        if (!hasContent) {
            cout << "（暂无聊天记录）" << endl;
        }
        cout << "==========================\n";
        fin.close();
    } else {
        // 如果文件不存在或无法打开
        cout << "系统提示: 暂无聊天记录或无法读取文件。\n";
    }
}

void FileManager::clearRecord() {
    // 使用 ios::trunc 模式打开文件，直接清空文件内容
    ofstream fout("chat_record.txt", ios::trunc);
    if (fout.is_open()) {
        cout << "系统提示: 聊天记录已成功清空！\n";
        fout.close();
    } else {
        cout << "系统提示: 无法清空聊天记录文件！\n";
    }
}