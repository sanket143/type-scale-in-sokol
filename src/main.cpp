#include "state.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <bgfx/bgfx.h>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>

void initBgfx(AppState *state) {
  bgfx::Init init;
  // init.type = args.m_type;
  // init.vendorId = args.m_pciId;
  init.platformData.nwh = (void *)"#canvas";
  init.resolution.width = state->m_width;
  init.resolution.height = state->m_height;
  // init.resolution.reset = m_reset;

  bgfx::init(init);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  switch (event->type) {
  case SDL_EVENT_QUIT: {
    SDL_Quit();
  }
  case SDL_EVENT_KEY_DOWN:
    if (event->key.key == SDLK_ESCAPE) {

      SDL_Quit();
      return SDL_APP_SUCCESS;
    }
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppInit(void **state, int argc, char *argv[]) {
  AppState *as = new AppState();
  initBgfx(as);

  SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");

  if (!SDL_SetAppMetadata("Kenny gamejam", "0.0.0", "me.sanket143.kenney")) {
    return SDL_APP_FAILURE;
  }
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    return SDL_APP_FAILURE;
  }

  SDL_CreateWindow("sanket143", 640, 480, 0);

  *state = as;

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {}

void SDL_AppQuit(void *appstate, SDL_AppResult result) { SDL_Quit(); }
