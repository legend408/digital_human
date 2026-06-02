#pragma once
#include <string>
using namespace std;
class MusicPlayer
{
public:
    // 显示内置歌单
	    void showSongList();
		   // 播放指定歌曲
   void playMusic(string songName);
       // 暂停音乐
	       void pauseMusic();
		       // 停止音乐
			       void stopMusic();
				   };
