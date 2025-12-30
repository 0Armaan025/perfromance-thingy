#include "App.h"
#include "SystemInfo.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <iostream>

using namespace std;

bool App::init() {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
    cout << "sdl error: " << SDL_GetError() << endl;
    return false;
  }

  window = SDL_CreateWindow("some performance thingy", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, 800, 600,
                            SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  if (!window || !renderer) {
    cout << "sdl error: " << SDL_GetError() << endl;
    return false;
  }

  perfFreq = SDL_GetPerformanceFrequency();
  // returns a uint64, and a platform-specific count per second, i think i'll
  // also get the performance counter and the os thingy

  for (int i = 0; i < MAX_FRAMES; i++) {
    frameTimes[i] = 0.0;
  }

  string osPlatform = SDL_GetPlatform();

  cout << osPlatform << endl;
  osPlatform = to_string(SDL_GetSystemRAM());

  cout << osPlatform << endl;

  SystemInfo sys;
  std::cout << "CPU: " << sys.getCPUModel() << "\n";
  std::cout << "Cores: " << sys.getCPUCoreCount() << "\n";
  std::cout << "RAM total: " << sys.getTotalRAMMB() << " MB\n";
  std::cout << "RAM free: " << sys.getFreeRAMMB() << " MB\n";
  std::cout << "This process: " << sys.getProcessMemoryMB() << " MB\n";

  for (int pid : sys.getRunningPIDs()) {
    std::cout << pid << " -> " << sys.getProcessName(pid)
              << sys.getProcessMemoryMB(pid) << " ---------------  " << "\n";
  }
  return true;
}

void App::run() {
  while (running) {
    frameStart = SDL_GetPerformanceCounter(); // we checked this just now lolll
    // starting of the loop, we get the timestamp (very precise, cpu counter)

    handleEvents();
    update();
    render();

    frameEnd = SDL_GetPerformanceCounter();
    // get back the timestamp aka stoppping our stopwatch

    frameTimeMs = (frameEnd - frameStart) * 1000.0 / perfFreq;
    // getting time passed and converting to the milliseconds

    // Now we WILL BE USING CIRCULAR RING BUFFER TECHNIQUE HEHEHEEHHEEH
    // it uses fifo and good for memeory stuff
    frameTimes[frameIndex] = frameTimeMs;
    frameIndex = (frameIndex + 1) % MAX_FRAMES;

    // what is this logic bro, gpt help for good, coz this memory stuff is weird
    // THIS IS THE END -----------------------------------------------

    // now we will add this new frametime to fpstimer
    fpsTimer += frameTimeMs;
    frameCount++;

    if (fpsTimer >= 1000.0) {
      fps = frameCount * 1000.0 / fpsTimer;
      frameCount = 0;
      fpsTimer = 0.0;
    }

    // Reduced log frequency to avoid spamming the console
    if (frameCount == 0 && fps > 0) {
      SDL_Log("FPS: %.2f | Frame Time: %.2f ms", fps, frameTimeMs);
    }
  }
}

void App::shutdown() {
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void App::handleEvents() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT) {
      running = false;
    }

    if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_F3) {
      showProfiler = !showProfiler;
    }
  }
}

void App::update() {
  // Small delay to simulate work/prevent 100% CPU usage
  SDL_Delay(10);
}

void App::render() {
  // now we will just use a bunch of rects to create a graph
  const int graphX = 20;
  const int graphY = 150;
  const int graphHeight = 80;

  // Background color: Dark Slate (Easier on eyes than pure green)
  SDL_SetRenderDrawColor(renderer, 20, 20, 25, 255);
  SDL_RenderClear(renderer);

  if (showProfiler) {
    // Draw an overlay background for the profiler
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 180);
    SDL_Rect bg = {graphX - 5, graphY - graphHeight - 5, MAX_FRAMES + 10,
                   graphHeight + 10};
    SDL_RenderFillRect(renderer, &bg);

    for (int i = 0; i < MAX_FRAMES; i++) {
      // This logic ensures the graph "scrolls" correctly
      int idx = (frameIndex + i) % MAX_FRAMES;
      double ft = frameTimes[idx];

      // Scale the bar: 1ms = 2 pixels height
      int barHeight = (int)(ft * 2.0);
      if (barHeight > graphHeight)
        barHeight = graphHeight;

      // Determine color based on performance
      if (ft > 20.0) // Red if > 20ms (approx < 50fps)
        SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
      else if (ft > 16.67) // Yellow if > 16.6ms (dropped below 60fps)
        SDL_SetRenderDrawColor(renderer, 255, 200, 0, 255);
      else // Green for smooth sailing
        SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);

      // Draw the vertical line for this frame
      SDL_RenderDrawLine(renderer, graphX + i, graphY, graphX + i,
                         graphY - barHeight);
    }

    // Draw a 60FPS target line (16.6ms) for reference
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 100);
    int targetLineY = graphY - (int)(16.67 * 2.0);
    SDL_RenderDrawLine(renderer, graphX, targetLineY, graphX + MAX_FRAMES,
                       targetLineY);
  }

  SDL_RenderPresent(renderer);
}
