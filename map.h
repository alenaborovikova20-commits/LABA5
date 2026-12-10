#pragma once
#include "noise.h"
#include "terrain.h"
#include <stdexcept>

class WorldMap {
	public:
	int width, height;
	Biome* cells = nullptr;

	WorldMap(int width, int height) : width(width), height(height) {
		if (width < 1 || height < 1 || width > 200 || height > 100)
			throw invalid_argument("Размеры: ширина 1–200, высота 1–100");
		cells = new Biome[width*height]();
	}

	WorldMap(const WorldMap&) = delete;
	WorldMap& operator=(const WorldMap&) = delete;

	Biome Classify(double elevation, double moisture) const {
		if (elevation < -0.08) return Sea;
		if (elevation > 0.17) return Rock;
		if (moisture < -0.06) return Sand;
		if (moisture > 0.06) return Woods;
		return Grass;
	}

	void Generate(const Perlin& noise, double scale) {
		for (int y = 0; y < height; y++) {
			for (int x = 0; x < width; x++) {
				double px = x*scale*noise.frequency;
				double py = y*scale*noise.frequency;
				double elevation = noise.Sample(px + 0.37, py + 0.61);
				double moisture = noise.Sample(px + 91.3, py + 47.8);
				cells[y*width + x] = Classify(elevation, moisture);
			}
		}
	}

	void Draw(const Renderer& renderer) const {
		for (int y = 0; y < height; y++) {
			for (int x = 0; x < width; x++)
				renderer.Cell(cells[y*width + x]);
			cout << '\n';
		}
		const char* names[] = {"Море", "Пустыня", "Равнина", "Лес", "Горы"};
		for (int i = 0; i < BiomeCount; i++) {
			int count = 0;
			for (int j = 0; j < width*height; j++)
				if (cells[j] == i) count++;
			cout << names[i] << ": " << count << '\n';
		}
	}

	~WorldMap() {
		delete[] cells;
	}
};
