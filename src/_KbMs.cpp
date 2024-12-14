#include "_KbMs.h"

_KbMs::_KbMs()
{
    //ctor

    prev_MouseX=0;
    prev_MouseY=0;

    prev_MouseX_Cam=0;
    prev_MouseY_Cam=0;

    mouseTranslation= false;
    mouseRotation = false;
}

_KbMs::~_KbMs()
{
    //dtor
}
void _KbMs::keyPress(_Models* model)
{
    switch(wParam)
    {
    case VK_LEFT:
          model->rotateY +=1.0;
          break;

     case VK_RIGHT:
          model->rotateY -=1.0;
          break;

          //todo

          //VK_DOWN
          //VK_UP

          // do z rotations
    }
}

void _KbMs::keyUp()
{
    switch(wParam)
    {
        default: break;
    }

}



void _KbMs::moveBck(_parallax* prlx, float speed)
{
     switch(wParam)
    {
    case VK_LEFT:
          prlx->xMax -= speed;
          prlx->xMin -=speed;
         break;

     case VK_RIGHT:
          prlx->xMin +=speed;
           prlx->xMax += speed;
          break;
    }
}

void _KbMs::keyPress(_SkyBox* sky)
{
     switch(wParam)
    {
    case VK_LEFT:
          sky->yRotation +=0.2;
          break;

     case VK_RIGHT:
          sky->yRotation-=0.2;
          break;

          //todo

     case VK_DOWN:
          sky->xRotation +=0.2;
          break;

     case VK_UP:
          sky->xRotation -=0.2;
          break;

          // do z rotations
    }
}
void _KbMs::keyPress(_2DPlayer* pls)
{
    switch(wParam)
    {
    case VK_LEFT:
           pls->actionTrigger= pls->WALKLEFT;
          break;

     case VK_RIGHT:
             pls->actionTrigger= pls->WALKRIGHT;
          break;

          //todo

     case VK_DOWN:

          break;

     case VK_UP:

          break;

}
}
void _KbMs::keyUp(_2DPlayer* pl)
{
    pl->actionTrigger = pl->STAND;
}




void _KbMs::keyPress(_Skybox2* sky)
{
       switch(wParam)
    {
    case VK_LEFT:
          sky->rot.y +=1.0;
          break;

     case VK_RIGHT:
          sky->rot.y-=1.0;
          break;

          //todo

     case VK_DOWN:
          sky->rot.x +=1.0;
          break;

     case VK_UP:
          sky->rot.x -=1.0;
          break;
    }
}


void _KbMs::keyPress(_Camera* cam)
{
       switch(wParam)
    {
    case 	0x41:  // pressed key 'A'
          cam->thetaX += 1.0f;
          break;

     case 0x44: // press key 'D'
          cam->thetaX -= 1.0f;
          break;

          //todo

     case 0x53: // press key 'S'
        cam->thetaY -=1.0;
          break;

     case 0x57:  // press key 'W'

         cam->thetaY +=1.0;
          break;
    }

}

void _KbMs::keyPress(_ModelLoaderMD2* MD2)
{
    switch(wParam)
    {
    case VK_LEFT:
          // MD2->actionTrigger= MD2->RUN;
           //MD2->dirAngleZ = 180; // make player face left
           MD2->actionTrigger = MD2->RUN;
           MD2->pos.x -= 5;

           if (MD2->pos.x < -140){ // left boundary
            MD2->pos.x = -140;
           }
            MD2->dirAngleZ = -30;
          break;

     case VK_RIGHT:
          //  MD2->actionTrigger= MD2->RUN;
            //MD2->dirAngleZ = 0; // make player face right
            /*glPushMatrix();
              glRotatef (-90.0f, 1.0, 0.0, 0.0);
              glPopMatrix();*/
            MD2->actionTrigger = MD2->RUN;
            MD2->pos.x += 5.0;
            if (MD2->pos.x > 140){ // right boundary
            MD2->pos.x = 140;
           }
           MD2->dirAngleZ = 30;
          break;

          //todo

     case VK_UP:
            //MD2->dirAngleZ = 90; // make player face forward
           // MD2->actionTrigger= MD2->RUN;
          break;

     case 0x41:      //A Key
        MD2->actionTrigger = MD2->RUN;
        MD2->pos.x -= 5;

        if (MD2->pos.x < -140){ // left boundary
            MD2->pos.x = -140;
        }
        MD2->dirAngleZ = -30;
        break;
     case 0x44:     //D Key
        MD2->actionTrigger = MD2->RUN;
        MD2->pos.x += 5.0;
        if (MD2->pos.x > 140){ // right boundary
            MD2->pos.x = 140;
        }
        MD2->dirAngleZ = 30;
        break;

    }
}

