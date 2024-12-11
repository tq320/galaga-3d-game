#ifndef _OBSTACLE_H
#define _OBSTACLE_H

#include "_Common.h"
#include "_Timer.h"
#include "_TextureLoader.h"
#include <_Menu.h>

class _Obstacle
{
    public:
        _Obstacle();
        _Obstacle(float, float, float, float, float);
        virtual ~_Obstacle();

        _Timer *myTime = new _Timer();
        _TextureLoader *myTex = new _TextureLoader();
        int hitCount;
        float rotateX = 0;
        bool playerCollision;

        vec3 pos;

        void initOb(int i, char*);
        void drawOb(_Menu*);
        void scrollOb(bool,float);
        void collided();
        float speed;


    protected:

    private:
};

#endif // _OBSTACLE_H
