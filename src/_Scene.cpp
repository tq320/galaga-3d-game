#include "_Scene.h"
#include<_lightSetup.h>
#include<_Models.h>
#include<_KbMs.h>
#include<_parallax.h>
#include<_SkyBox.h>
#include<_Skybox2.h>
#include<_Camera.h>
#include<_2DPlayer.h>
#include<_Bullets.h>
#include<_Collision.h>
#include<_ModelLoaderMD2.h>

_lightSetup *MyLight = new _lightSetup();
_Models *teaPot = new _Models();
_KbMs *KbMs = new _KbMs();
_parallax *plx = new _parallax();
_SkyBox *sky = new _SkyBox();
_Skybox2 *sky2 = new _Skybox2();
_Skybox2 *skyLvl1 = new _Skybox2();
_Skybox2 *skyLvl2 = new _Skybox2();
_Camera *cam = new _Camera();
_2DPlayer *pl = new _2DPlayer();
_Bullets b[20];
_Collision *hit = new _Collision();
_ModelLoaderMD2 *mdl3D = new _ModelLoaderMD2();

_Scene::_Scene()
{
    //ctor
    screenWidth = GetSystemMetrics(SM_CXSCREEN);
    screenHeight = GetSystemMetrics(SM_CYSCREEN);
    level = 1;
}

_Scene::~_Scene()
{
    //dtor
}

GLint _Scene::initGL()
{
    glShadeModel(GL_SMOOTH);  // for smooth render
    glClearColor(1,1,1,1);  // Background color
    glClearDepth(2.0f);  // test on Depth layer
    glEnable(GL_DEPTH_TEST);  // activate depth Test
    glDepthFunc(GL_LEQUAL);  // Depth function type
    glEnable(GL_COLOR_MATERIAL);

    MyLight->setLight(GL_LIGHT0); //setting my first light

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    cam->camInit();

    glEnable(GL_TEXTURE_2D);
    mdl3D->initModel("models/Tekk/tris.md2");
    teaPot->initModel("images/tex.jpg");
    plx->parallaxInit("images/bck.jpg");
    sky->skyBoxInit();
    sky2->skyBoxinit("images/bk.png");

    skyLvl1->skyBoxinit("images/skyst.png");
    skyLvl2->skyBoxinit("images/spacest.png");

    pl->initPlayer(6,4,"images/pl2.png");

    for (int i = 0; i < 20; i++){
       b[i].initBullet("no images");
    }


    return true;
}

GLint _Scene::drawScene()
{
    glClear(GL_COLOR_BUFFER_BIT| GL_DEPTH_BUFFER_BIT);
    glLoadIdentity(); // clearing matrices

    cam->setUpCam();

    wireFrame? glPolygonMode(GL_FRONT_AND_BACK, GL_LINE): glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glPushMatrix();
    teaPot->moveModel();
    MyLight->movingLight(GL_LIGHT0);
    teaPot->drawModel();
    glPopMatrix();



    glPushMatrix();
    glTranslatef(0,-10,1);
    glRotatef(90,1,0,0);
    glScalef(100,150,1.0);
    //plx->parallaxScroll(true,"left",0.005);
    plx->parallaxDraw(screenWidth,screenHeight);
    glPopMatrix();


    glPushMatrix();
    if (level == 1) {
        skyLvl1->skyBoxDraw();
    }
    if (level == 2) {
        skyLvl2->skyBoxDraw();
    }
    glPopMatrix();

    glPushMatrix();

    glPopMatrix();

    for (int i = 0; i < 20; i++){
        b[i].drawBullet();
        if(hit->isSphereCollision(b[i].pos,teaPot->pos,0.2,0.3,0.2)){
            if(teaPot->color.r==1){
                teaPot->color.r=0;
                teaPot->color.g=1;
                teaPot->color.b=0;
            }
            else if(teaPot->color.g==1){
                teaPot->color.r=0;
                teaPot->color.g=0;
                teaPot->color.b=1;
            }
            else if(teaPot->color.b==1){
                teaPot->color.r=1;
                teaPot->color.g=0;
                teaPot->color.b=0;
            }
        }
        b[i].bulletAction();
    }

    glPopMatrix();
    glPushMatrix();
    mdl3D->actions();
    mdl3D->Draw();
    glPopMatrix();
    glPushMatrix();

    glDisable(GL_LIGHTING);
    pl->drawPlayer();
    pl->actions();
    glEnable(GL_LIGHTING);

    glPopMatrix();

    return true;
}

