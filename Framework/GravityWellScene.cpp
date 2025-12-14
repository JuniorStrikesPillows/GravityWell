#include "GravityWellScene.h" 


using namespace std; 

GravityWellScene::GravityWellScene(SDL_Window* sdlWindow_) {
	window = sdlWindow_;
	SDL_GetWindowSize(window, &screenWidth, &screenHeight);

	screenRenderer = nullptr;

	background = new Body(); // call the default constructor
	background->SetTextureFile("textures/695413.jpg");

	planet = new Body(Vec3(19.0f, 9.0f, 0.0f), Vec3(20.0f, 0.0f, 0.0f), Vec3(), 1.0f, "textures/planet.png");
	star = new Body(Vec3(19.0f, 10.0f, 0.0f),  Vec3(), Vec3(9.0f, 0.0f, 0.0f), 100.0f, "textures/star.png"); 
	star2 = new Body(Vec3(9.0f, 10.0f, 0.0f),  Vec3(), Vec3(9.0f, 0.0f, 0.0f), 150.0f, "textures/star.png");


	



	backgroundTexture = nullptr;
	planetTexture = nullptr;
	starTexture = nullptr;
	star2Texture = nullptr;
}

bool  GravityWellScene::OnCreate() {
	//Create renderer for window
	screenRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if (!screenRenderer) {
		std::cout << "SDL_Error: " << SDL_GetError() << std::endl;
		return false;
	}

	//Initialize renderer color (black)
	SDL_SetRenderDrawColor(screenRenderer, 0, 0, 0, 255);

	// Initialize PNG image loading
	int imgFlags = IMG_INIT_PNG;
	if (!(IMG_Init(imgFlags) & imgFlags)) {
		std::cout << "SDL_image Error: " << IMG_GetError() << std::endl;
		return false;
	}

	// Load the bodies's textures
	backgroundTexture = loadImage(background->GetTextureFile());
	planetTexture = loadImage(planet->GetTextureFile());
	starTexture = loadImage(star->GetTextureFile());
	star2Texture = loadImage(star2->GetTextureFile());
	

	return true;
}


void  GravityWellScene::HandleEvents(const SDL_Event& sdlEvent) {

}

void  GravityWellScene::Update(const float deltaTime) {
	float G = 1.0f;
	Vec3 direction = star->getPos().Subtract(planet->getPos()); 
	Vec3 direction2 = star2->getPos().Subtract(planet->getPos());

	float distance = direction.Mag();
	float distance2 = direction2.Mag();

	direction.Normalize();
	direction2.Normalize();

	float force1 = G * (planet->getMass() * star->getMass()) / distance;
	float force2 = G * (planet->getMass() * star2->getMass()) / distance2;


	Vec3 forceEnd = direction.ScalarMultiplication(force1);
	Vec3 forceEnd2 = direction2.ScalarMultiplication(force2);

	Vec3 net = forceEnd.Add(forceEnd2);

	
	planet->ApplyForce(net);

	planet->Update(deltaTime);   

	float angle = 0.1f; // Set the angle of rotation 
	star->setPos(star->getPos().RotateZ(angle)); // Rotate the star around the Z-axis  

	
} 

Vec3  GravityWellScene::PhysicsSpaceToScreenSpace(Vec3 physicsCoords)
{
	float x = physicsCoords.x * screenWidth / physicsScreenWidth;
	// We need to subtract the y coords from the physicsScreenHeight because
	// in physics space, y = 0 is at the bottom while in screen space,
	// it is at the top
	float y = (physicsScreenHeight - physicsCoords.y) * screenHeight / physicsScreenHeight;
	float z = physicsCoords.z * screenDepth / physicsScreenDepth;
	return Vec3(x, y, z);
}

void  GravityWellScene::Render() {
	// Clear the screen
	SDL_RenderClear(screenRenderer);

	// Render the background to the window.
	SDL_RenderCopy(screenRenderer, backgroundTexture, nullptr, nullptr);

	// Render the car. We first need to get the SDL coordinates 
	Vec3 screenCoords = PhysicsSpaceToScreenSpace(star->getPos());

	// You can scale the texture if you want to. Currently, we will just keep
	// the object at its original scale (1.0f)
	SDL_Rect dest = scale(starTexture, screenCoords.x, screenCoords.y, 0.1f);
	SDL_RenderCopy(screenRenderer, starTexture, nullptr, &dest);

	screenCoords = PhysicsSpaceToScreenSpace(star2->getPos());
	dest = scale(star2Texture, screenCoords.x, screenCoords.y, 0.1f);
	SDL_RenderCopy(screenRenderer, star2Texture, nullptr, &dest);

	screenCoords = PhysicsSpaceToScreenSpace(planet->getPos()); 
	dest = scale(planetTexture, screenCoords.x, screenCoords.y, 0.1f); 
	SDL_RenderCopy(screenRenderer, planetTexture, nullptr, &dest); 

	// Update screen
	SDL_RenderPresent(screenRenderer);

}

SDL_Texture*  GravityWellScene::loadImage(const char* textureFile)
{
	// The following is a typical chunk of code for creating 
	// a texture in SDL
	
	// The final texture
	SDL_Texture* newTexture = nullptr;

	// Load image at specified path
	SDL_Surface* loadedSurface = IMG_Load(textureFile);
	if (!loadedSurface)
	{
		cout << "Unable to load image " << textureFile <<
			"! SDL_image Error: " << IMG_GetError() << endl;
	}
	else
	{
		// Create texture from surface pixels
		newTexture = SDL_CreateTextureFromSurface(screenRenderer, loadedSurface);
		if (!newTexture)
		{
			cout << "Unable to create texture " << textureFile <<
				"! SDL Error: " << SDL_GetError() << endl;
		}

		// Get rid of old loaded surface
		SDL_FreeSurface(loadedSurface);
	}

	return newTexture;
}

SDL_Rect  GravityWellScene::scale(SDL_Texture* objectTexture, int start_x, int start_y, float scale) {

	// Get the size of the input texture in pixels
	SDL_Point size;
	SDL_QueryTexture(objectTexture, nullptr, nullptr, &size.x, &size.y);
	SDL_Rect dest = { start_x, start_y, size.x * scale, size.y * scale};
	return dest;
}

void  GravityWellScene::OnDestroy() {
	// Free loaded images.
	SDL_DestroyTexture(backgroundTexture);
	SDL_DestroyTexture(planetTexture);
	SDL_DestroyTexture(starTexture);
	SDL_DestroyTexture(star2Texture);
	backgroundTexture = nullptr;
	planetTexture = nullptr;
	starTexture = nullptr;
	star2Texture = nullptr;


	// Destroy the renderer.
	if (screenRenderer) {
		SDL_DestroyRenderer(screenRenderer);
		screenRenderer = nullptr;
	}
}

 GravityWellScene::~ GravityWellScene() {
	cout << "deleting child class:  GravityWellScene." << endl;
	delete background;
	delete planet; 
	delete star;
	delete star2;
}