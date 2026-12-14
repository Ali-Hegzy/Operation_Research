#include <stdio.h>
#include "../include/gui.h"
#include "../include/types.h"
#define HEIGHT 500
#define WIDTH 500

int Graph(double x1, double y1, double x2, double y2)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *win = SDL_CreateWindow("Operation Research", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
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

    int OriginX = WIDTH / 2;
    int OriginY = HEIGHT / 2;
    double m = 0;
    double b = 0;
    double yLeft = 0;
    double yRight = 0;
    double XIntercept = 0;
    LineStatus status = ANGLE;
    if (x1 == x2)
    {
        XIntercept = x1;
        yLeft = yRight = y1;
        status = PERPENDICULAR;
    }
    else if (y1 == y2)
    {
        XIntercept = x1;
        yLeft = yRight = y1;
        status = PARALLEL;
    }
    else
    {
        m = (y2 - y1) / (x2 - x1);
        b = y1 - (m * x1);
        yLeft = (m * -OriginX) + b;
        yRight = (m * OriginX) + b;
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

        SDL_SetRenderDrawColor(ren, 30, 30, 40, 255);
        SDL_RenderClear(ren);

        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        SDL_RenderDrawLine(ren, 0, (int)(HEIGHT / 2), WIDTH, (int)(HEIGHT / 2)); // X Axis
        SDL_RenderDrawLine(ren, (int)(WIDTH / 2), 0, (int)(WIDTH / 2), HEIGHT);  // Y Axis

        SDL_SetRenderDrawColor(ren, 0, 0, 255, 255);

        if (status == PERPENDICULAR)
        {
            SDL_RenderDrawLine(ren, OriginX + XIntercept, 0, OriginX + XIntercept, HEIGHT);
        }
        else if (status == PARALLEL)
        {
            SDL_RenderDrawLine(ren, 0, OriginY - yLeft, WIDTH, OriginY - yRight);
        }
        else
        {
            SDL_RenderDrawLine(ren, 0, OriginY - yLeft, 2 * OriginX, OriginY - yRight);
        }

        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}