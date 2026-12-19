#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "particle.h"
#include "grid.h"
#include "renderer.h"
using namespace std;

const double W = 40.0;
const double H = 30.0;
const double dt = 0.016;
const double RADIUS = 0.5;
int WIN_W = 1800;
int WIN_H = 1200;

vector<Particle> particles;

double randRange(double lo, double hi) {
    return lo + (double)rand() / RAND_MAX * (hi - lo);
}

void spawnAt(double worldX, double worldY) {
    double vx = randRange(-1, 1);
    double vy = randRange(-1, 1);
    double mass = randRange(0.5, 3.0);
    double radius = 0.3 + mass * 0.1;
    particles.push_back(Particle(worldX, worldY, vx, vy, mass, radius));
}

void mouseCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double mx, my;
        glfwGetCursorPos(window, &mx, &my);
        double worldX = (mx / WIN_W) * W;
        double worldY = ((WIN_H - my) / WIN_H) * H;
        spawnAt(worldX, worldY);
        cout << "Spawned! Total: " << particles.size() << endl;
    }
}

void wallBounce(Particle &p) {
    if (p.x - p.radius < 0)  { p.x = p.radius;     p.vx = -p.vx; }
    if (p.x + p.radius > W)  { p.x = W - p.radius;  p.vx = -p.vx; }
    if (p.y - p.radius < 0)  { p.y = p.radius;     p.vy = -p.vy; }
    if (p.y + p.radius > H)  { p.y = H - p.radius;  p.vy = -p.vy; }
}

void resolveCollision(Particle &a, Particle &b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double dist = sqrt(dx * dx + dy * dy);
    double minDist = a.radius + b.radius;

    if (dist < minDist && dist > 0.0001) {
        double nx = dx / dist;
        double ny = dy / dist;

        double overlap = minDist - dist;
        double total = a.mass + b.mass;
        a.x -= overlap * (b.mass / total) * nx;
        a.y -= overlap * (b.mass / total) * ny;
        b.x += overlap * (a.mass / total) * nx;
        b.y += overlap * (a.mass / total) * ny;

        double dvn = (a.vx - b.vx) * nx + (a.vy - b.vy) * ny;
        if (dvn > 0) {
            double imp = 2.0 * dvn / total;
            a.vx -= imp * b.mass * nx;
            a.vy -= imp * b.mass * ny;
            b.vx += imp * a.mass * nx;
            b.vy += imp * a.mass * ny;
        }
    }
}

void setColor(double mass) {
    if (mass < 1.0)      glColor3f(0.3f, 0.8f, 0.9f);
    else if (mass < 2.0) glColor3f(0.9f, 0.8f, 0.3f);
    else                 glColor3f(0.9f, 0.3f, 0.3f);
}

int main() {
    srand(time(0));

    cout << "Starting..." << endl;

    if (!glfwInit()) {
        cerr << "GLFW init failed" << endl;
        return -1;
    }
    cout << "GLFW ok" << endl;

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    WIN_W = mode->width;
    WIN_H = mode->height;
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Particle Sim", monitor, NULL);
    glfwSwapInterval(0.5); // enable vsync, locks to monitor refresh rate
    glfwMakeContextCurrent(window);
    glfwSetMouseButtonCallback(window, mouseCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cerr << "GLAD init failed" << endl;
        return -1;
    }
    cout << "GLAD ok" << endl;

    // start with 2 particles
    spawnAt(10, 15);
    spawnAt(30, 15);

    int frame = 0;
    glfwSetKeyCallback(window, [](GLFWwindow* w, int key, int, int action, int) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(w, true);
        });
    

    while (!glfwWindowShouldClose(window)) {
        
        glfwPollEvents();
        frame++;
        
        int N = particles.size();

        // find max radius for grid
        double maxR = RADIUS;
        for (int i = 0; i < N; i++) {
            if (particles[i].radius > maxR) maxR = particles[i].radius;
        }

        // 1. move
        for (int i = 0; i < N; i++) {
            particles[i].x += particles[i].vx * dt;
            particles[i].y += particles[i].vy * dt;
            particles[i].vx *=  0.9999;
            particles[i].vy *=  0.9999;

        }

        // 2. wall bounce
        for (int i = 0; i < N; i++) {
            wallBounce(particles[i]);
        }

        // 3. spatial grid collision
        Grid grid(W, H, maxR);
        grid.clear();
        for (int i = 0; i < N; i++) {
            grid.insert(i, particles[i].x, particles[i].y);
        }

        for (int i = 0; i < N; i++) {
            vector<int> nearby = grid.neighbors(particles[i].x, particles[i].y);
            for (int j : nearby) {
                if (j > i) {
                    resolveCollision(particles[i], particles[j]);
                }
            }
        }

        // 4. render
        glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // draw box border
        glColor3f(0.2f, 0.2f, 0.3f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(-1, -1);
        glVertex2f( 1, -1);
        glVertex2f( 1,  1);
        glVertex2f(-1,  1);
        glEnd();

        // draw particles
        for (int i = 0; i < N; i++) {
            setColor(particles[i].mass);
            drawCircle(particles[i].x, particles[i].y,
                       particles[i].radius, W, H);
        }

        glfwSwapBuffers(window);

        // print count every second
    }

    glfwTerminate();
    return 0;
}