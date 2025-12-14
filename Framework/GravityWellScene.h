#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include "Scene.h"
#include "Body.h"


class  GravityWellScene : public Scene {

	SDL_Window* window;
	int screenWidth, screenHeight, screenDepth = 1;
	float physicsScreenWidth = 30.0f, physicsScreenHeight = 15.0f, physicsScreenDepth = 0.0f;

	SDL_Renderer* screenRenderer;



	
	// Bodies in the scene
	Body* background;
	Body* planet;
	Body* star;
	Body* star2;
	SDL_Texture* backgroundTexture;
	SDL_Texture* planetTexture;
	SDL_Texture* starTexture;
	SDL_Texture* star2Texture;


	/// <summary>
	/// Load an image into a texture object.
	/// </summary>
	/// <param name="textureFile">image file</param>
	/// <returns>The SDL texture of this image</returns>
	SDL_Texture* loadImage(const char* textureFile);

	/// <summary>
	/// Generate a rectangle that will encompass a scaled version of the texture.
	/// </summary>
	/// <param name="objectTexture">The texture object of the image</param>
	/// <param name="start_x">The new x location of the image's upper left corner</param>
	/// <param name="start_y">The new y location of the image's upper left corner</param>
	/// <param name="scale">The scale of the image </param>
	/// <returns>A rectangle that the texture will be rendered inside</returns>
	SDL_Rect scale(SDL_Texture* objectTexture, 
					int start_x = 0, int start_y = 0, float scale = 1.0f);

public:

	/// <summary>
	/// Initiate a new scene.
	/// </summary>
	/// <param name="sdlWindow">The window which this scene will be rendered in.</param>
	GravityWellScene(SDL_Window* sdlWindow);

	/// <summary>
	/// Create the renderer and load the bodies's textures.
	/// </summary>
	/// <returns> Whether this scene has been created.</returns>
	bool OnCreate();

	/// <summary>
	/// Process the events from the keyboard and the mouse. and change the scene accordingly 
	/// </summary>
	/// <param name="sdlEvent">Event from keyboard or mouse</param>
	void HandleEvents(const SDL_Event& sdlEvent);

	/// <summary>
	/// Update the objects in this scene given delta time. 
	/// </summary>
	/// <param name="deltaTime">Change in time from the previous frame</param>
	void Update(const float deltaTime);

	/// <summary>
	/// Return the screen coordinates of the given physics coordinates
	/// </summary>
	/// <param name="physicsCoords">Coordinates in physics space</param>
	/// <returns>Correpsonding coordinates in screen space</returns>
	Vec3 PhysicsSpaceToScreenSpace(Vec3 physicsCoords);

	/// <summary>
	/// Render the objects in this scene on the window. 
	/// </summary>
	void Render();

	/// <summary>
	/// Destroy the scene.
	/// </summary>
	void OnDestroy();

	/// <summary>
	/// Destructor. Delete all pointer attributes in this class
	/// </summary>
	~GravityWellScene(); 
};