void _KbMs::keyUp(_ModelLoaderMD2* MD2)
{
    MD2->dirAngleZ = 0;
    MD2->actionTrigger = MD2->STAND;
}

/***********************    Menu and Button  KbMs functions    ***************************/

void _KbMs::keyUp(_Menu* mp, _Button* ngBtn, _Button* rsBtn, _Button* hlBtn, _Button* crBtn, _Button* exBtn, _Button* bkBtn, _Timer* start, int &hitC, _Sound *snds)
{
    switch(wParam)
    {
    case VK_RETURN:         //Enter Key
        if(mp->currentPage == mp->LANDING){
            mp->menuInit("images/menuPage.jpeg", mp->MENU);
        }
        if(mp->currentPage == mp->CONFIRMATION){
            mp->endGame = true;
            //cout << "set end game to true\n";
        }
        break;
    case VK_ESCAPE:         //Esc Key
        if(mp->currentPage == mp->PLAYING){
            snds->pauseSound("sounds/spacetheme.mp3");
            mp->menuInit("images/popupPage2.jpg", mp->POPUP);
            exBtn->btnPos.y = -0.25;
            pause = clock() - start->startTime;
            //cout << "PAUSE: " << pause <<endl;
        }
        else if(mp->currentPage == mp->POPUP){
            mp->currentPage = mp->PLAYING;
            snds->playMusic("sounds/spacetheme.mp3");
            //cout << "Current: " << clock() << " Start1: " << start->startTime  << " Pause: " << pause << endl;

            start->startTime = clock() - pause;
            //cout << "Current: " << clock() << " Start2: " << start->startTime  << " Pause: " << pause << endl;
        }
        else if(mp->currentPage == mp->CREDITS  || mp->currentPage == mp->HELP){
            if(mp->previousPage == mp->MENU){
                mp->menuInit("images/menuPage.jpeg", mp->MENU);
            }
            else{
                mp->menuInit("images/popupPage2.jpg", mp->POPUP);
            }
        }
        else if(mp->currentPage == mp->CONFIRMATION){
            if(mp->previousPage == mp->MENU){
                mp->menuInit("images/menuPage.jpeg", mp->MENU);
            }
            else if(mp->previousPage == mp->POPUP){
                mp->menuInit("images/popupPage2.jpg", mp->POPUP);
            }
            else if(mp->previousPage == mp->VICTORY){
                mp->menuInit("images/victoryPage.png", mp->VICTORY);
            }
            mp->endGame = false;
        }
        break;
    case 0x43:              //C Key
        if(mp->currentPage == mp->MENU){
            mp->menuInit("images/creditsPage.png", mp->CREDITS);
        }
        else if(mp->currentPage == mp->CREDITS){
            mp->menuInit("images/menuPage.jpeg", mp->MENU);
        }
        break;
    case 0x45:              //E Key
        if(mp->currentPage == mp->MENU || mp->currentPage == mp->POPUP || mp->currentPage == mp->VICTORY){
            mp->previousPage = mp->currentPage;
            mp->menuInit("images/confirmationPage.png", mp->CONFIRMATION);
            mp->endGame = true;
        }

        break;
    case 0x48:              //H Key
        if(mp->currentPage == mp->MENU || mp->currentPage == mp->POPUP){
            mp->previousPage = mp->currentPage;
            mp->menuInit("images/helpPage3.png", mp->HELP);
        }
        else if(mp->currentPage == mp->HELP){
            if(mp->previousPage == mp->MENU)
                mp->menuInit("images/menuPage.jpeg", mp->MENU);
            else
                mp->menuInit("images/popupPage2.jpg", mp->POPUP);
        }
        break;
    case 0x4E:              //N Key
        if(mp->currentPage == mp->MENU || mp->currentPage == mp->VICTORY){
            if(mp->currentPage == mp->VICTORY){
                hitC = 10;
            }
            mp->currentPage = mp->PLAYING;
        }
        break;
    case 0x52:              //R Key
        if(mp->currentPage == mp->POPUP){
            snds->playMusic("sounds/spacetheme.mp3");
            mp->currentPage = mp->PLAYING;
        }
        //cout << "Current: " << clock() << " Start1: " << start->startTime  << " Pause: " << pause << endl;

        start->startTime = clock() - pause;
        //cout << "Current: " << clock() << " Start2: " << start->startTime  << " Pause: " << pause << endl;
        break;

    }
    ngBtn->hovered = false;
    rsBtn->hovered = false;
    hlBtn->hovered = false;
    crBtn->hovered = false;
    exBtn->hovered = false;
    bkBtn->hovered = false;


}

