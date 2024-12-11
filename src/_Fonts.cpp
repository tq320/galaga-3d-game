#include "_Fonts.h"

_Fonts::_Fonts()
{
    //ctor
}

_Fonts::~_Fonts()
{
    //dtor
}

void _Fonts::printString(const char* str)
{
    glPushAttrib(GL_LIST_BIT);
    glListBase(fontOffSet);
    glCallLists((GLsizei)strlen(str), GL_UNSIGNED_BYTE, (GLubyte*)str);

}

void _Fonts::makeRasterFont()
{
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    fontOffSet = glGenLists(128);

    for(int i = 0, j = 'A'; i < 26; i++, j++){
        glNewList(fontOffSet+j, GL_COMPILE);
        glBitmap(8,13,0.0,2.0, 10.0, 0.0,letters[i]);
        glEndList();
    }
        glNewList(fontOffSet + ' ', GL_COMPILE);
        glBitmap(8,13,0.0,2.0, 10.0, 0.0,space);
        glEndList();

}

void _Fonts::GlutFonts(float x, float y, void *font, const char* str)
{
    const char *c;
    glRasterPos3f(x, y, -5);
    for(c = str; *c != '\0'; c++){
        glutBitmapCharacter(font, *c);
    }

}
