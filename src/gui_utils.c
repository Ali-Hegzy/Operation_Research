#include "../include/gui_utils.h"

const unsigned char FONT[12][5] = {
    {7, 5, 5, 5, 7}, {2, 6, 2, 2, 7}, {7, 1, 7, 4, 7}, {7, 1, 7, 1, 7}, {5, 5, 7, 1, 1},
    {7, 4, 7, 1, 7},
    {7, 4, 7, 5, 7},
    {7, 1, 1, 1, 1},
    {7, 5, 7, 5, 7},
    {7, 5, 7, 1, 7},
    {0, 0, 7, 0, 0},
    {0, 0, 0, 0, 2}
};

int glyphIndex(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c == '-')
        return 10;
    if (c == '.')
        return 11;
    return -1;
}

int textWidth(const char *s, int px) { return (int)strlen(s) * 4 * px - px; }

void drawText(SDL_Renderer *ren, const char *s, int x, int y, int px)
{
    for (; *s; s++)
    {
        int g = glyphIndex(*s);
        if (g >= 0)
        {
            for (int row = 0; row < 5; row++)
                for (int col = 0; col < 3; col++)
                    if (FONT[g][row] & (1 << (2 - col)))
                    {
                        SDL_Rect r = {x + col * px, y + row * px, px, px};
                        SDL_RenderFillRect(ren, &r);
                    }
        }
        x += 4 * px;
    }
}

double niceStep(double raw)
{
    double p = pow(10, floor(log10(raw)));
    double f = raw / p;
    double n = f < 1.5 ? 1 : f < 3.5 ? 2
                         : f < 7.5   ? 5
                                     : 10;
    return n * p;
}

void formatNum(char *buf, size_t n, double v, double step)
{
    int dec = (step < 1) ? (int)ceil(-log10(step) - 1e-9) : 0;
    snprintf(buf, n, "%.*f", dec, v);
}

int toScreenX(double x, int OriginX, double scale) { return OriginX + (int)(x * scale); }
int toScreenY(double y, int OriginY, double scale) { return OriginY - (int)(y * scale); }
