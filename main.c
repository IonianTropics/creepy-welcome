/**
 * @file main.c
 * @brief Shakey text demo with sound
 * @author Io Bowie
 * @copyright Copyright (C) 2025 by Io Bowie. MIT License.
**/


#include <stdlib.h>

#include <SDL3/SDL.h>


SDL_Window *window;
SDL_Renderer *renderer;
SDL_AudioStream *stream;
SDL_AudioSpec *spec;
SDL_Event event;
Uint8 *audio_buf;
Uint32 audio_len;
bool done = false;
float x = 110;
float y = 110;
const char *str = "WELCOME...";
int timer = 0;
int j = 0;


int main() {
    #pragma region INIT

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("Error: %s", SDL_GetError());
        return EXIT_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer(
        "Creepy Welcome",
        680, 480,
        SDL_WINDOW_RESIZABLE,
        &window,
        &renderer
    )) {
        SDL_Log("Error: %s", SDL_GetError());
        return EXIT_SUCCESS;
    }

    if (!SDL_SetRenderLogicalPresentation(
        renderer,
        320, 240,
        SDL_LOGICAL_PRESENTATION_STRETCH
    )) {
        SDL_Log("Error: %s", SDL_GetError());
        return EXIT_SUCCESS;
    }

    spec = (SDL_AudioSpec *)SDL_calloc(1, sizeof(SDL_AudioSpec));
    if (!SDL_LoadWAV("./FGM 34.wav", spec, &audio_buf, &audio_len)) {
        SDL_Log("Error: %s", SDL_GetError());
        return EXIT_SUCCESS;
    }

    stream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        spec,
        NULL, NULL
    );
    if (stream == NULL) {
        SDL_Log("Error: %s", SDL_GetError());
        return EXIT_SUCCESS;
    }

    if (!SDL_ResumeAudioStreamDevice(stream)) {
        SDL_Log("Error: %s", SDL_GetError());
        return EXIT_SUCCESS;
    }

    #pragma endregion INIT

    while (!done) {
        #pragma region EVENTS

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
        }

        #pragma endregion EVENTS

        #pragma region UPDATE

        timer += 1;

        if (timer % 3000 == 0 && j < 10) {
            j += 1;
        }

        #pragma endregion UPDATE

        #pragma region PLAYBACK
        
        if (timer % 3000 == 0 && j < 8) {
            SDL_PutAudioStreamData(stream, audio_buf, audio_len);
        }

        #pragma endregion PLAYBACK

        #pragma region RENDER

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 0xff, 0xff, 0xff, SDL_ALPHA_OPAQUE);


        for (int i = 0; i < j; i += 1) {
            SDL_RenderDebugTextFormat(
                renderer,
                (x + i * 10) + SDL_randf(),
                y + SDL_randf(),
                "%c", str[i]
            );
        }

        SDL_RenderPresent(renderer);

        #pragma endregion RENDER
    }

    #pragma region QUIT

    SDL_free(spec);
    SDL_DestroyAudioStream(stream);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    #pragma endregion QUIT

    return EXIT_SUCCESS;
}
