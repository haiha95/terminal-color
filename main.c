#include <stdio.h>
#include <unistd.h>
#include <math.h>

int width = 20;
int height = 10;

void square() {
    int r_begin = 255, g_begin = 0, b_begin = 0;
    int r_end   = 0,   g_end   = 0, b_end = 255;
    for (int j = 0; j < height; j++) {
        for (int i = 0; i < width; i++) {
            // printf("%f\n", (float)i/n);
            float t = (float)i/width;
            int r = (1-t)*r_begin + t*r_end;
            int g = (1-t)*g_begin + t*g_end;
            int b = (1-t)*b_begin + t*b_end;
            printf("\033[38;2;%d;%d;%dm█", r, g, b);
        }
        printf("\n");
    }
    printf("\033[0m\n");
}

void triangle() {
    float x1 = 0.5;
    float y1 = height-0.5;
    float x2 = width-0.5;
    float y2 = height-0.5;
    float x3 = width*0.5;
    float y3 = 0.5;
    float detA = (x1-x3)*(y2-y3)-(y1-y3)*(x2-x3);
    int r1 = 255, g1 = 0,   b1 = 0;
    int r2 = 0,   g2 = 255, b2 = 0;
    int r3 = 0,   g3 = 0,   b3 = 255;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float u1 = ((y2-y3)*(x-x3)-(x2-x3)*(y-y3))/detA;
            float u2 = (-(y1-y3)*(x-x3) + (x1-x3)*(y-y3))/detA;
            float u3 = 1-u1-u2;
            if (!(0 <= u1 && u1 <= 1 &&
                0 <= u2 && u2 <= 1 &&
                0 <= u3 && u3 <= 1)) {
                printf(" ");
                continue;
            }
            int r = r1*u1+r2*u2+r3*u3;
            int g = g1*u1+g2*u2+g3*u3;
            int b = b1*u1+b2*u2+b3*u3;
            printf("\033[38;2;%d;%d;%dm█", r, g, b);
        }
        printf("\n");
    }
    printf("\033[0m\n");
}

void animate() {
    float step = 2*M_PI/3;
    float angle = 0.0;

    for (;;) {
        float x1 = cosf(angle+step*0)*width *0.5+width *0.5;
        float y1 = sinf(angle+step*0)*height*0.5+height*0.5;
        float x2 = cosf(angle+step*1)*width *0.5+width *0.5;
        float y2 = sinf(angle+step*1)*height*0.5+height*0.5;
        float x3 = cosf(angle+step*2)*width *0.5+width *0.5;
        float y3 = sinf(angle+step*2)*height*0.5+height*0.5;

        float detA = (x1-x3)*(y2-y3)-(y1-y3)*(x2-x3);
        int r1 = 255, g1 = 0,   b1 = 0;
        int r2 = 0,   g2 = 255, b2 = 0;
        int r3 = 0,   g3 = 0,   b3 = 255;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                float u1 = ((y2-y3)*(x-x3)-(x2-x3)*(y-y3))/detA;
                float u2 = (-(y1-y3)*(x-x3) + (x1-x3)*(y-y3))/detA;
                float u3 = 1-u1-u2;
                if (!(0 <= u1 && u1 <= 1 &&
                    0 <= u2 && u2 <= 1 &&
                    0 <= u3 && u3 <= 1)) {
                    printf(" ");
                    continue;
                }
                int r = r1*u1+r2*u2+r3*u3;
                int g = g1*u1+g2*u2+g3*u3;
                int b = b1*u1+b2*u2+b3*u3;
                printf("\033[38;2;%d;%d;%dm█", r, g, b);
            }
            printf("\n");
        }
        printf("\033[%dA", height); // Move up
        printf("\033[%dD", width); // Move left
        printf("\033[0m");

        angle += 0.01;
        usleep(16*1000);
    }
}

int main()
{
    // printf("\033[31;1;4mHello, World\n\033[0m"); // Red and underline
    // printf("\033[38;2;255;0;0mHello, World\n\033[0m"); // RGB 255,0,0
    // printf("\033[38;2;255;100;0mHello, World\n\033[0m"); // RGB 255,100,0

    // square();
    // triangle();
    animate();

    return 0;
}