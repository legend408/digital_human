#pragma once
#include <string>
using namespace std;
class MusicPlayer
{
private:
    string currentSong;
    bool isPlaying = false;
    bool isPaused = false;
public:
    void showSongList();
    void playMusic(string songName);
    void pauseMusic();
    void stopMusic();
};
