#ifndef MAIN_HPP
#define MAIN_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <thread>
#include <chrono>

#define INITIAL_FPS 20
#define FONT "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
#define FONT_SIZE 20
#define ROUND_WAIT_TIME_IN_SECONDS 3

#define WINDOW_WIDTH 800.0
#define WINDOW_HEIGHT 800.0
#define BLOCK_WIDTH 20.0
#define BLOCK_HEIGHT 20.0
#define START_POS_X 0.0
#define START_POS_Y 0.0

#define PI M_PI

#define BOLD 1
#define SNAKE 1
#define APPLE 2
#define SET 1
#define CLEAR 0

struct Block {
	int x, y;
};

void update_state_matrix(std::vector<std::vector<int>>& matrix, const int y, const int x, const int character, const bool is_set);
void print_state_matrix(const std::vector<std::vector<int>>& matrix);
void draw_text(sf::RenderWindow& window, const std::string& txt, const sf::Color& color, const int x, const int y, const int font_size, bool is_bold);
std::pair<int, int> get_random_coords();
int random_int_range(const int min, const int max);

#endif // MAIN_HPP