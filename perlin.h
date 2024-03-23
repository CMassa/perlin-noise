#pragma once

class Perlin {

    int permutation[];

    public:
        Perlin();
        ~Perlin();

    private:
        double fade(double t);
        double lerp(double t, double a, double b);
        double grad(int hash, double x, double y, double z);
        double perlin(double x, double y, double z);
};