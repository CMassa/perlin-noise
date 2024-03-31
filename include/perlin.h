#pragma once

class Perlin {

    int permutation[512];

    public:
        Perlin();
        ~Perlin();
        double perlin(double x, double y, double z);

    private:
        double fade(double t);
        double lerp(double t, double a, double b);
        double grad(int hash, double x, double y, double z);
};