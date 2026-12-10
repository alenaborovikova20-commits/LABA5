#pragma once
#include <cmath>
#include <random>

using namespace std;

struct Gradient {
	double x, y;};

class Perlin {
	public:
	Gradient grid[256][256];
	double frequency = 1.0;

	Perlin(unsigned int seed) {
		mt19937 gen(seed);
		uniform_real_distribution<double> angle(0, 6.283185307179586);
		frequency = 0.5 + log10(1.0 + seed);
		for (int y = 0; y < 256; y++) {
			for (int x = 0; x < 256; x++) {
				double a = angle(gen);
				grid[y][x] = {cos(a), sin(a)};
			}
		}
	}

	double Smooth(double t) const {
		return t*t*t*(10 + t*(-15 + 6*t));
	}

	double Mix(double a, double b, double t) const {
		return a + (b - a)*t;
	}

	double Dot(int x, int y, double dx, double dy) const {
		const Gradient& g = grid[y & 255][x & 255];
		return g.x*dx + g.y*dy;
	}

	double Noise(double x, double y) const {
		int ix = floor(x), iy = floor(y);
		double dx = x - ix, dy = y - iy;
		double a = Mix(Dot(ix, iy, dx, dy), Dot(ix + 1, iy, dx - 1, dy), Smooth(dx));
		double b = Mix(Dot(ix, iy + 1, dx, dy - 1), Dot(ix + 1, iy + 1, dx - 1, dy - 1), Smooth(dx));
		return Mix(a, b, Smooth(dy));
	}

	double Sample(double x, double y) const {
		return (Noise(x, y) + 0.5*Noise(2*x, 2*y) + 0.25*Noise(4*x, 4*y))/1.75;
	}
};
