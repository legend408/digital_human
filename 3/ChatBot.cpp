#include "ChatBot.h"
const int ChatBot::MAX_HISTORY = 5;
ChatBot::ChatBot(){

  knowledgeBase["你好"] = "你好，我是数字人助手！";    
  knowledgeBase["学习"] = "学习要每天坚持哦~";    
  knowledgeBase["天气"] = "请使用天气查询功能获取天气。";   
  knowledgeBase["再见"] = "拜拜，期待下次聊天！";}
  string ChatBot::getReply(string question){
  
  string ans = matchKeyword(question);  
  saveToHistory(question, ans);    
return ans;}

void ChatBot::addKnowledge(string keyword, string answer){
knowledgeBase[keyword] = answer;}
void ChatBot::clearHistory(){
chatHistory.clear();}
string ChatBot::matchKeyword(string question){
for (auto& item : knowledgeBase){  
if (question.find(item.first) != string::npos){       
return item.second;}    
}  
return "我还在学习中，暂时不会回答这个问题。";}
void ChatBot::saveToHistory(string q, string a){    
chatHistory.push_back(make_pair(q, a));    
if (chatHistory.size() > MAX_HISTORY){       
chatHistory.pop_front();}
}


