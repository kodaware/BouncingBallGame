#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>

const std::string WINDOW_TITLE = "Bouncing Ball"; // window title
const int WINDOW_WIDTH = 1024;	 // window width in pixels
const int WINDOW_HEIGHT = 768;	 // window height in pixels
const float BALL_RADIUS = 20.0f; // half the ball's width/height in pixels
const float BALL2_RADIUS = 20.0f; // half the ball's width/height in pixels

int main(int argc, char* argv[])
{
	// Initialize SDL
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
		return 1;
	}

	SDL_Window* window = SDL_CreateWindow(
		WINDOW_TITLE.c_str(), 
		WINDOW_WIDTH, WINDOW_HEIGHT, 
		0 // flags: 0 means a plain default window
	);
	if (!window)
	{
		SDL_Log("Failed to create window: %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
	if (!renderer)
	{
		SDL_Log("Failed to create renderer: %s", SDL_GetError());
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	// -------------------------
	// First ball (your original)
	// -------------------------
	float ballX = WINDOW_WIDTH / 2.0f;  // start the ball in the middle of the window horizontally
	float ballY = WINDOW_HEIGHT / 2.0f; // start the ball in the middle of the window vertically
	float ballVelX = 300.0f; // pixels per second, positive means moving right
	float ballVelY = 250.0f; // pixels per second, positive means moving down

	// -------------------------
	// Second ball (new)
	// -------------------------
	float ball2X = 300;  // start the ball in the middle of the window horizontally
	float ball2Y = 200; // start the ball in the middle of the window vertically
	float ball2VelX = -150.0f; // pixels per second, positive means moving right
	float ball2VelY = 125.0f; // pixels per second, positive means moving down

	Uint64 lastTime = SDL_GetTicks(); // get the current time in milliseconds

	bool running = true;
	SDL_Event event;

	while (running)
	{
		// -- Events --
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				running = false;
			}
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
			{
				running = false;
			}
		}

		// -- Delta time --
		Uint64 now = SDL_GetTicks();
		float deltaTime = (now - lastTime) / 1000.0f; // seconds
		lastTime = now;

		// -------------------------
		// Update first ball
		// -------------------------
		// Update the ball's position
		ballX += ballVelX * deltaTime;
		ballY += ballVelY * deltaTime;

		// Left wall
		if (ballX - BALL_RADIUS < 0)
		{
			ballX = BALL_RADIUS;
			ballVelX = -ballVelX; // reverse X velocity
		}
		// Right wall
		if (ballX + BALL_RADIUS > WINDOW_WIDTH)
		{
			ballX = WINDOW_WIDTH - BALL_RADIUS;
			ballVelX = -ballVelX; // reverse X velocity
		}
		// Top wall
		if (ballY - BALL_RADIUS < 0)
		{
			ballY = BALL_RADIUS;
			ballVelY = -ballVelY; // reverse Y velocity
		}
		// Bottom wall
		if (ballY + BALL_RADIUS > WINDOW_HEIGHT)
		{
			ballY = WINDOW_HEIGHT - BALL_RADIUS;
			ballVelY = -ballVelY; // reverse Y velocity
		}

		// -------------------------
		// Update second ball
		// -------------------------
		// Update the ball's position
		ball2X += ball2VelX * deltaTime;
		ball2Y += ball2VelY * deltaTime;

		// Left wall
		if (ball2X - BALL2_RADIUS < 0)
		{
			ball2X = BALL2_RADIUS;
			ball2VelX = -ball2VelX; // reverse X velocity
		}
		// Right wall
		if (ball2X + BALL2_RADIUS > WINDOW_WIDTH)
		{
			ball2X = WINDOW_WIDTH - BALL2_RADIUS;
			ball2VelX = -ball2VelX; // reverse X velocity
		}
		// Top wall
		if (ball2Y - BALL2_RADIUS < 0)
		{
			ball2Y = BALL2_RADIUS;
			ball2VelY = -ball2VelY; // reverse Y velocity
		}
		// Bottom wall
		if (ball2Y + BALL2_RADIUS > WINDOW_HEIGHT)
		{
			ball2Y = WINDOW_HEIGHT - BALL2_RADIUS;
			ball2VelY = -ball2VelY; // reverse Y velocity
		}

		// -- Display --
		// Clear the screen
		SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255); // dark grey
		SDL_RenderClear(renderer);

		// Draw the first ball as a red square
		SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // red
		SDL_FRect ballRect = { 
			ballX - BALL_RADIUS, 
			ballY - BALL_RADIUS, 
			BALL_RADIUS * 2.0f, 
			BALL_RADIUS * 2.0f 
		};
		SDL_RenderFillRect(renderer, &ballRect);

		// Draw the second ball as a blue square
		SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // blue
		SDL_FRect ball2Rect = { 
			ball2X - BALL2_RADIUS, 
			ball2Y - BALL2_RADIUS, 
			BALL2_RADIUS * 2.0f, 
			BALL2_RADIUS * 2.0f 
		};
		SDL_RenderFillRect(renderer, &ball2Rect);

		// Present the rendered frame
		SDL_RenderPresent(renderer);

		// Delay to limit frame rate (optional)
		SDL_Delay(16); // ~60 FPS
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}