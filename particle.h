#ifndef PARTICLE_H
#define PARTICLE_H

struct Particle
{
   double x,y,vx,vy,mass,radius;
   Particle(double x, double y, double vx, double vy, double mass, double radius)
    : x(x), y(y), vx(vx), vy(vy), mass(mass), radius(radius) {}
};

















#endif