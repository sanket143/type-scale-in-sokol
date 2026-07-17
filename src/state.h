#include <SDL3/SDL.h>

class AppState {
public:
  AppState();

  int m_width;
  int m_height;
  SDL_Window *m_windowHandle;
};
