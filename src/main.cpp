#include "App.h"

// i was surprised, tho it is working somehow and esepcially this char**
int main(int argc, char **argv) {
  App app;

  if (!app.init()) {
    return -1;
  }

  app.run();
  app.shutdown();

  return 0;
}
