#include "main.hpp"

int random_int_range(const int min, const int max) {
	return (double)std::rand() / RAND_MAX * (max - min) + min;
}

void draw_text(sf::RenderWindow& window, const std::string& txt, const sf::Color& color, const int x, const int y, const int font_size, bool is_bold) {
	sf::Font font;
	font.loadFromFile(FONT);
	sf::Text text;
	text.setFont(font);
	text.setString(txt);
	text.setCharacterSize(font_size);
	text.setFillColor(color);
	text.setPosition(x, y);
	window.draw(text);
}

std::pair<int, int> get_random_coords() {
	return {
		random_int_range(0, WINDOW_WIDTH / BLOCK_WIDTH),
		random_int_range(0, WINDOW_HEIGHT / BLOCK_HEIGHT)
	};
}

void update_state_matrix(std::vector<std::vector<int>>& matrix, const int x, const int y, const int character, const bool is_set) {
	matrix[y][x] = character * is_set;
}

void print_state_matrix(const std::vector<std::vector<int>>& state_matrix) {
	system("clear");
	for (int i = 0; i < state_matrix.size(); ++i) {
		std::cout << "[ ";
		for (int j = 0; j < state_matrix[i].size(); ++j) {
			std::cout << state_matrix[i][j] << ", ";
		}
		std::cout << "]," << std::endl;
	}
}
