#include "_Menu.h"

_Menu::_Menu()
{
    //ctor
    endGame = false;

    xMin = yMin = 0.0;
    xMax = yMax = 1.0;
}

_Menu::~_Menu()
{
    //dtor
}

void _Menu::menuInit(char* fileName, int page)
{
    menuTex->loadTexture(fileName);
    currentPage = page;
    /*
    switch(page)
    {
    case LANDING:

        break;
    case MENU:
        break;
    case HELP:
        break;
    case CREDITS:
        break;
    case POPUP:
        break;
    case PLAYING:
        break;
    case CONFIRMATION:
        break;
    }
    */
}

void _Menu::menuDraw(float width, float height)
{
    //if(menuActive){
        glColor3f(1.0,1.0,1.0);
        menuTex->bindTexture();

        glDisable(GL_LIGHTING);

        glBegin(GL_POLYGON);

           //Top left vertex
            glTexCoord2f(xMin,yMin);
            glVertex3f(-width/height,1.0,-3.0);

            //Top Right vertex
            glTexCoord2f(xMax,yMin);
            glVertex3f(width/height,1.0,-3.0);

            //Bottom Right vertex
            glTexCoord2f(xMax,yMax);
            glVertex3f(width/height,-1.0,-3.0);

            //Bottom left vertex
            glTexCoord2f(xMin,yMax);
            glVertex3f(-width/height,-1.0,-3.0);


        glEnd();

        glEnable(GL_LIGHTING);
    //}

}
