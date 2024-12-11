#include "_Obstacle.h"
#include "_TextureLoader.h"

_Obstacle::_Obstacle()
{
    //ctor
}

_Obstacle::_Obstacle(float x, float y, float z, float width, float height)
{
    //ctor
}

_Obstacle::~_Obstacle()
{
    //dtor
}

void _Obstacle::initOb(int i, char*fileName)
{
    //hitCount = 0;
    playerCollision = false;
    pos.x = (rand() % 100) / 100.0 * 14.0;
    if (rand() % 2 == 0){
        pos.x = -pos.x;
    }
    pos.y = 1.9;
    pos.z = -100 + i * -15;

    //glDisable(GL_TEXTURE_2D);
    myTex->loadTexture(fileName);

    //cout << fileName << endl;
}

void _Obstacle::drawOb(_Menu *mp)
{
    glPushMatrix();
    glTranslatef(pos.x, pos.y, pos.z);
    if(mp->currentPage == mp->PLAYING){
        //Will only rotate if the menu pages are closed
        rotateX = clock() * 0.25;

    }
        glRotatef(rotateX, 0.5, 1.0, 0.5);

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0,1.0,1.0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // Horizontal wrapping
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // Vertical wrapping

    // make texture brighter
    GLfloat light_ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat light_diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHTING);

    myTex->bindTexture();

    // manually define the faces of the cube and the texture coordinates
    glBegin(GL_QUADS);

    // Front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, -2.0f, 2.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 2.0f, -2.0f, 2.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 2.0f,  2.0f, 2.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-2.0f,  2.0f, 2.0f);

    // Back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, -2.0f, -2.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 2.0f, -2.0f, -2.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 2.0f,  2.0f, -2.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-2.0f,  2.0f, -2.0f);

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, -2.0f, -2.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-2.0f, -2.0f,  2.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-2.0f,  2.0f,  2.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-2.0f,  2.0f, -2.0f);

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f( 2.0f, -2.0f, -2.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 2.0f, -2.0f,  2.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 2.0f,  2.0f,  2.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( 2.0f,  2.0f, -2.0f);

    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f,  2.0f, -2.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 2.0f,  2.0f, -2.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 2.0f,  2.0f,  2.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-2.0f,  2.0f,  2.0f);

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, -2.0f, -2.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 2.0f, -2.0f, -2.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 2.0f, -2.0f,  2.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-2.0f, -2.0f,  2.0f);

    glEnd();

    glPopMatrix();
}

// reset position upon collision
void _Obstacle::collided()
{
    //hitCount++;
    //if (hitCount >= 3 || playerCollision){
        pos.z = -100.0;
        pos.x = (rand() % 100) / 100.0 * 14.0;
        if (rand() % 2 == 0){
        pos.x = -pos.x;
        }
        playerCollision=false;
        hitCount = 0;
    //}
}


// make obstacle go towards player
void _Obstacle::scrollOb(bool Auto, float speed)
{
    if(Auto)
    {
        if(clock()-myTime->startTime >70)
        {
        pos.z += speed;
        //cout << obs[i].pos.z << endl;

        // if obstacle goes past player, reset obstacle position to random position forward
        if (pos.z > 0)
        {
            pos.z = -100.0;
            pos.x = (rand() % 100) / 100.0 * 14.0;
            if (rand() % 2 == 0){
                pos.x = -pos.x;
            }
        }
        myTime->startTime = clock();
        }
    }
}
