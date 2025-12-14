#pragma once
#include "Vector.h"
using namespace std;

class Body {

public:

	// Vectors set to [0,0,0] by their default constructor
	Vec3 pos; // since we have "using namespace GAME106_MATH" at the top, we don't need the "GAME106_MATH::"
	Vec3 vel; 
	Vec3 acc;
	float net;
	// A mass of 1 kg seems like a good default value
	float mass;
	const char* textureFile = "";



	/// <summary>
	/// Default Constructor
	/// </summary>
	Body() {}

	/// <summary>
	/// Constructor. Create Body object and assign its attributes' values. 
	/// </summary>
	/// <param name="pos_">position</param>
	/// <param name="vel_">velocity</param>
	/// <param name="accel_">acceleration</param>
	/// <param name="mass_">mass</param>
	/// <param name="textureFile_">object texture file</param>
	Body(Vec3 pos_, Vec3 vel_, Vec3 acc_,
		float mass_, const char* textureFile_);

	/// <summary>
	/// Update the location of this body based on the given detla time
	/// </summary>
	/// <param name="deltaTime">Change in time from the previous frame</param>
	void Update(float deltaTime);

	float getMass();




	void ApplyForce(Vec3 force);
	




	/// <returns>The current position of this body</returns>
	Vec3 getPos();

	Vec3 getVel();

	void setPos(Vec3 pos_);


	

	/// <returns>The texture of this body</returns>
	const char* GetTextureFile() {
		return textureFile;
	}

	/// <summary>
	/// Set a new texture file for this body
	/// </summary>
	/// <param name="textureFile_">The new texture file</param>
	void SetTextureFile(const char* textureFile_) {
		textureFile = textureFile_;
	}

	/// <summary>
	/// Destructor. 
	/// </summary>
	~Body();

};
