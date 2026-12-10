#pragma once
#include <iostream>

using namespace std;

enum Biome { Sea, Sand, Grass, Woods, Rock, BiomeCount };

class Renderer {
	public:
	virtual void Cell(Biome type) const = 0;
	virtual ~Renderer() {}
};

class TextRenderer : public Renderer {
	public:
	void Cell(Biome type) const override {
		const char symbols[] = {'~', '.', '+', 'T', '^'};
		cout << symbols[type];
	}
};

class ColorRenderer : public Renderer {
	public:
	void Cell(Biome type) const override {
		const char* colors[] = {"\033[48;5;24m", "\033[48;5;179m", "\033[48;5;70m", "\033[48;5;28m", "\033[48;5;245m"};
		cout << colors[type] << "  " << "\033[0m";
	}
};
