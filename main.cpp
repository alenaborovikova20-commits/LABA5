#include "map.h"
#include <limits>

int main() {
	while (true) {
		int width, height, mode;
		unsigned int seed;
		double scale;
		cout << "Ширина (0 — выход): ";
		if (!(cin >> width) || width == 0) break;
		cout << "Высота, seed, масштаб (0.01–1), режим (1 — текст, 2 — цвет): ";
		if (!(cin >> height >> seed >> scale >> mode)) {
			if (cin.eof()) break;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Ошибка ввода\n";
			continue;
		}
		if (!(scale >= 0.01 && scale <= 1) || (mode != 1 && mode != 2)) {
			cout << "Некорректный масштаб или режим\n";
			continue;
		}
		try {
			WorldMap map(width, height);
			Perlin noise(seed);
			TextRenderer text;
			ColorRenderer color;
			Renderer* renderer = &text;
			if (mode == 2) renderer = &color;
			map.Generate(noise, scale);
			map.Draw(*renderer);
		} catch (const exception& e) {
			cout << e.what() << '\n';
		}
	}
	return 0;
}
