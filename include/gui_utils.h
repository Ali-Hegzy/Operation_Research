#ifndef GUI_UTILS
#define GUI_UTILS
#include <string.h>
#include "SDL2/SDL.h"
#include "types.h"

int glyphIndex(char c);

int textWidth(const char *s, int px);

void drawText(SDL_Renderer *ren, const char *s, int x, int y, int px);

double niceStep(double raw);

void formatNum(char *buf, size_t n, double v, double step);

int toScreenX(double x, int OriginX, double scale);

int toScreenY(double y, int OriginY, double scale);

void linesStaging(Line *lines, PointXY *points, int length, int OriginX, double scale);

#endif