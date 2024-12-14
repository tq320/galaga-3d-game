#include "_Scene.h"
#include<_lightSetup.h>
#include<_kbMs.h>
#include <_parallax.h>
#include<_SkyBox.h>
#include<_Skybox2.h>

#include<_Menu.h>
#include<_Button.h>
#include<_Collision.h>
#include<_Fonts.h>

#include<_ModelLoaderMD2.h>
#include<_Obstacle.h>
#include<_Camera.h>
#include<_Timer.h>
#include<_Bullets.h>
#include<_Sound.h>
#include<_Particles.h>

int count = 0;
_lightSetup *myLight = new _lightSetup();
_KbMs *KbMs = new _KbMs();
_parallax *plx = new _parallax();
_SkyBox *sky = new _SkyBox();
_Skybox2 *sky2 = new _Skybox2();
_ModelLoaderMD2 *mdl3D = new _ModelLoaderMD2();

_Menu *menuPage = new _Menu();

_Button *newGameBtn = new _Button();
_Button *helpBtn = new _Button();
_Button *creditsBtn = new _Button();
_Button *exitBtn = new _Button();
_Button *resumeBtn = new _Button();
_Button *backBtn = new _Button();

_Collision *hit = new _Collision();
_Obstacle obs[20];
_Camera *cam = new _Camera();
_Timer *sceneTime = new _Timer();
_Timer *particleTime = new _Timer();
_Sound *snds = new _Sound();
_Particles *p = new _Particles();

_Bullets b[20];
_Fonts *ft = new _Fonts();

float zExplodPos = 0;
float xExplodPos = 0;
float yExplodPos = 0;
bool explosion = false;
bool firstExplosion = false;



_Scene::_Scene()
{
    //ctor
    screenWidth = GetSystemMetrics(SM_CXSCREEN);
    screenHeight= GetSystemMetrics(SM_CYSCREEN);
    hitCount = 0;
    numOfObs = 10;
    level = 1;
}

_Scene::~_Scene()
{
    //dtor
}
GLint _Scene::initGL()
{
    glShadeModel(GL_SMOOTH);  // for smooth render
    glClearColor(1,1,1,0);    // Background Color
    glClearDepth(2.0f);       // test on Depth layer
    glEnable(GL_DEPTH_TEST);  // Activate depth Test
    glDepthFunc(GL_LEQUAL);   // Depth function type
    glEnable(GL_COLOR_MATERIAL);
    myLight->setLight(GL_LIGHT0); // seting my first light

     glEnable(GL_BLEND);
     glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

     glEnable(GL_TEXTURE_2D);  //enable textures

     cam->camInit();

     plx->parallaxInit("images/dots.png");
     sky->skyBoxInit();
     sky2->skyBoxinit("images/asteroidst.png");
     mdl3D->initModel("models/UFO/tris.md2");


    //Initializing landing menu page
    menuPage->menuInit("images/landingPage.png", menuPage->LANDING);

    //Initializing button textures, ids, and position
    resumeBtn->buttonInit("images/MenuButtonResume.png", resumeBtn->RESUME, 0.0, 0.75, -2.0);
    newGameBtn->buttonInit("images/MenuButtonNewGame.png", newGameBtn->NEWGAME, 0.0, 0.75, -2.0);
    helpBtn->buttonInit("images/MenuButtonHelp.png", helpBtn->HELP, 0.0, 0.25, -2.0);
    creditsBtn->buttonInit("images/MenuButtonCredits.png", creditsBtn->CREDITS, 0.0, -0.25, -2.0);
    exitBtn->buttonInit("images/MenuButtonExitE.png", exitBtn->EXIT, 0.0, -0.75, -2.0);
    backBtn->buttonInit("images/MenuButtonBack2.png", backBtn->BACK, -1.5, 1.1, -2.0);


    // initialize obstacles
    for (int i = 0; i < numOfObs; i++)
    {
        obs[i].initOb(i, "images/asteroid.jfif");
        obs[i].speed = 2;
    }

    //Initializing Fonts
    ft->makeRasterFont();

    snds->initSounds();
    snds->playMusic("sounds/spacetheme.mp3");

    p->initParticles(0,0,1000,"images/explosion.jpg");

    return true;
}

