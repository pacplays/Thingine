#include "fenster.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
uint32_t desat(uint32_t color, float factor);
void draw_square(struct fenster *f, int x, int y,int size, uint32_t color);
void putpixel(struct fenster *f, int x ,int y, uint32_t color);
void lineee(struct fenster *f, int x0, int y0, int x1, int y1, uint32_t color);
#define WIDTH 800
#define HEIGHT 600
int main(void)
{
    uint32_t buf[WIDTH * HEIGHT];
    struct fenster f = { .title = "3D", .width = WIDTH, .height = HEIGHT, .buf = buf };
    fenster_open(&f);
    while (fenster_loop(&f) == 0) {
        if (f.keys[27]) break; // Close when pressing ESC (ASCII 27)
        memset(buf, 0, sizeof(buf));
        putpixel(&f, 400, 300, 0x00FFFFFF);
        lineee(&f, 100, 100, 700, 700, 0x00ff0000);
        draw_square(&f, 200, 200, 100, 0xFFFFFFFF);
        draw_square(&f, 100, 100, 50, desat(0xFFFFFFFF, (float)(0.5f)));
    }
    fenster_close(&f);

    return 0;

}
void putpixel(struct fenster *f, int x ,int y, uint32_t color)
{
    if (x < 0 || x >= f->width || y<0 || y >= f->height)
        return;
    f->buf[y * f->width + x] = color;
}

void lineee(struct fenster *f, int x0, int y0, int x1, int y1, uint32_t color)
{
       int dx = abs(x1 - x0);
       int sx = x0 < x1 ? 1 : -1;
       int dy = -abs(y1 - y0);
       int steps = dx - dy ? dx : dy;
       float x_inc = dx / (float)steps;
       float y_inc = dy / (float)steps;
       int sy = y0 < y1 ? 1 : -1;
       int err = dx + dy;

       for (int i = 0; i <= steps; i++) {
                putpixel(f, x0, y0, color);


        if (err >= 0) {
            x0 += sx;
            err += dy;
        }
        if (err <= 0) {

            y0 += sy;
            err += dx;
        }
       }


}

void draw_square(struct fenster *f, int x, int y, int size, uint32_t color)
{
    for (int i = 0; i < size; i++) {
        putpixel(f, x+i, y, color);
        putpixel(f, x, y+i, color);
        putpixel(f, x+i, y+size-1, color);
        putpixel(f, x+size-1, y+i, color);
    }
}

void cube(struct fenster *f, int x, int y, int size, uint32_t color)
{  
    draw_square(f, x, y, size, color);
    draw_square(f, x/2, y/2, size/2, color);
}


uint32_t desat(uint32_t color, float factor) {
    if (factor < 0.0f) factor = 0.0f;
    if (factor > 1.0f) factor = 1.0f;
    uint8_t r = (color >> 24) & 0xFF;
    uint8_t g = (color >> 16) & 0xFF;
    uint8_t b = (color >> 8)  & 0xFF;
    uint8_t a = color & 0xFF;
    float gray = 0.299f * r + 0.587f * g + 0.114f * b;
    float dull_amount = factor * 0.7f; 
    float r_f = r + (gray - r) * dull_amount;
    float g_f = g + (gray - g) * dull_amount;
    float b_f = b + (gray - b) * dull_amount;
    float brightness = 1.0f - (factor * 0.8f); 
    r = (uint8_t)(r_f * brightness);
    g = (uint8_t)(g_f * brightness);
    b = (uint8_t)(b_f * brightness);
    return ((uint32_t)r << 24) | ((uint32_t)g << 16) | ((uint32_t)b << 8) | a;
} /// 100 lines yay!