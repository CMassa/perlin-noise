#include "../include/perlin.h"

Perlin::Perlin() {
    // Ken Perlin permutation from 0-255
    unsigned int basePermutation[] = { 
        151, 160, 137,  91,  90,  15, 131,  13, 201,  95,  96,  53, 194, 233,   7, 225,
        140,  36, 103,  30,  69, 142,   8,  99,  37, 240,  21,  10,  23, 190,   6, 148,
        247, 120, 234,  75,   0,  26, 197,  62,  94, 252, 219, 203, 117,  35,  11,  32,
        57, 177,  33,  88, 237, 149,  56,  87, 174,  20, 125, 136, 171, 168,  68, 175,
        74, 165,  71, 134, 139,  48,  27, 166,  77, 146, 158, 231,  83, 111, 229, 122,
        60, 211, 133, 230, 220, 105,  92,  41,  55,  46, 245,  40, 244, 102, 143,  54,
        65,  25,  63, 161,   1, 216,  80,  73, 209,  76, 132, 187, 208,  89,  18, 169,
        200, 196, 135, 130, 116, 188, 159,  86, 164, 100, 109, 198, 173, 186,   3,  64,
        52, 217, 226, 250, 124, 123,   5, 202,  38, 147, 118, 126, 255,  82,  85, 212,
        207, 206,  59, 227,  47,  16,  58,  17, 182, 189,  28,  42, 223, 183, 170, 213,
        119, 248, 152,   2,  44, 154, 163,  70, 221, 153, 101, 155, 167,  43, 172,   9,
        129,  22,  39, 253,  19,  98, 108, 110,  79, 113, 224, 232, 178, 185, 112, 104,
        218, 246,  97, 228, 251,  34, 242, 193, 238, 210, 144,  12, 191, 179, 162, 241,
        81,  51, 145, 235, 249,  14, 239, 107,  49, 192, 214,  31, 181, 199, 106, 157,
        184,  84, 204, 176, 115, 121,  50,  45, 127,   4, 150, 254, 138, 236, 205,  93,
        222, 114,  67,  29,  24,  72, 243, 141, 128, 195,  78,  66, 215,  61, 156, 180
    };

    // Initialize doubled permutation array
    for (int i = 0; i < 256; ++i) 
        permutation[256 + i] = permutation[i] = basePermutation[i];
}

Perlin::~Perlin() {}

double Perlin::octave(double x, double y, double z, int octaves, double persistence) {
    double total = 0;
    double frequency = 1;
    double amplitude = 1;
    double maxValue = 0;
    for (auto i = 0; i < octaves; ++i) {
        double noise = perlin(x * frequency, y * frequency, z * frequency);
        total += noise * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= 2;
    }
    return total / maxValue;
}


double Perlin::fade(double t) {
    // 6t^5 - 15t^4 + 10t^3
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

double Perlin::lerp(double t, double a, double b) {
    return a + t * (b - a);
}

double Perlin::grad(int hash, double x, double y, double z) {
    int h = hash & 15; // Get four LSB of hash (0b1111)
    
    double u = h < 8 ? x : y; // Check if first MSB is zero (0b1000)

    double v;
    if (h < 4) v = y;                       // Check if two MSB are zero (0b0100)
    else if (h == 12 || h == 14) v = x;     // Check if two MSB are one (0b1100 / 0b1110)
    else v = z;                             // Two MSB are different from each other

    // Negate u and v depending on two LSB (0b0001 / 0b0010) and sum them
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v); 
}

double Perlin::perlin(double x, double y, double z) {
    // Find unit cube
    int xi = (int) floor(x) & 255,
        yi = (int) floor(y) & 255,
        zi = (int) floor(z) & 255;

    // Find relative of point in cube
    double xf = x - floor(x),
        yf = y - floor(y),
        zf = z - floor(z);

    // Get faded curves
    double u = fade(xf),
        v = fade(yf),
        w = fade(zf);

    int a  = permutation[xi]     + yi,
        aa = permutation[a]      + zi,
        ab = permutation[a + 1]  + zi,
        b  = permutation[xi + 1] + yi,
        ba = permutation[b]      + zi,
        bb = permutation[b + 1]  + zi;

    return lerp(w,
                lerp(v, 
                    lerp(u, 
                        grad(permutation[aa], xf,   yf, zf),
                        grad(permutation[ba], xf-1, yf, zf)
                    ),
                    lerp(u,
                        grad(permutation[ab], xf,   yf-1, zf),
                        grad(permutation[bb], xf-1, yf-1, zf)
                    )
                ),
                lerp(v,
                    lerp(u,
                        grad(permutation[aa + 1], xf,   yf, zf-1),
                        grad(permutation[ba + 1], xf-1, yf, zf-1)
                    ),
                    lerp(u,
                        grad(permutation[ab + 1], xf,   yf-1, zf-1),
                        grad(permutation[bb + 1], xf-1, yf-1, zf-1)
                    )
                )
            );
}