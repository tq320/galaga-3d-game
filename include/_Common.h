#ifndef _COMMON_H
#define _COMMON_H

#include <string.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <iostream>
#include <windows.h>	// Header File For Windows
#include <gl/gl.h>
#include <time.h>
#include <cmath>

#define PI 3.14159265

typedef struct{
    float x;
    float y;
}vec2;

typedef struct{
    float x;
    float y;
    float z;
}vec3;

typedef struct{
    float x;
    float y;
    float z;
    float w;
}vec4;

typedef struct{
    float r;
    float g;
    float b;
}col3;


using namespace std;

#endif // _COMMON_H
