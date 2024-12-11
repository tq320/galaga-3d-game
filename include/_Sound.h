#ifndef _SOUND_H
#define _SOUND_H

#include <SNDS/irrKlang.h>
#include <_Common.h>

using namespace irrklang;
class _Sound
{
    public:
        _Sound();
        virtual ~_Sound();

        ISoundEngine *engine = createIrrKlangDevice();

        void playMusic(char *);
        void playSound(char *);
        void pauseSound(char *);
        int initSounds();

    protected:

    private:
};

#endif // _SOUND_H
