#include <stdio.h>
#include <math.h>
#include "../include/gui.h"
#include "../include/gui_utils.h"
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
    double xBottom = 0;
    double xTop = 0;
    double biggest = fabs(x1);
    if (fabs(y1) > biggest)
        biggest = fabs(y1);
    if (fabs(x2) > biggest)
        biggest = fabs(x2);
    if (fabs(y2) > biggest)
        biggest = fabs(y2);

    double scale = (OriginX * 0.9) / biggest;

    LineStatus status = ANGLE;
    if (x1 == x2)
    {
        xBottom = xTop = x1;
        yLeft = yRight = y1;
        status = PERPENDICULAR;
    }
    else if (y1 == y2)
    {
        xBottom = xTop = x1;
        yLeft = yRight = y1;
        status = PARALLEL;
    }
    else
    {
        m = (y2 - y1) / (x2 - x1);
        b = y1 - (m * x1);
        xBottom = -OriginX / scale;
        xTop = OriginX / scale;
        yLeft = (m * xBottom) + b;
        yRight = (m * xTop) + b;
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

        // Draw the grid
        SDL_SetRenderDrawColor(ren, 61, 61, 61, 255);
        double step = niceStep(50 / scale);
        for (int k = 0; k * step * scale < OriginX; k++)
        {
            int px = toScreenX(k * step, OriginX, scale);
            int nx = toScreenX(-k * step, OriginX, scale);
            SDL_RenderDrawLine(ren, px, 0, px, HEIGHT);
            SDL_RenderDrawLine(ren, nx, 0, nx, HEIGHT);
        }
        for (int k = 0; k * step * scale < OriginY; k++)
        {
            int py = toScreenY(k * step, OriginY, scale);
            int ny = toScreenY(-k * step, OriginY, scale);
            SDL_RenderDrawLine(ren, 0, py, WIDTH, py);
            SDL_RenderDrawLine(ren, 0, ny, WIDTH, ny);
        }

        // Draw the Axis
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        SDL_RenderDrawLine(ren, 0, (int)(HEIGHT / 2), WIDTH, (int)(HEIGHT / 2)); // X Axis
        SDL_RenderDrawLine(ren, (int)(WIDTH / 2), 0, (int)(WIDTH / 2), HEIGHT);  // Y Axis

        // Draw the labels
        SDL_SetRenderDrawColor(ren, 170, 170, 170, 255);
        char buf[32];
        int px = 2;

        drawText(ren, "0", OriginX + 4, OriginY + 4, px);

        for (int k = 1; k * step * scale < OriginX; k++)
        {
            formatNum(buf, sizeof buf, k * step, step);
            drawText(ren, buf, toScreenX(k * step, OriginX, scale) - textWidth(buf, px) / 2, OriginY + 4, px);

            formatNum(buf, sizeof buf, -k * step, step);
            drawText(ren, buf, toScreenX(-k * step, OriginX, scale) - textWidth(buf, px) / 2, OriginY + 4, px);
        }

        for (int k = 1; k * step * scale < OriginY; k++)
        {
            formatNum(buf, sizeof buf, k * step, step);
            drawText(ren, buf, OriginX - textWidth(buf, px) - 4, toScreenY(k * step, OriginY, scale) - (5 * px) / 2, px);

            formatNum(buf, sizeof buf, -k * step, step);
            drawText(ren, buf, OriginX - textWidth(buf, px) - 4, toScreenY(-k * step, OriginY, scale) - (5 * px) / 2, px);
        }

        // Draw the Line.
        SDL_SetRenderDrawColor(ren, 0, 0, 255, 255);
        if (status == PERPENDICULAR)
        {
            SDL_RenderDrawLine(ren, toScreenX(xBottom, OriginX, scale), 0, toScreenX(xTop, OriginX, scale), HEIGHT);
        }
        else if (status == PARALLEL)
        {
            SDL_RenderDrawLine(ren, 0, toScreenY(yLeft, OriginY, scale), WIDTH, toScreenY(yRight, OriginY, scale));
        }
        else
        {
            SDL_RenderDrawLine(ren, 0, toScreenY(yLeft, OriginY, scale), WIDTH, toScreenY(yRight, OriginY, scale));
        }

        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}