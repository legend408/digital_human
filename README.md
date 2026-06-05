# 数字人助手模拟系统

基于 C++17 面向对象编程的桌面端数字人助手模拟系统，集成 DeepSeek 大模型，支持自然语言对话、语音命令模拟、天气查询、音乐播放、计算器等功能。

## 功能概览

| 功能 | 说明 |
|------|------|
| 🧑 数字人形象 | 查看/修改数字人的姓名、年龄、性别、性格、表情 |
| 💬 智能聊天 | 接入 DeepSeek API，SSE 流式逐字打印，真正的 AI 自然语言对话 |
| 🎤 模拟语音识别 | 输入文本模拟语音命令，自动识别命令类型 |
| 🛠 功能命令中心 | 天气查询 / 音乐播放 / 计算器 |
| 📝 聊天记录 | 自动保存、查看、清空聊天记录 |

## 项目结构

```
digital_human/
├── 1/                      # 程序入口 + 系统控制器
│   ├── main.cpp
│   ├── SystemController.h
│   └── SystemController.cpp
├── 2/                      # 数字人形象模块（Person → DigitalHuman 继承）
│   ├── Person.h / .cpp
│   └── DigitalHuman.h / .cpp
├── 3.1/                    # 智能聊天模块（关键词匹配 + DeepSeek API）
│   ├── ChatBot.h / .cpp
│   ├── SystemController.h / .cpp    # 3.1 独立测试用
│   └── main.cpp                    # 3.1 独立测试用
├── 4.1/                    # 模拟语音识别模块
│   ├── CommandRecognizer.h / .cpp
│   └── main.cpp
├── 5.1/                    # 功能命令中心
│   ├── WeatherService.h / .cpp     # 天气查询
│   ├── MusicPlayer.h / .cpp        # 音乐播放
│   ├── Calculator.h / .cpp         # 计算器
│   └── main.cpp
├── 6/                      # 聊天记录管理
│   ├── FileManager.h / .cpp
├── CMakeLists.txt          # CMake 构建配置
├── api_key.txt             # DeepSeek API Key（需自行填写）
├── chat_record.txt         # 聊天记录存储文件
└── README.md
```

## 类继承关系

```
Person (基类)
  └── DigitalHuman (派生类：增加性格、表情)

独立模块（组合到 SystemController）:
  ├── ChatBot           # 聊天引擎
  ├── CommandRecognizer # 语音识别
  ├── WeatherService    # 天气服务
  ├── MusicPlayer       # 音乐播放器
  ├── Calculator        # 计算器
  └── FileManager       # 文件管理
```

## 数据流

```
用户输入(cin) → SystemController.run()
                    │
        ┌───────────┼───────────┬───────────┬──────────┐
        ▼           ▼           ▼           ▼          ▼
   DigitalHuman  ChatBot  CommandRec  Weather/Music  FileMgr
                                    /Calculator
```

## 快速开始

### 环境要求

- **编译器**：支持 C++17（MinGW GCC 8.1+ / MSVC 2019+）
- **网络**：聊天功能接入 AI 需要联网（调用 DeepSeek API）
- **系统**：Windows（`_popen` + `curl.exe`）

### 编译

**方式一：g++ 直接编译**

```powershell
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 `
    "1/main.cpp" "1/SystemController.cpp" `
    "2/Person.cpp" "2/DigitalHuman.cpp" `
    "3.1/ChatBot.cpp" `
    "4.1/CommandRecognizer.cpp" `
    "5.1/WeatherService.cpp" "5.1/MusicPlayer.cpp" "5.1/Calculator.cpp" `
    "6/FileManager.cpp" `
    -I "1" -I "2" -I "3.1" -I "4.1" -I "5.1" -I "6" `
    -o digital_human_assistant.exe
```

**方式二：CMake（需安装 CMake）**

```powershell
mkdir build; cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
```

### 配置 DeepSeek API（可选）

1. 前往 [DeepSeek 开放平台](https://platform.deepseek.com/api_keys) 获取 API Key
2. 编辑项目根目录下的 `api_key.txt`，填入你的密钥：

```
sk-xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
```

> **💡 提示**：不配置 API Key 也可以正常运行，聊天会使用内置的本地关键词词库作为兜底。

### 运行

```powershell
.\digital_human_assistant.exe
```

## 使用说明

```
====== 模拟数字人 ======
1. 查看数字人形象      → 显示 ASCII 形象 + 个人信息
2. 修改数字人信息      → 修改姓名/年龄/性别/性格
3. 文字聊天            → AI 对话（输入 q 退出）
4. 模拟语音识别        → 文本模拟语音命令（输入 q 退出）
5. 功能命令中心        → 天气查询 / 音乐播放 / 计算器
6. 查看聊天记录        → 显示历史对话
7. 清空聊天记录        → 清除历史对话
8. 系统说明            → 开发者信息
9. 修改数字人表情      → 更改当前表情
0. 退出系统
```

## 支持的命令

### 语音识别命令

音乐、天气、计算、笑话、学习、闹钟、日历、备忘录、翻译、查看记录、清空记录、退出、帮助、设置

### 功能命令中心

- **音乐** → 查看歌单 / 点播歌曲 / 暂停 / 停止
- **天气** → 查询 北京/上海/广州/深圳/成都/杭州
- **计算器** → 四则运算 + 取模（如 `5 + 3`、`10/2`、`5%2`）

## 技术栈

| 技术 | 说明 |
|------|------|
| 语言 | C++17 |
| 构建 | CMake 3.20+ / g++ 命令行 |
| AI 接口 | DeepSeek Chat API（OpenAI 兼容格式，SSE 流式传输） |
| HTTP 调用 | Windows 系统自带 `curl.exe` + `_popen()`（`-N` 无缓冲） |
| 数据存储 | 纯文本文件（`chat_record.txt`） |

## 开发成员

| 模块 | 成员 |
|------|------|
| 程序菜单入口 | 梁家瑞 |
| 数字人形象信息 | 公梓豪 |
| 文字聊天 | 李宗泽 |
| 模拟语音识别 | 张峰源 |
| 功能命令中心 | 杜令伟 |
| 聊天记录保存 | 翁绍成 |

## License

本项目为课程设计作品，仅供学习交流使用。
