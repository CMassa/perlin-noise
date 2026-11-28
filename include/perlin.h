#pragma once
#include <iostream>
#include <cmath>

class Perlin {

    unsigned int permutation[512];

    public:
        Perlin();
        ~Perlin();
        double octave(double x, double y, double z, int octaves, double persistence);

    private:
        double perlin(double x, double y, double z);
        double fade(double t);
        double lerp(double t, double a, double b);
        double grad(int hash, double x, double y, double z);
};