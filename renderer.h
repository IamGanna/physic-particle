#ifndef RENDERER_H
#define RENDERER_H
#define _USE_MATH_DEFINES
#include <cmath>
#include <glad/glad.h>
#include <GLFW/glfw3.h>



const int CIRCLE_SEGMENTS = 20;

// draw a filled circle at (cx, cy) with radius r
// all values in normalized coords: x in [0, W] mapped to [-1, 1]
void drawCircle(float cx, float cy, float r, float boxW, float boxH) {
    // convert to OpenGL coords (-1 to 1)
    float nx = (cx / boxW) * 2.0f - 1.0f;
    float ny = (cy / boxH) * 2.0f - 1.0f;
    float rx = (r / boxW) * 2.0f;
    float ry = (r / boxH) * 2.0f;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(nx, ny); // center
    for (int i = 0; i <= CIRCLE_SEGMENTS; i++) {
        float angle = 2.0f * 3.14159265358979323846  * i / CIRCLE_SEGMENTS;
        glVertex2f(nx + rx * cos(angle), ny + ry * sin(angle));
    }
    glEnd();
}

#endif