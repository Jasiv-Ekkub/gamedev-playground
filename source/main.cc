#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "game.hh"

constexpr int screen_width  = 1440;
constexpr int screen_height = 720;
constexpr int padding = 50;

typedef struct {
    SDL_Window   *window         = nullptr;
    SDL_Renderer *renderer       = nullptr;
    uint64_t      tick           = 0;
    Game          game           {};
    const bool   *keyboard_state = nullptr;
} context_t;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Pong SDL", "1.0", "com.playground.pong-sdl");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    static context_t context{};
    *appstate = &context;
    context.keyboard_state = SDL_GetKeyboardState(nullptr);

    if(!SDL_CreateWindowAndRenderer("playground/pong-sdl", screen_width, screen_height, 0, &context.window, &context.renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(context.renderer, screen_width, screen_height, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    SDL_srand(1234);
    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppIterate(void *appstate)
{
    context_t &context = *static_cast<context_t*>(appstate);

    uint64_t tick_new = SDL_GetTicksNS();
    float delta_time = static_cast<float>(tick_new - context.tick) / 1000000000;
    
    context.game.update(delta_time, context.keyboard_state);

    SDL_SetRenderDrawColor(context.renderer, 0x00, 0x00, 0x00, 0xff);
    SDL_RenderClear(context.renderer);

    SDL_SetRenderDrawColor(context.renderer, 0xff, 0xff, 0xff, 0xff);
    context.game.draw(context.renderer);

    SDL_RenderDebugTextFormat(context.renderer, 10, 10, "delta_time: %f", delta_time);
    SDL_RenderPresent(context.renderer);
    
    uint64_t tick_delayed = SDL_GetTicksNS() - context.tick;
    if(tick_delayed < 999999)
        SDL_DelayNS(999999 - tick_delayed);

    context.tick = tick_new;
    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if(event->type == SDL_EVENT_QUIT)
        return SDL_APP_SUCCESS;

    return SDL_APP_CONTINUE;
}


void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
}
