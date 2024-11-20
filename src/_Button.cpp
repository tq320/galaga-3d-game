#include "_Button.h"

_Button::_Button()
{
    //ctor
    vertex[0].x = -0.5; vertex[0].y =  0.1, vertex[0].z = -1.0;
    vertex[1].x =  0.5; vertex[1].y =  0.1, vertex[1].z = -1.0;
    vertex[2].x =  0.5; vertex[2].y = -0.1, vertex[2].z = -1.0;
    vertex[3].x = -0.5; vertex[3].y = -0.1, vertex[3].z = -1.0;

    xMin = yMin = 0.0;
    xMax = yMax = 1.0;

    btnPos.x =  0.0;
    btnPos.y =  0.0;
    btnPos.z = -2.0;

    pressed = false;
    hovered = false;
}

_Button::~_Button()
{
    //dtor
}

void _Button::buttonInit(char* fileName, int id, float xPos, float yPos, float zPos)
{
    btnTex->loadTexture(fileName);
    btnID = id;

    btnPos.x = xPos;
    btnPos.y = yPos;
    btnPos.z = zPos;
}

void _Button::drawButton()
{
    glColor3f(1.0,1.0,1.0);
    btnTex->bindTexture();

    if(hovered) {
        glColor3f(0.7, 0.7, 0.7);
        if(pressed){
            glColor3f(1.0, 1.0, 1.0);
        }
    }
    else{
        glColor3f(0.5, 0.5, 0.5);
    }

    glTranslatef(btnPos.x, btnPos.y, btnPos.z);

    glDisable(GL_LIGHTING);

    glBegin(GL_POLYGON);
        //*
        //Top left vertex
        glTexCoord2f(xMin, yMin);
        glVertex3f(vertex[0].x, vertex[0].y, vertex[0].z);

        //Top Right vertex
        glTexCoord2f(xMax, yMin);
        glVertex3f(vertex[1].x, vertex[1].y, vertex[1].z);

        //Bottom Right vertex
        glTexCoord2f(xMax, yMax);
        glVertex3f(vertex[2].x, vertex[2].y, vertex[2].z);

        //Bottom left vertex
        glTexCoord2f(xMin, yMax);
        glVertex3f(vertex[3].x, vertex[3].y, vertex[3].z);
        //*/
    glEnd();

    glEnable(GL_LIGHTING);
}