GLint _Scene::drawScene()
{
    glClear(GL_COLOR_BUFFER_BIT| GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();   // clearing matrices

    wireFrame?glPolygonMode(GL_FRONT_AND_BACK, GL_LINE):glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    menuPage->endGame?kill=true:kill=false;

    //This section will draw the game when game is paused
    //*
    if(menuPage->currentPage == menuPage->POPUP){
        glPushMatrix();
            cam->setUpCam();  // set up camera transformations(gluLookAt)

            glPushMatrix();

            // reposition parallax and rotate to appear as road
            glTranslatef(0, -10, 0);
            glRotatef(90.5, 1, 0, 0);
            glRotatef(90, 0, 0, 1);
            glScalef(60, 15, 1.0);

            // apply parallax to scroll towards player and draw parallax
            //plx->parallaxScroll(false, "left", 0.05);
            plx->parallaxDraw(screenWidth, screenHeight);
            glPopMatrix();  // End parallax transformations

            // draw skybox
            glPushMatrix();
            sky2->skyBoxDraw();
            glPopMatrix();

            // draw/load 3D Model
            glPushMatrix();
            mdl3D->Draw(menuPage);
            glPopMatrix();

            for (int i = 0; i < 20; i++){
                b[i].drawBullet();
            }

            // draw obstacles
            for (int i = 0; i < numOfObs; i++) {
                glPushMatrix();
                obs[i].drawOb(menuPage);   // draw obstacle in random position
                glPopMatrix();
            }

            // show particles if there is explosion
                glPushMatrix();
                //p->generateParticles(xExplodPos,yExplodPos,zExplodPos);
                p->drawParticles();
                //p->updateParticles();
                glPopMatrix();

        glPopMatrix();
    }
    //*/

    // Drawing the Menu Pages
    if(menuPage->currentPage != menuPage->PLAYING){
        glPushMatrix();
            if(menuPage->currentPage == menuPage->POPUP){
                //Moves and scales down Pause/popup menu that appears in-game
                glTranslatef(0.0,0.3, 0.0);
                glScalef(0.7,0.7,1.1);
            }
            else{
                //Default scale of menus
                glScalef(1.3, 1.3, 1.0);
            }
            menuPage->menuDraw(screenWidth, screenHeight);
        glPopMatrix();

        // Drawing the Buttons if you are not playing and you are in the Menu Page the game will be paused
        glPushMatrix();
            if(menuPage->currentPage != menuPage->PLAYING &&
               (menuPage->currentPage == menuPage->MENU ||
                menuPage->currentPage == menuPage->POPUP)){
                //New Game or Resume Button
                glPushMatrix();
                    if(menuPage->currentPage == menuPage->MENU){
                        hit->isRadialCollision(newGameBtn->btnPos, mousePos, 0.01, 0.01, 0.1)?
                        newGameBtn->hovered=true:newGameBtn->hovered=false;
                        newGameBtn->drawButton();
                    }
                    else{
                        hit->isRadialCollision(resumeBtn->btnPos, mousePos, 0.01, 0.01, 0.1)?
                        resumeBtn->hovered=true:resumeBtn->hovered = false;
                        resumeBtn->drawButton();
                    }
                glPopMatrix();
                //Help Button
                glPushMatrix();
                        hit->isRadialCollision(helpBtn->btnPos, mousePos, 0.01, 0.01, 0.1)?
                        helpBtn->hovered=true:helpBtn->hovered=false;
                        helpBtn->drawButton();
                glPopMatrix();
                //Credit Button
                glPushMatrix();
                    if(menuPage->currentPage != menuPage->POPUP){
                        hit->isRadialCollision(creditsBtn->btnPos, mousePos, 0.01, 0.01, 0.1)?
                        creditsBtn->hovered=true:creditsBtn->hovered=false;
                        creditsBtn->drawButton();
                    }
                glPopMatrix();
                //Exit Button
                glPushMatrix();
                    hit->isRadialCollision(exitBtn->btnPos, mousePos, 0.01, 0.01, 0.1)?
                    exitBtn->hovered=true:exitBtn->hovered=false;
                    exitBtn->drawButton();
                glPopMatrix();
                //Back arrow button
                glPushMatrix();
                    if(menuPage->currentPage != menuPage->MENU && menuPage->currentPage != menuPage->VICTORY){                //This will make back arrow button only appears pause menu when playing the game
                        hit->isRadialCollision(backBtn->btnPos, mousePos, 0.01, 0.01, 0.1)?         //Checking if mouse is "colliding" with the button
                        backBtn->hovered=true:backBtn->hovered=false;
                        backBtn->drawButton();
                    }
                glPopMatrix();
        }
        //The back arrow button will appear for the Help and Credits page/*
        else if(menuPage->currentPage == menuPage->HELP || menuPage->currentPage == menuPage->CREDITS){
            glPushMatrix();
                hit->isRadialCollision(backBtn->btnPos, mousePos, 0.01, 0.01, 0.1)?
                backBtn->hovered=true:backBtn->hovered=false;
                backBtn->drawButton();
            glPopMatrix();
        }
    glPopMatrix();
    }
    else{

        if (!start){
            sceneTime->startTime = clock();
            start = true;
        }
        //Fonts
        glPushMatrix();
            glDisable(GL_LIGHTING);
            glDisable(GL_TEXTURE_2D);

            hp = "HEALTH: " + to_string(7-hitCount);
            lv = "LEVEL:  " + to_string(level);
            tm = "TIME: " + to_string(time);

            if(hitCount < 3)
                glColor3f(0, 1, 0);
            else if(hitCount < 5)
                glColor3f(1, 1, 0);
            else
                glColor3f(1,0,0);
            ft->GlutFonts(-3, 1.8, GLUT_BITMAP_TIMES_ROMAN_24, hp.c_str());

            //glDisable(GL_TEXTURE_2D);
            glColor3f(0,1,0);
            ft->GlutFonts(-3, 1.5, GLUT_BITMAP_TIMES_ROMAN_24, lv.c_str());
            ft->GlutFonts(-3, 1.2, GLUT_BITMAP_TIMES_ROMAN_24, tm.c_str());

            glEnable(GL_TEXTURE_2D);
            glEnable(GL_LIGHTING);
        glPopMatrix();
        //End of Fonts

        if (hitCount>=7){
            cam->camInit();
            plx->parallaxInit("images/dots.png");
            sky->skyBoxInit();
            sky2->skyBoxinit("images/asteroidst.png");
            mdl3D->initModel("models/UFO/tris.md2");
            mdl3D->pos.x = 0;
            mdl3D->pos.y = 4;
            mdl3D->pos.z = -100;
            numOfObs = 10;
            for (int i = 0; i < numOfObs; i++)
            {
                obs[i].initOb(i, "images/asteroid.jfif");
                obs[i].speed = 2;
            }

            hitCount = 0;
            level = 1;
            sceneTime->startTime = clock();
            snds->playSound("sounds/lose.mp3");
        }

        else if (time > 20 && level == 1){
            cam->camInit();
            plx->parallaxInit("images/lightspace.png");
            sky->skyBoxInit();
            sky2->skyBoxinit("images/nspacest.png");
            mdl3D->initModel("models/UFO/tris.md2");
            mdl3D->pos.x = 0;
            mdl3D->pos.y = 4;
            mdl3D->pos.z = -100;
            numOfObs=numOfObs+3;

            for (int i = 0; i < numOfObs; i++)
            {
                int x = rand() % 2;

                if(x==0)
                {
                    obs[i].initOb(i, "images/asteroid.jfif");
                    obs[i].speed=2;
                    obs[i].scrollOb(true, obs[i].speed);

                }
                else if (x==1)
                {
                    obs[i].initOb(i, "images/ast2.jpg");
                    obs[i].speed=5;
                    obs[i].scrollOb(true, obs[i].speed);

                }
            }
            hitCount = 0;
            level = 2;
            sceneTime->startTime = clock();
            snds->playSound("sounds/levelchange.mp3");
        }

        else if (time > 20 && level == 2){
            cam->camInit();
            plx->parallaxInit("images/rainbow.png");
            sky->skyBoxInit();
            sky2->skyBoxinit("images/spacest3.png");
            mdl3D->initModel("models/UFO/tris.md2");
            mdl3D->pos.x = 0;
            mdl3D->pos.y = 4;
            mdl3D->pos.z = -100;
            numOfObs=numOfObs+3;
            for (int i = 0; i < numOfObs; i++)
            {
                int x = rand() % 3;
                if(x==0)
                {
                    obs[i].initOb(i, "images/asteroid.jfif");
                    obs[i].speed=2;
                    obs[i].scrollOb(true, obs[i].speed);
                }
                else if (x==1)
                    {
                    obs[i].initOb(i, "images/ast2.jpg");
                    obs[i].speed=5;
                    obs[i].scrollOb(true, obs[i].speed);
                }
                else {
                    obs[i].initOb(i, "images/ast3.png");
                    obs[i].speed=10;
                    obs[i].scrollOb(true, obs[i].speed);
                }

            }
            hitCount = 0;
            level = 3;
            sceneTime->startTime = clock();
            snds->playSound("sounds/levelchange.mp3");
        }
        else if(time > 20 && level == 3){
            menuPage->menuInit("images/victoryPage.png", menuPage->VICTORY);
            snds->playSound("sounds/win3.mp3");
        }

        cam->setUpCam();  // set up camera transformations(gluLookAt)

        glPushMatrix();

        // reposition parallax and rotate to appear as road
        glTranslatef(0, -10, 0);
        glRotatef(90.5, 1, 0, 0);
        glRotatef(90, 0, 0, 1);
        glScalef(60, 15, 1.0);

        // apply parallax to scroll towards player and draw parallax
        plx->parallaxScroll(true, "left", 0.05);
        plx->parallaxDraw(screenWidth, screenHeight);
        glPopMatrix();  // End parallax transformations

        // draw skybox
        glPushMatrix();
        sky2->skyBoxDraw();
        glPopMatrix();

        // draw/load 3D Model
        glPushMatrix();
        //glRotatef(mdl3D->dirAngleZ, 0, 0, 1);
        mdl3D->Draw(menuPage);
        mdl3D->actions();
        glPopMatrix();

        for (int i = 0; i < 20; i++){
            b[i].drawBullet();
            //cout << b[0].pos.x << endl;

            for (int j = 0; j< numOfObs; j++) {
                if(hit->isCubicCollisionWithSphere(b[i].pos,0.5,obs[j].pos,4) && b[i].live == true)
                {
                    zExplodPos = obs[j].pos.z;
                    xExplodPos = obs[j].pos.x;
                    yExplodPos = obs[j].pos.y;
                    obs[j].collided();
                    explosion = true;

                    //cout << zExplodPos << endl;
                    glPushMatrix();
                    snds->playSound("sounds/explosion.mp3");
                    b[i].READY;
                    b[i].drawBullet();

                    //std::cout<< "pos y(t):" << t[j].pos.y/10;
                    //std::cout<< "   pos y(b):" << b[i].pos.y << endl;

                }

            }
            b[i].bulletAction();
        }

        // draw obstacles
        for (int i = 0; i < numOfObs; i++) {
            glPushMatrix();
            obs[i].drawOb(menuPage);   // draw obstacle in random position
            obs[i].scrollOb(true, obs[i].speed);  // make obstacle go towards player
            glPopMatrix();

            // collision detection
            if (hit->isCubicCollision(mdl3D->pos, obs[i].pos, 4.0)) {
                zExplodPos = obs[i].pos.z;
                xExplodPos = obs[i].pos.x;
                yExplodPos = obs[i].pos.y;
                explosion = true;
                obs[i].playerCollision = true;
                obs[i].collided();
                hitCount++;

                //cout << "Hit Count: " << hitCount << endl;
                snds->playSound("sounds/playerhit.mp3");
                //cout << "Hit Count: " << hitCount << endl;
                snds->playSound("sounds/playerhit2.mp3");
                mdl3D->actionTrigger = mdl3D->DEATH;
            }
        }

        // show particles if there is explosion
        if (explosion && !firstExplosion){
            particleTime->startTime = clock();
            firstExplosion = true;
        }

        if (float(clock() - particleTime->startTime) / CLOCKS_PER_SEC < 0.3 && explosion){
            glPushMatrix();
            p->generateParticles(xExplodPos,yExplodPos,zExplodPos);
            p->drawParticles();
            p->updateParticles();
            glPopMatrix();
        }
        else{
            firstExplosion = false;
            explosion = false;
        }


        // move particle positions somewhere else not on screen
        // this is needed because the old positions will be kept otherwise
        // and make it look like an explosion is happening in the old location
        glPushMatrix();
        p->generateParticles(5,5,1000);
        p->updateParticles();
        glPopMatrix();

        // track time for scene/level transition
        clock_t currTime = clock();
        time = float(currTime - sceneTime->startTime) / CLOCKS_PER_SEC;

        cam->des.x = mdl3D->pos.x / 150 * 15;

        //cout << cam->des.x << endl;

        //This cout of count is can be used to showcase that game is paused when menus are up
        //cout << "Count: " << count <<endl;
        //count++;
        //cout << mdl3D->pos.x << endl;


    }


    return true;
}

// change skybox, parallax, obstacle textures
void _Scene::changeTextures(char* file1, char* file2, char* file3)
{
    plx->parallaxInit(file1);
    sky2->skyBoxinit(file2);
    for (int i = 0; i < numOfObs; i++){
        obs[i].initOb(i, file3);
    }

}

// reset hit count and player position
void _Scene::resetLevel()
{
    hitCount = 0;
    mdl3D->pos.x = 0;
    mdl3D->pos.y = 4;
    mdl3D->pos.z = -100;
    sceneTime->startTime = clock();
}

// add additional obstacles to scene
void _Scene::addObstacles(int num, char* file)
{
    for (int i = numOfObs-1; i < numOfObs+num; i++){
        obs[i].initOb(i, file);
    }
    numOfObs += num;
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
    screenHeight= GetSystemMetrics(SM_CYSCREEN);

    GLint viewPort[4];
    GLdouble modelViewM[16];
    GLdouble projectionM[16];
    GLfloat winX,winY,winZ;

    float scale = 60*(screenWidth/screenHeight);

    glGetDoublev(GL_MODELVIEW_MATRIX, modelViewM);
    glGetDoublev(GL_PROJECTION_MATRIX,projectionM);
    glGetIntegerv(GL_VIEWPORT,viewPort);

    winX = (GLfloat)x;
    winY = (GLfloat)(viewPort[3]-y);
    glReadPixels(x,int(winY),1,1,GL_DEPTH_COMPONENT,GL_FLOAT,&winZ);

    mouseX = (GLfloat)(x-screenWidth/2.0)/scale;
    mouseY = (GLfloat)(screenHeight/2.0-y)/scale;
    mouseZ = -100;

    mousePos.x = (x-screenWidth/2.0)/(scale *4);
    mousePos.y = (screenHeight/2.0-y)/(scale *4);
    mousePos.z = -2.0;


    gluUnProject(winX,winY,winZ,modelViewM,projectionM,viewPort,&mouseX,&mouseY,&mouseZ);
}


int _Scene::winMsg(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)   // check for inputs
    {
    case WM_KEYDOWN:
         KbMs->wParam = wParam;
         if(menuPage->currentPage == menuPage->PLAYING){
            //Place key down inputs that should
            //be ignored while in Menus
             KbMs->moveBck(plx,0.0005);
             //KbMs->keyPress(sky);
             //KbMs->keyPress(sky2);
             KbMs->keyPress(mdl3D);


            if(wParam == VK_SPACE){

               mouseClicks=(mouseClicks+1) % 20;
                b[mouseClicks].src.x = mdl3D->pos.x/150 * 15;
                b[mouseClicks].src.y = mdl3D->pos.y/150 * 15;
                b[mouseClicks].src.z = mdl3D->pos.z/150 * 15;

                b[mouseClicks].des.x = mouseX;
                b[mouseClicks].des.y = mouseY;
                b[mouseClicks].des.z = mouseZ;

                b[mouseClicks].t = 0;
                b[mouseClicks].actionTrigger=b[mouseClicks].SHOOT;
                b[mouseClicks].live = true;
                mouseClicks++;
                snds->playSound("sounds/laser.mp3");
               // snds->playSound("sounds/epic-song.mp3");
              //  mdl3DW->actionTrigger = mdl3DW->ATTACK;
            }
         }


         break;

    case WM_KEYUP:
         KbMs->wParam = wParam;
         KbMs->keyUp();
         KbMs->keyUp(menuPage, newGameBtn, resumeBtn, helpBtn, creditsBtn, exitBtn, backBtn, sceneTime, hitCount, snds);


         if(menuPage->currentPage == menuPage->PLAYING){
            //Place key up inputs that should
            //be ignored while in Menus
             KbMs->keyUp(mdl3D);
         }

         break;

 case WM_LBUTTONDOWN:
        //KbMs->mouseEventDown(teaPot, LOWORD(lParam), HIWORD(lParam));

        mouseMapping(LOWORD(lParam), HIWORD(lParam));
      //  KbMs->mouseEventDown(teaPot,mouseX,mouseY);?
        //*


        if(menuPage->currentPage == menuPage->PLAYING){
           //Left mouse button down inputs that should
           //be ignored while in Menus
           KbMs->mouseEventDown(mouseX,mouseY);

           mouseClicks=(mouseClicks+1) % 20;
            b[mouseClicks].src.x = mdl3D->pos.x/150 * 15;
            b[mouseClicks].src.y = mdl3D->pos.y/150 * 15;
            b[mouseClicks].src.z = mdl3D->pos.z/150 * 15;

            b[mouseClicks].des.x = mouseX;
            b[mouseClicks].des.y = mouseY;
            b[mouseClicks].des.z = mouseZ;

            b[mouseClicks].t = 0;
            b[mouseClicks].actionTrigger=b[mouseClicks].SHOOT;
            b[mouseClicks].live = true;
            mouseClicks++;
            snds->playSound("sounds/laser.mp3");
           // snds->playSound("sounds/epic-song.mp3");
          //  mdl3DW->actionTrigger = mdl3DW->ATTACK;
        }
        //*/

        KbMs->mouseEventDown(newGameBtn, menuPage, sceneTime, snds);
        KbMs->mouseEventDown(resumeBtn, menuPage, sceneTime, snds);
        KbMs->mouseEventDown(creditsBtn, menuPage, sceneTime, snds);
        KbMs->mouseEventDown(helpBtn, menuPage, sceneTime, snds);
        KbMs->mouseEventDown(exitBtn, menuPage, sceneTime, snds);
        KbMs->mouseEventDown(backBtn, menuPage, sceneTime, snds);





        /*
        // rotate camera around selected objects
        cam->des.x = mouseX;
        cam->des.y = mouseY;
        cam->des.z = mouseZ;
        */
        break;
    case WM_RBUTTONDOWN:
         KbMs->wParam = wParam;
         if(menuPage->currentPage == menuPage->PLAYING){
            //Place mouse right button down inputs
            //that should be ignored while in Menus

             KbMs->mouseEventDown(LOWORD(lParam),HIWORD(lParam));
         }
         break;

    case WM_LBUTTONUP:
        if(menuPage->currentPage == menuPage->PLAYING){
            //Place mouse left button up inputs
            //that should be ignored while in Menus
        }
    case WM_RBUTTONUP:
        if(menuPage->currentPage == menuPage->PLAYING){
            //Place mouse right button up inputs
            //that should be ignored while in Menus
        }
    case WM_MBUTTONUP:
        if(menuPage->currentPage == menuPage->PLAYING){
            //Place mouse middle button up inputs
            //that should be ignored while in Menus
            KbMs->mouseEventUp();
        }
        break;

    case WM_MOUSEMOVE:
        mouseMapping(LOWORD(lParam), HIWORD(lParam));
        KbMs->wParam = wParam;

        if(menuPage->currentPage == menuPage->PLAYING){
            //Place mouse movement inputs
            //that should be ignored while in Menus
        }
        break;
    case WM_MOUSEWHEEL:
        if(menuPage->currentPage == menuPage->PLAYING){
            //Place mouse wheel inputs
            //that should be ignored while in Menus
        }

       break;
    }
}


