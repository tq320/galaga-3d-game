#ifndef _SCENE_H
#define _SCENE_H

#include<_Common.h>

class _Scene
{
    public:
        _Scene();
        virtual ~_Scene();
        GLint initGL();          // initializing the scene
        GLint drawScene();       //Render scene
        GLvoid resizeScene(GLsizei,GLsizei);// address window resize
        GLvoid mouseMapping(int, int);
        void changeTextures(char*,char*,char*);
        void resetLevel();
        void resetGame();       //Resetting Game;
        void addObstacles(int, char*);
        float time;
        int numOfObs;
        int hitCount;
        int level;

        string hp = "HEALTH: ";
        string lv = "LEVEL: ";
        string tm = "TIME: ";

        int winMsg(HWND,UINT,WPARAM,LPARAM);
        WPARAM wParam;

        bool wireFrame = false;
        bool kill = false;
        bool start = false;

      float  screenWidth, screenHeight;

      GLdouble mouseX;
      GLdouble mouseY;
      GLdouble mouseZ;
      vec3 mousePos;
      int mouseClicks =0;
    protected:

    private:
};

#endif // _SCENE_H
