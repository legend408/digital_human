#include "MusicPlayer.h"
#include <iostream>
#include <vector>
#include <map>
#include <cstdlib>
#include <ctime>
using namespace std;
static map<string, vector<string> > menu;
static vector<string> recommendPool;
void initMenu()
{
    if (!menu.empty()) {
        return;
    }

    vector<string> study;
	study.push_back("卡农");
	study.push_back("月光边境");
	menu["学习模式歌单"] = study;
	vector<string> relax;
	relax.push_back("烟火里的尘埃");
	relax.push_back("齐天");
	relax.push_back("微光");
	menu["放松模式歌单"] = relax;
	vector<string> sport;
	sport.push_back("逆战");
	sport.push_back("永不熄灭的火焰");
	menu["运动模式歌单"] = sport;
	recommendPool.push_back("晴天");
	recommendPool.push_back("小镇里的花");
	recommendPool.push_back("不将就");
}
void MusicPlayer::showSongList()
{
    initMenu();
	cout << "\n=====全部分类歌单=====\n";
	for(map<string,vector<string> >::iterator it = menu.begin(); it != menu.end(); ++it)
{
    cout << "【" << it->first << "】：";
	for(int i=0; i<it->second.size(); i++)
{
	cout << it->second[i] << " ";
}
    cout << endl;
}
}
void MusicPlayer::playMusic(string songName)
{
    initMenu();
	bool findFlag = false;
	for(map<string,vector<string> >::iterator it = menu.begin(); it != menu.end(); ++it)
{
	for(int i=0; i<it->second.size(); i++)
{
	if(it->second[i] == songName)
{
    findFlag = true;
	break;
}
}
    if(findFlag) break;
}
    if(findFlag)
{
    cout << "================= 音乐播放 ===================" << endl;
	cout << "正在加载音频资源..." << endl;
    cout << "正在播放【" << songName << "】，聆听愉快~" << endl;
	cout << "==============================================" << endl;
    currentSong = songName;
    isPlaying = true;
    isPaused = false;
}
    else
{
    cout << "暂未收录，但可以为你推荐：";
    srand((unsigned)time(NULL));
	int r = rand()%recommendPool.size();
	cout << recommendPool[r] << endl;
}
}
void MusicPlayer::pauseMusic()
{
    if (!isPlaying) {
        cout << "\n当前没有正在播放的音乐" << endl;
    }
    else if (isPaused) {
        isPaused = false;
        cout << "\n音乐已恢复播放：【" << currentSong << "】" << endl;
    }
    else {
        isPaused = true;
        cout << "\n音乐已暂停：【" << currentSong << "】" << endl;
    }
}
void MusicPlayer::stopMusic()
{
    if (!isPlaying) {
        cout << "\n当前没有正在播放的音乐" << endl;
        return;
    }

    cout << "\n音乐已停止播放：【" << currentSong << "】" << endl;
    currentSong.clear();
    isPlaying = false;
    isPaused = false;
}