void _KbMs::mouseEventDown(_Button *btn, _Menu *mp, _Timer* start, _Sound *snds)
{
    //*

    //clock_t pause = clock() - start->startTime;
    //cout << "PAUSE: " << pause <<endl;

    if(mp->currentPage == mp->LANDING){
        mp->menuInit("images/menuPage.jpeg", mp->MENU);
    }
    if(btn->hovered){
        switch(btn->btnID)
        {
        case btn->RESUME:
            snds->playMusic("sounds/spacetheme.mp3");
            mp->currentPage = mp->PLAYING;
            //cout << "Current: " << clock() << " Start1: " << start->startTime  << " Pause: " << pause << endl;

            start->startTime = clock() - pause;
            //cout << "Current: " << clock() << " Start2: " << start->startTime  << " Pause: " << pause << endl;
            break;
        case btn->NEWGAME:
            mp->currentPage = mp->PLAYING;
            break;
        case btn->HELP:
            mp->previousPage = mp->currentPage;
            mp->menuInit("images/helpPage3.png", mp->HELP);
            break;
        case btn->CREDITS:
            mp->previousPage = mp->currentPage;
            mp->menuInit("images/creditsPage.png", mp->CREDITS);
            break;
        case btn->EXIT:
            mp->previousPage = mp->currentPage;
            mp->menuInit("images/confirmationPage.png", mp->CONFIRMATION);
            mp->endGame = true;
            break;
        case btn->BACK:
            if(mp->currentPage == mp->POPUP){
                mp->currentPage = mp->PLAYING;
                snds->playMusic("sounds/spacetheme.mp3");
                //cout << "Current: " << clock() << " Start1: " << start->startTime  << " Pause: " << pause << endl;

                start->startTime = clock() - pause;
                //cout << "Current: " << clock() << " Start2: " << start->startTime  << " Pause: " << pause << endl;
            }
            else if(mp->previousPage == mp->MENU)
                mp->menuInit("images/menuPage.jpeg", mp->MENU);
            else
                mp->menuInit("images/popupPage2.jpg", mp->POPUP);

            break;
        }
        btn->hovered = false;
    }
    //*/
}


/*************************   End of Menu and Button KbMs functions    ********************************/

void _KbMs::mouseMove(_SkyBox* sky, double x, double y)
{

}


void _KbMs::mouseMove(_Skybox2*, double, double)
{

}

void _KbMs::mouseEventDown(double x, double y)
{
    prev_MouseX =x;
    prev_MouseY =y;

    switch(wParam)
    {
   case MK_LBUTTON:  // set translation flag
         mouseTranslation = true;
        break;
   case MK_RBUTTON:   // set rotation flag
         mouseRotation =true;
         break;

   case MK_MBUTTON:
         break;
    }
}

void _KbMs::mouseEventUp()
{
     mouseRotation = false;
     mouseTranslation =false;
}

void _KbMs::mouseWheel(_Models* mdl, double delta)
{
   mdl->pos.z +=delta/100;
}

void _KbMs::mouseMove(_Models*mdl, double x, double y)
{
  if(mouseTranslation)
  {
      mdl->pos.x += (x-prev_MouseX)/100.0;
      mdl->pos.y -=  (y-prev_MouseY)/100.0;
  }
   // To do
   // apply for rotation

      prev_MouseX = x;
      prev_MouseY =y;
}

void _KbMs::mouseMove(_Camera* cam, double x, double y)
{

     cam->des.x +=  ( x-prev_MouseX_Cam)/3.0;
     cam->des.y -=  ( y-prev_MouseY_Cam)/3.0;

   // To do
   // apply for rotation

      prev_MouseX_Cam = x;
      prev_MouseY_Cam =y;
}

