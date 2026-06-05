#pragma once
#include <string>
#include <vector>
using namespace std;

// 轻量 JSON 工具 —— 零外部依赖，专为本项目 DeepSeek API 交互设计
// 不引入第三方库，避免安全审计问题

namespace json_utils {

// JSON 字符串转义（处理 " \ / \b \f \n \r \t 和控制字符）
inline string escape(const string& s) {
	string out;
	out.reserve(s.size() + 16);
	for (unsigned char c : s) {
		switch (c) {
			case '"':  out += "\\\""; break;
			case '\\': out += "\\\\"; break;
			case '\b': out += "\\b";  break;
			case '\f': out += "\\f";  break;
			case '\n': out += "\\n";  break;
			case '\r': out += "\\r";  break;
			case '\t': out += "\\t";  break;
			default:
				if (c < 0x20) {
					char buf[8];
					snprintf(buf, sizeof(buf), "\\u%04x", c);
					out += buf;
				} else {
					out += c;
				}
				break;
		}
	}
	return out;
}

// 构建 DeepSeek API 请求 JSON
// {"model":"deepseek-chat","messages":[{"role":"user","content":"..."}]}
inline string buildChatRequest(const string& model, const string& content) {
	return "{\"model\":\"" + model + "\",\"messages\":[{\"role\":\"user\",\"content\":\"" + escape(content) + "\"}]}";
}

// 从 DeepSeek API 响应 JSON 中提取 assistant 回复内容
// 解析路径: choices[0].message.content
// 成功后返回纯文本内容，失败返回空字符串
inline string extractContent(const string& json) {
	// 用状态机遍历 JSON，找到 choices → message → content 路径
	enum State { ROOT, IN_CHOICES, IN_MESSAGE, IN_CONTENT };
	State state = ROOT;
	int braceDepth = 0;
	int arrayDepth = 0;

	// 先定位到 "choices" 数组
	size_t pos = 0;

	// Step 1: 找到 "choices"
	{
		const string key = "\"choices\"";
		size_t k = json.find(key);
		if (k == string::npos) return "";
		// 跳过 "choices":
		k += key.length();
		// 跳过空白和 :
		while (k < json.length() && (json[k] == ' ' || json[k] == ':' || json[k] == '\t' || json[k] == '\n' || json[k] == '\r')) k++;
		// 应该指向 [
		if (k >= json.length() || json[k] != '[') return "";
		pos = k + 1; // 进入数组
	}

	// Step 2: 在 choices[0] 中找到 "message"
	{
		const string key = "\"message\"";
		size_t k = json.find(key, pos);
		if (k == string::npos) return "";
		k += key.length();
		while (k < json.length() && (json[k] == ' ' || json[k] == ':' || json[k] == '\t' || json[k] == '\n' || json[k] == '\r')) k++;
		if (k >= json.length() || json[k] != '{') return "";
		pos = k + 1;
	}

	// Step 3: 在 message 对象中找到 "content"
	{
		const string key = "\"content\"";
		size_t k = json.find(key, pos);
		if (k == string::npos) return "";
		k += key.length();
		while (k < json.length() && (json[k] == ' ' || json[k] == ':' || json[k] == '\t' || json[k] == '\n' || json[k] == '\r')) k++;
		if (k >= json.length() || json[k] != '"') return "";
		pos = k + 1; // 指向 content 值字符串的第一个字符
	}

	// Step 4: 读取字符串值（处理转义）
	string content;
	bool escaping = false;
	for (size_t i = pos; i < json.length(); i++) {
		char c = json[i];
		if (escaping) {
			switch (c) {
				case '"':  content += '"';  break;
				case '\\': content += '\\'; break;
				case '/':  content += '/';  break;
				case 'b':  content += '\b'; break;
				case 'f':  content += '\f'; break;
				case 'n':  content += '\n'; break;
				case 'r':  content += '\r'; break;
				case 't':  content += '\t'; break;
				case 'u': {
					// Unicode 转义 \uXXXX — 简单处理：直接保留
					content += "\\u";
					break;
				}
				default: content += c; break;
			}
			escaping = false;
		} else if (c == '\\') {
			escaping = true;
		} else if (c == '"') {
			break; // 字符串结束
		} else {
			content += c;
		}
	}
	return content;
}

// 检查 API 返回是否包含错误
inline bool hasError(const string& json) {
	return json.find("\"error\"") != string::npos;
}

} // namespace json_utils
