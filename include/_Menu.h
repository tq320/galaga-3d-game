#ifndef _MENU_H
#define _MENU_H


#include<_Common.h>
#include<_TextureLoader.h>

class _Menu
{
    public:
        _Menu();
        virtual ~_Menu();

        _TextureLoader *menuTex = new _TextureLoader();
        float xMin, xMax, yMin, yMax;
        bool endGame;

        enum{LANDING, MENU, HELP, CREDITS, POPUP, PLAYING, CONFIRMATION, VICTORY, DEFEAT};
        int currentPage;
        int previousPage;

        void menuInit(char *, int);
        void menuDraw(float, float);


    protected:

    private:
};

#endif // _MENU_H
