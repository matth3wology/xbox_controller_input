#include <SDL2/SDL.h>
#include <iostream>

int main(int argc, char *argv[]) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) < 0) {
    std::cerr << "Failed to initialize SDL: " << SDL_GetError() << std::endl;
    return 1;
  }

  // Open the first available controller
  SDL_GameController *controller = nullptr;
  for (int i = 0; i < SDL_NumJoysticks(); ++i) {
    if (SDL_IsGameController(i)) {
      controller = SDL_GameControllerOpen(i);
      if (controller) {
        std::cout << "Opened controller: " << SDL_GameControllerName(controller)
                  << std::endl;
        break;
      }
    }
  }

  if (!controller) {
    std::cerr << "No game controller found!" << std::endl;
    SDL_Quit();
    return 1;
  }

  bool running = true;
  SDL_Event e;

  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) {
        running = false;
      } else if (e.type == SDL_CONTROLLERBUTTONDOWN) {
        std::cout << "Button pressed: " << (int)e.cbutton.button << std::endl;
      } else if (e.type == SDL_CONTROLLERBUTTONUP) {
        std::cout << "Button released: " << (int)e.cbutton.button << std::endl;
      } else if (e.type == SDL_CONTROLLERAXISMOTION) {
        // Axis values range from -32768 to 32767
        std::cout << "Axis " << (int)e.caxis.axis << " value: " << e.caxis.value
                  << std::endl;
      }
    }
    SDL_Delay(16); // ~60 fps polling
  }

  SDL_GameControllerClose(controller);
  SDL_Quit();
  return 0;
}
