#include "main.hpp"

std::vector<std::pair<int, int>> empty_coords(1);

template<typename T>
void draw_obj(sf::RenderWindow& window, T& obj, const int x, const int y, const sf::Color& color) {
	obj.setPosition(x, y);
	obj.setFillColor(color);
	window.draw(obj);
}

class Snake {
public:
	std::vector<Block> body;
	int dirX = 1, dirY = 0;
	int apple_count = 0;

	Snake(int x, int y) {
		dirX = (x * BLOCK_WIDTH >= WINDOW_WIDTH / 2) ? -1 : 1;
		
		body.push_back(Block({x, y}));
	}

	void move() {
		for (int i = body.size() - 1; i > 0; --i)
			body[i] = body[i - 1];
		
		body[0].x += dirX;
		body[0].y += dirY;
	}

	void grow() {
		body.push_back(Block({body.back().x, body.back().y}));
	}

	bool check_direction(sf::Keyboard::Key key) {
		if (body.size() < 2) return false;

		switch (key) {
			case sf::Keyboard::Up:
				return body[1].y < body[0].y;
			case sf::Keyboard::Down:
				return body[1].y > body[0].y;
			case sf::Keyboard::Left:
				return body[1].x < body[0].x;
			case sf::Keyboard::Right:
				return body[1].x > body[0].x;
			default:
				std::cerr << "Unknown input" << std::endl;
				return false;
		}
	}
};

class Apple {
public:
	Block block;
	Apple() { create(); }

public:
	void create() {
		std::pair<int, int> random_coords = empty_coords[random_int_range(0, empty_coords.size() - 1)];
		block = Block({
			random_coords.first,
			random_coords.second
		});
	}
};

class Game {
public:
	Game();
	void run();

private:
	void process_events();
	void update();
	void update_info();
	void render();
	void game_over();
	void restart();
private:
	sf::RenderWindow window;
	Snake snake;
	Apple apple;
	unsigned int fps = INITIAL_FPS;

	std::vector<std::vector<int>> state_matrix;
};

void Game::update_info() {
	for (std::vector<int>& row : state_matrix)
		std::fill(row.begin(), row.end(), 0);
	
	for (Block& block : snake.body)
		update_state_matrix(state_matrix, block.x, block.y, SNAKE, SET);
	update_state_matrix(state_matrix, apple.block.x, apple.block.y, APPLE, SET);

	empty_coords.clear();
	for (int i = 0; i < state_matrix.size(); ++i)
		for (int j = 0; j < state_matrix[i].size(); ++j)
			if (state_matrix[i][j] == 0)
				empty_coords.push_back(std::pair<int, int>(i, j));
}

void Game::restart() {
	snake.body.clear();
	snake.apple_count = 0;
	auto random_start_coords = get_random_coords();
	snake.dirX = (random_start_coords.first * BLOCK_WIDTH >= WINDOW_WIDTH / 2) ? -1 : 1;
	snake.dirY = 0;

	snake.body.push_back(Block({
		random_start_coords.first,
		random_start_coords.second
	}));

	apple.create();
}

void Game::game_over() {
	snake.dirX = 0, snake.dirY = 0;
	update_info();

	sf::Font font;
	font.loadFromFile(FONT);
	sf::Text text;
	text.setFont(font);
	text.setString("Game Over\n\nRestarting");
	text.setCharacterSize(FONT_SIZE);
	text.setFillColor(sf::Color::Red);
	text.setStyle(sf::Text::Bold);
	float text_width = (float)text.getLocalBounds().width;
	float text_height = (float)text.getLocalBounds().height;
	text.setPosition(
		WINDOW_WIDTH / 2.f - (float)text_width / 2.f,
		WINDOW_HEIGHT / 2.f - (float)text_height / 2.f
	);
	window.draw(text);
	window.display();

	std::this_thread::sleep_for(std::chrono::seconds(ROUND_WAIT_TIME_IN_SECONDS));
	restart();
}

