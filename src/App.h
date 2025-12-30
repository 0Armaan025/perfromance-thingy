#pragma once
#include <SDL2/SDL.h>
#include <cstdint>

class App {
public:
  bool init();
  void run();
  void shutdown();

private:
  void handleEvents();
  void update();
  void render();

private:
  SDL_Window *window = nullptr;
  SDL_Renderer *renderer = nullptr;
  bool running = true;

  // timing
  //

  uint64_t perfFreq = 0;
  uint64_t frameStart = 0;
  uint64_t frameEnd = 0;

  double frameTimeMs = 0.0;

  double fps = 0.0;
  double fpsTimer = 0.0;
  int frameCount = 0;

  bool showProfiler = true;

  static const int MAX_FRAMES =
      120; // make sure we use static stuff if we keep it in memory
  double frameTimes[MAX_FRAMES]; // array of doubles
  int frameIndex = 0;
};
