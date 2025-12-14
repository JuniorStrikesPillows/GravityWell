#include "Body.h"


Body::Body(Vec3 pos_, Vec3 vel_, Vec3 acc_, float mass_, const char* textureFile_) {
	pos = pos_;
	vel = vel_;
	acc = acc_;
	mass = mass_;
	textureFile = textureFile_;
}

void Body::Update(float deltaTime) {
	pos.x += vel.x * deltaTime + 0.5f * acc.x * deltaTime * deltaTime;
	pos.y += vel.y * deltaTime + 0.5f * acc.y * deltaTime * deltaTime;
	vel.x = vel.x + acc.x * deltaTime;
	vel.y = vel.y + acc.y * deltaTime;

}
void Body::ApplyForce(Vec3 force)
{
	// calculate acceleration 
	acc.x = force.x / mass; 
	acc.y = force.y / mass; 
	acc.z = force.z / mass;


}
Vec3 Body::getPos() { //gets the position
	return pos;
}

Vec3 Body::getVel() //gets the position
{
	return vel;
}

void Body::setPos(Vec3 pos_)
{
	pos = pos_;
}



float Body::getMass()
{
	return mass;
}




Body::~Body() {}