void Game::render() {
	window.clear(sf::Color::Black);

	// Drawing the apple
	sf::CircleShape circle(BLOCK_WIDTH / 2.f);
	draw_obj(
		window,
		circle,
		apple.block.x * BLOCK_WIDTH,
		apple.block.y * BLOCK_HEIGHT,
		sf::Color::Red
	);
	
	sf::RectangleShape rectangle(
		sf::Vector2f(
			BLOCK_WIDTH,
			BLOCK_HEIGHT
		)
	);
	// Drawing the snake
	if (snake.apple_count == 0) {
		for (Block& block : snake.body) {
			draw_obj(
				window,
				rectangle,
				block.x * BLOCK_WIDTH,
				block.y * BLOCK_HEIGHT,
				sf::Color::Green
			);
		}
	} else {
		int x1, y1;
		int r = BLOCK_WIDTH / 2;
		float start_angle, end_angle;

		if (snake.dirX == 1) {
			start_angle = 90, end_angle = -90;
			x1 = BLOCK_WIDTH * (snake.body[0].x);
			y1 = BLOCK_HEIGHT * snake.body[0].y + BLOCK_HEIGHT / 2;
		} else if (snake.dirX == -1) {
			start_angle = -90, end_angle = -270;
			x1 = BLOCK_WIDTH * (snake.body[0].x + 1);
			y1 = BLOCK_HEIGHT * snake.body[0].y + BLOCK_HEIGHT / 2;
		}
		else if (snake.dirY == 1) {
			start_angle = 0, end_angle = 180;
			x1 = BLOCK_WIDTH * snake.body[0].x + BLOCK_WIDTH / 2;
			y1 = BLOCK_HEIGHT * snake.body[0].y;
		}
		else if (snake.dirY == -1) {
			start_angle = -180, end_angle = 0;
			x1 = BLOCK_WIDTH * snake.body[0].x + BLOCK_WIDTH / 2;
			y1 = BLOCK_HEIGHT * (snake.body[0].y + 1);
		}

		start_angle *= PI / 180.0f;
		end_angle *= PI / 180.0f;
		float x2, y2;

		float step = 0.01f;
		for (float i = std::max(start_angle, end_angle); i >= std::min(start_angle, end_angle); i -= step) {
			x2 = x1 + r * cos(i);
			y2 = y1 + r * sin(i);
			sf::Vertex line[] = {
				sf::Vertex(sf::Vector2f(x1, y1), sf::Color::Green),
				sf::Vertex(sf::Vector2f(x2, y2), sf::Color::Green)
			};
			window.draw(line, 2, sf::Lines);
		}

		for (int i = 1; i < snake.body.size(); ++i) {
			draw_obj(
				window,
				rectangle,
				snake.body[i].x * BLOCK_WIDTH,
				snake.body[i].y * BLOCK_HEIGHT,
				sf::Color::Green
			);
		}
	}

	// Drawing the score
	draw_text(
		window,
		std::to_string(snake.apple_count),
		sf::Color::Blue,
		10,
		10,
		30,
		BOLD
	);

	window.display();
}

void Game::update() {
	// Moving(Not into the opposite direction)
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && !snake.check_direction(sf::Keyboard::Up)) {
		snake.dirX = 0;
		snake.dirY = -1;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && !snake.check_direction(sf::Keyboard::Down)) {
		snake.dirX = 0;
		snake.dirY = 1;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && !snake.check_direction(sf::Keyboard::Left)) {
		snake.dirX = -1;
		snake.dirY = 0;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && !snake.check_direction(sf::Keyboard::Right)) {
		snake.dirX = 1;
		snake.dirY = 0;
	}

	// Checking if snake collided with himself
	for (int i = 1; i < snake.body.size(); ++i) {
		if (snake.body[0].x == snake.body[i].x && snake.body[0].y == snake.body[i].y)
			game_over();
	}

	// Checking if the snake ate the apple
	if (snake.body[0].x == apple.block.x and snake.body[0].y == apple.block.y) {
		++snake.apple_count;
		snake.grow();
		apple.create();
	}

	// Checking border collision
	if (snake.body[0].x <= 0 && snake.dirX == -1)
		snake.body[0].x = WINDOW_WIDTH / BLOCK_WIDTH - 1;
	else if (snake.body[0].x >= WINDOW_WIDTH / BLOCK_WIDTH - 1 && snake.dirX == 1)
		snake.body[0].x = 0;
	if (snake.body[0].y <= 0 && snake.dirY == -1)
		snake.body[0].y = WINDOW_HEIGHT / BLOCK_HEIGHT - 1;
	else if (snake.body[0].y >= WINDOW_HEIGHT / BLOCK_HEIGHT - 1 && snake.dirY == 1)
		snake.body[0].y = 0;

	// Moving the snake
	snake.move();

	// Updating the state matrix
	update_info();
}

void Game::process_events() {
	sf::Event event;
	while (window.pollEvent(event))
		if (event.type == sf::Event::Closed)
			window.close();

		if (event.type == sf::Event::KeyPressed) {
			if (event.key.code == sf::Keyboard::Equal) {
				if (fps + 5 < 60)
					fps += 5;
				window.setFramerateLimit(fps);
			} else if (event.key.code == sf::Keyboard::Hyphen) {
				if (fps - 5 > 10)
					fps -= 5;
				window.setFramerateLimit(fps);
			}
		}
}

void Game::run() {
	while (window.isOpen()) {
		process_events();
		update();
		render();
	}
}

Game::Game() : window (sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Snake Game"),
snake(
	random_int_range(0, WINDOW_WIDTH / BLOCK_WIDTH),
	random_int_range(0, WINDOW_HEIGHT / BLOCK_HEIGHT)
),
state_matrix(
	WINDOW_HEIGHT / BLOCK_HEIGHT,
	std::vector<int>(WINDOW_WIDTH / BLOCK_WIDTH)
) { window.setFramerateLimit(fps); }

int main() {
	srand(time(NULL));
	empty_coords[0].first = random_int_range(0, WINDOW_WIDTH / BLOCK_WIDTH);
	empty_coords[0].second = random_int_range(0, WINDOW_HEIGHT / BLOCK_HEIGHT);

	Game game;
	game.run();
	
	return 0;
}