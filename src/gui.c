#include <stdio.h>
#include "../include/gui.h"
#include "../include/types.h"

static const int Height = 500;
static const int Width = 500;

int Graph(double x1, double y1, double x2, double y2)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *win = SDL_CreateWindow("Operation Research", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Width, Height, 0);
    if (!win)
    {
        printf("Create Window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren)
    {
        printf("Renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    double m = 0;
    double y = 0;
    double x = 0;
    LineStatus status = ANGLE;
    if (x1 == x2)
    {
        x = x1;
        y = y1;
        status = PERPENDICULAR;
    }
    else if (y1 == y2)
    {
        x = x1;
        y = y1;
        status = PARALLEL;
    }
    else
    {
        m = (y2 - y1) / (x2 - x1);
        y = y1 - (m * x1);
        x = x1 - (y1 / m);
    }

    int running = 1;
    while (running)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
        }

        SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
        SDL_RenderClear(ren);

        SDL_SetRenderDrawColor(ren, 255, 255, 255, 0);
        SDL_RenderDrawLine(ren, 0, (int)(Height / 2), Width, (int)(Height / 2)); // X Axis
        SDL_RenderDrawLine(ren, (int)(Width / 2), 0, (int)(Width / 2), Height);  // Y Axis

        SDL_SetRenderDrawColor(ren, 0, 0, 255, 0);

        if (status == PERPENDICULAR)
        {
            if (x > 0)
            {
                SDL_RenderDrawLine(ren, Width - x, 0, Width - x, Height);
            }
            else
            {
                SDL_RenderDrawLine(ren, -x, 0, -x, Height);
            }
        }
        else if (status == PARALLEL)
        {
            if (y > 0)
            {
                SDL_RenderDrawLine(ren, 0, y, Width, y);
            }
            else
            {
                SDL_RenderDrawLine(ren, 0, Height - y, Width, Height - y);
            }
        }
        else
        {
            if (m > 0)
            {
                SDL_RenderDrawLine(ren, 0, Height - y, Width - x, 0);
            }
            else
            {
                SDL_RenderDrawLine(ren, Width, Height - y, x, 0);
            }
        }

        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}