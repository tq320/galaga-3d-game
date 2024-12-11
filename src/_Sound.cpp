#include "_Sound.h"

_Sound::_Sound()
{
    //ctor
}

_Sound::~_Sound()
{
    //dtor
    engine->drop();
}

void _Sound::playMusic(char* file)
{
    engine->play2D(file,true);
}

void _Sound::playSound(char* file)
{
    //if(!engine->isCurrentlyPlaying(file)){
        engine->play2D(file, false, false);
    //}
}

void _Sound::pauseSound(char* file)
{
    //engine->play2D(file, true, false);
    engine->stopAllSounds();

}

int _Sound::initSounds()
{
    if(!engine){
        cout << "ERROR: *** The Sound Engine Could Not Start" << endl;
        return 0; // fix in case if you want to play without music
    }
    return 1;
}