GLvoid _Scene::resizeScene(GLsizei width, GLsizei height)
{
    GLfloat aspectRatio = (GLfloat)width/height;

    glViewport(0,0,width,height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45,aspectRatio,0.1,3000);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

}

GLvoid _Scene::mouseMapping(int x, int y)
{
    screenWidth = GetSystemMetrics(SM_CXSCREEN);
    screenHeight = GetSystemMetrics(SM_CYSCREEN);

    GLint viewPort[4];
    GLdouble modelViewM[16];
    GLdouble projectionM[16];
    GLfloat winX,winY,winZ;

    float scale = 60*(screenWidth/screenHeight);

    glGetDoublev(GL_MODELVIEW_MATRIX, modelViewM);
    glGetDoublev(GL_PROJECTION_MATRIX, projectionM);
    glGetIntegerv(GL_VIEWPORT, viewPort);

    winX = (GLfloat)x;
    winY = (GLfloat)(viewPort[3]-y);
    glReadPixels(x,int(winY),1,1,GL_DEPTH_COMPONENT,GL_FLOAT,&winZ);

    mouseX = (GLfloat)(x-screenWidth/2.0)/scale;
    mouseY = (GLfloat)(screenHeight/2.0-y)/scale;
    mouseZ = -100;

    /*
    // rotate camera around selected objects
    cam->des.x = mouseX;
    cam->des.y = mouseY;
    cam->des.z = mouseZ;
    */

    gluUnProject(winX,winY,winZ,modelViewM,projectionM,viewPort,&mouseX,&mouseY,&mouseZ);
}

int _Scene::winMsg (
    HWND	hWnd,			// Handle For This Window
    UINT	uMsg,			// Message For This Window
    WPARAM wParam,		// Additional Message Information
    LPARAM lParam)
{
    KbMs->wParam = wParam;
    switch(uMsg)
    {
    KbMs->wParam = wParam;
    case WM_KEYDOWN:
        //KbMs->keyPress(teaPot);
        KbMs->moveBck(plx,0.0005);
        //KbMs->keyPress(sky);
        //KbMs->keyPress(sky2);
        KbMs->keyPress(cam);
        KbMs->keyPress(pl);
        KbMs->keyPress(mdl3D);
        break;

    case WM_KEYUP:
        KbMs->keyUp();
        KbMs->keyUp(pl);
        KbMs->keyUp(mdl3D);
        break;

    case WM_MOUSEWHEEL:
        KbMs->MouseWheel(teaPot,(double)GET_WHEEL_DELTA_WPARAM(wParam));
        break;

    case WM_MOUSEMOVE:
        KbMs->mouseMove(teaPot, LOWORD(lParam), HIWORD(lParam));
        //KbMs->mouseMove(cam, LOWORD(lParam), HIWORD(lParam));
        break;

    case WM_LBUTTONDOWN:
        //KbMs->mouseEventDown(teaPot, LOWORD(lParam), HIWORD(lParam));

        mouseMapping(LOWORD(lParam), HIWORD(lParam));
        KbMs->mouseEventDown(teaPot,mouseX,mouseY);


        mouseClicks=(mouseClicks+1) % 20;
        b[mouseClicks].src.x = pl->plPos.x;
        b[mouseClicks].src.y = pl->plPos.y;
        b[mouseClicks].src.z = pl->plPos.z;

        b[mouseClicks].des.x = mouseX;
        b[mouseClicks].des.y = mouseY;
        b[mouseClicks].des.z = mouseZ;

        b[mouseClicks].t = 0;
        b[mouseClicks].actionTrigger=b[mouseClicks].SHOOT;
        b[mouseClicks].live = true;
        mouseClicks++;

        /*
        // rotate camera around selected objects
        cam->des.x = mouseX;
        cam->des.y = mouseY;
        cam->des.z = mouseZ;
        */
        break;


        // ToDO
        // case for right button

    case WM_RBUTTONDOWN:
        KbMs->mouseEventDown(teaPot, LOWORD(lParam), HIWORD(lParam));
        break;


    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
         KbMs->MouseEventUp();
    }
}




