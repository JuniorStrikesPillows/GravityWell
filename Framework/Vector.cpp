#include "Vector.h"

/* Vec3 Constructor
	Set the vector's x, y, and z components to 0*/
Vec3::Vec3()
{
	//COPY YOUR CODE FROM ASSIGNMENT 1

	x = 0;
	y = 0;
	z = 0;
}

/* Vec3 Constructor
	Set the vector's x, y, and z components to the parameters supplied*/
Vec3::Vec3(float x_, float y_, float z_)
{
	//COPY YOUR CODE FROM ASSIGNMENT 1
	x = x_;
	y = y_;
	z = z_;
}

/* Add Member Function
	Adds the vector's x, y, and z components with the supplied vector's x, y, and z components */
Vec3 Vec3::Add(Vec3 b)
{
	//COPY YOUR CODE FROM ASSIGNMENT 1
	Vec3 result;
	result.x = x + b.x;
	result.y = y + b.y;
	result.z = z + b.z;

	return result;
}

/* Subtract Member Function
	Subtracts the vector's x, y, and z components with the parameters supplied */
Vec3 Vec3::Subtract(Vec3 b)
{
	//COPY YOUR CODE FROM ASSIGNMENT 1
	Vec3 result;
	result.x = x - b.x;
	result.y = y - b.y;
	result.z = z - b.z;

	return result;
}

/* ScalarMultiplication Member Function
	Multiplies the vector's x, y, and z components with the scalar supplied */
Vec3 Vec3::ScalarMultiplication(float s)
{
	//COPY YOUR CODE FROM ASSIGNMENT 1
	Vec3 result;
	result.x = x * s;
	result.y = y * s;
	result.z = z * s;
	return result;
}



/* Mag Member Function
	Calculates and returns the vector's magnitude */
float Vec3::Mag()
{
	//COPY YOUR CODE FROM ASSIGNMENT 1
	float result = sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));


	return result;
}

/* Normalize Member Function
	Normalizes the vector */
Vec3 Vec3::Normalize()
{
	//COMPLETE THIS MEMBER FUNCTION 
	//HERE YOU WILL NORMALIZE THE VECTOR 
	//YOU CAN USE THE Mag() FUNCTION TO CALCULATE THE MAGNITUDE

	Vec3 result;

	float mag = Mag();
	result.x = x / mag;
	result.y = y / mag;
	result.z = z / mag;

	return result;
}

/* Dot Member Function
	Calculates and returns the scalar result for the dot product of the vector and vector supplied */
float Vec3::Dot(Vec3 b)
{
	//COMPLETE THIS MEMBER FUNCTION 
	//HERE YOU WILL CALCULATE THE DOT PRODUCT USING (AX * BX) + (AY * BY) + (AZ * BZ)

	return b.x * x + b.y * y + b.z * z;
}

/* Lerp Member Function
	Calculates the lerp for the vector and vector supplied using unit interval t */
Vec3 Vec3::Lerp(Vec3 b, float t)
{
	//COMPLETE THIS MEMBER FUNCTION
	//HERE YOU WILL CALCULATE THE LERP VECTOR BY USING THE FORMULA SUPPLIED ON THE ASSIGNMENT INSTRUCTIONS SHEET
	Vec3 result;

	result.x = (1 - t) * b.x + t * x;
	result.y = (1 - t) * b.y + t * y;
	result.z = (1 - t) * b.z + t * z;

	return result;


}

/* RotateZ Member Function
	Calculates the rotation for the vector */
Vec3 Vec3::RotateZ(float angle)
{
	//COMPLETE THIS MEMBER FUNCTION
	//HERE YOU WILL CALCULATE THE ROTATION VECTOR AROUND THE Z-AXIS
	//USE THE ROTATION FORMULA SUPPLIED IN CLASS
	Vec3 result;
	result.x = x * cos(angle) - y * sin(angle);
	result.y = y * cos(angle) + x * sin(angle);
	result.z = z;
	return result;
}

