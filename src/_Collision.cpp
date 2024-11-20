#include "_Collision.h"

_Collision::_Collision()
{
    //ctor
}

_Collision::~_Collision()
{
    //dtor
}

bool _Collision::isLinearCollision(vec2, vec2)
{

}

bool _Collision::isRadialCollision(vec3 p1, vec3 p2, float r1, float r2, float threshold)
{
    return(abs((r1 + r2)-sqrt(pow(p1.x-p2.x,2)+pow(p1.y-p2.y,2)+pow(p1.z-p2.z,2)))<threshold);
}
bool _Collision::isCubicCollisionWithSphere(vec3 spherePos, float radius, vec3 cubePos, float cubeHalfSize) {




    float closestX = fmax(cubePos.x - cubeHalfSize, fmin(spherePos.x, cubePos.x + cubeHalfSize));
    float closestY = fmax(cubePos.y - cubeHalfSize, fmin(spherePos.y, cubePos.y + cubeHalfSize));
    float closestZ = fmax(cubePos.z - cubeHalfSize, fmin(spherePos.z, cubePos.z + cubeHalfSize));

    // Calculate the distance between the sphere's center and the closest point on the cube
    float distanceX = spherePos.x - closestX;
    float distanceY = spherePos.y - closestY;
    float distanceZ = spherePos.z - closestZ;

    // Calculate the squared distance
    float distanceSquared = pow(distanceX, 2) + pow(distanceY, 2) + pow(distanceZ, 2);

    // Check if the distance is less than or equal to the square of the sphere's radius
    return distanceSquared <= pow(radius, 2);
}


bool _Collision::isHitPlane(vec2, vec2)
{

}

bool _Collision::isCubicCollision(vec3 pl, vec3 obj, float cubeSize)
{
    // checks if player is within obstacle boundaries
    if (pl.x/40+2 >= obj.x-cubeSize/2.0 && pl.x/40-2 <= obj.x+cubeSize/2.0
        && obj.z >= -cubeSize){
            return true;
        }
    return false;
}

bool _Collision::isSphereCollision(vec3 p1, vec3 p2, float r1, float r2, float threshold)
{
    return(abs((r1 + r2)-sqrt(pow(p1.x-p2.x,2)+pow(p1.y-p2.y,2)+pow(p1.z-p2.z,2)))<threshold);
}

bool _Collision::isHitPlane3D(vec3, vec3)
{

}

