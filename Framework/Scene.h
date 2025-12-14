#pragma once
#include <iostream>
#include <SDL.h>


class Scene {
public:
	/// <summary>
	/// Create a scene.
	/// </summary>
	/// <returns> Whether this scene has been created</returns>
	virtual bool OnCreate() = 0;

	/// <summary>
	/// Process the events from the keyboard and the mouse. and change the scene accordingly 
	/// </summary>
	/// <param name="sdlEvent">Event from keyboard or mouse</param>
	virtual void HandleEvents(const SDL_Event& sdlEvent) = 0;

	/// <summary>
	/// Update the scene given delta time. 
	/// </summary>
	/// <param name="deltaTime">Change in time from the previous frame</param>
	virtual void Update(const float time) = 0;

	/// <summary>
	/// Render this scene on the screen
	/// </summary>
	virtual void Render() = 0;

	/// <summary>
	/// Destroy this scene.
	/// </summary>
	virtual void OnDestroy() = 0;

	/// <summary>
	/// Delete this class object
	/// </summary>
	virtual ~Scene() {
		std::cout << "deleting Scene class." << std::endl;
	}

};