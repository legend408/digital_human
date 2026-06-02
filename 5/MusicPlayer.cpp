#include "MusicPlayer.h"
#include <iostream>
using namespace std;
void MusicPlayer::showSongList()
{
    cout << "\n【歌单】：烟火里的尘埃、齐天、微光、国王与乞丐、好想爱这个世界啊、小镇里的花、花落时相遇\n" << endl;
	}
	void MusicPlayer::playMusic(string songName)
	{
	    cout << "==================== 音乐播放 ====================" << endl;
		    cout << "正在加载音频资源..." << endl;
			    cout << "正在播放【" << songName << "】，聆听愉快~" << endl;
				    cout << "==================================================" << endl;
					}
					void MusicPlayer::pauseMusic()
					{
					    cout << "\n? 音乐已暂停" << endl;
						}
						void MusicPlayer::stopMusic()
						{
						    cout << "\n? 音乐已停止播放" << endl;
}

