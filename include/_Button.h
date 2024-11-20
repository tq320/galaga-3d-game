#ifndef _BUTTON_H
#define _BUTTON_H

#include<_Common.h>
#include<_TextureLoader.h>
#include<_Collision.h>

class _Button
{
    public:
        _Button();
        virtual ~_Button();

        vec3 vertex[4];
        vec3 btnPos;

        float xMin, xMax, yMin, yMax;

        bool pressed;
        bool hovered;

        enum {RESUME, NEWGAME, HELP, CREDITS, EXIT, BACK};
        int btnID;

        _TextureLoader *btnTex = new _TextureLoader();

        void buttonInit(char *, int, float, float, float);
        void drawButton();

    protected:

    private:
};

#endif // _BUTTON_H
