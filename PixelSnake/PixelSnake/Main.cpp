#include <chrono>
#include <thread>
#include <iostream>
#include <vector>
#include <ctime>
#include <Windows.h>

enum direction {UP, DOWN, LEFT, RIGHT};
const int gameTick = 500;

// Console cursor hide 
void hideConsoleCursor() {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(hConsole, &cursorInfo);

	cursorInfo.bVisible = FALSE;
	SetConsoleCursorInfo(hConsole, &cursorInfo);
}


class Map {
public:
	// Game constructor
	Map(const int HEIGHT, const int WIDTH)
		: field(HEIGHT, std::vector<int>(WIDTH, 0)) // Vector initialization 
	{
		this->HEIGHT = HEIGHT;
		this->WIDTH = WIDTH;
	}

	// Getters
	int getHeight() const { return HEIGHT; }
	int getWidth() const { return WIDTH; }
	auto getField() const { return field; }

	bool isAppleExist(int x, int y) {
		if (field[y][x] == 2) return true; // Apple is exist
		return false;
	}

	//Color code set
	void set(int x, int y, int colorCode) {
		field[y][x] = colorCode;
	}

	//Game display
	void display() {
		for (int i = 0; i < HEIGHT; i++) {
			for (int j = 0; j < WIDTH; j++) {
				switch (field[i][j]) {
					// Color code checking and pixel draw
				case 0:
					pixelDraw(hConsole, 2 * j, i, 240);
					pixelDraw(hConsole, 2 * j + 1, i, 240);
					break;
				case 1:
					pixelDraw(hConsole, 2 * j, i, 48);
					pixelDraw(hConsole, 2 * j + 1, i, 48);
					break;
				case 2:
					pixelDraw(hConsole, 2 * j, i, 64);
					pixelDraw(hConsole, 2 * j + 1, i, 64);
					break;
				}
			}
		}
	}
private:
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // This console
	std::vector<std::vector<int>> field; // Field vector

	// Field sizes
	int HEIGHT;
	int WIDTH;

	// Pixel methods
	void CursorPosition(HANDLE hConsole, int x, int y) {
		COORD pos{ static_cast<SHORT>(x), static_cast<SHORT>(y) };
		SetConsoleCursorPosition(hConsole, pos);
	}
	void pixelDraw(HANDLE hConsole, int x, int y, WORD color, char symbol = ' ') {
		SetConsoleTextAttribute(hConsole, color);
		CursorPosition(hConsole, x, y);
		std::cout << symbol;

		SetConsoleTextAttribute(hConsole, 7); // Standart console color
	}
};


class Snake {
public:
	Snake(Map& map) : snake{ {map.getWidth() / 2, map.getHeight() / 2} } { set(map); } // Snake head start position

	// Set snake pixels on the map
	void set(Map& map) {
		for (int i = 0; i < snake.size(); i++) {
			map.set(snake[i].x, snake[i].y, 1);
		}
	}
	
	// Snake size increase
	bool grow(Map& map) {

		// Max size check
		if (snake.size() < map.getHeight() * map.getWidth()) {
			snake.push_back({1, 1}); // (Position is no matter)
			return true;
		}
		return false;
	}

	auto getSnake() { return snake; }

	// Snake moving
	bool move(direction direction, Map& map) {

		switch (direction) {
		case UP:
			if (snake[0].y - 1 < 0) return false; // Map bounds check
			if (map.getField()[snake[0].y - 1][snake[0].x] == 2) grow(map); // Apple check and grow

			map.set(snake[snake.size() - 1].x, snake[snake.size() - 1].y, 0); // Map pixel return

			// Tail moving
			for (size_t i = snake.size() - 1; i > 0; i--) {
				snake[i] = snake[i - 1];
			}
			
			// Snake tail collision check
			for (size_t i = 1; i < snake.size(); i++) {
				if ((snake[0].x == snake[i].x) && (snake[0].y - 1 == snake[i].y)) return false;
			}

			snake[0].y--; // Head moving
			break;

		case DOWN:
			if (snake[0].y + 1 > map.getHeight() - 1) return false; // Map bounds check
			if (map.getField()[snake[0].y + 1][snake[0].x] == 2) grow(map); // Apple check and grow

			map.set(snake[snake.size() - 1].x, snake[snake.size() - 1].y, 0); // Map pixel return

			// Tail moving
			for (size_t i = snake.size() - 1; i > 0; i--) {
				snake[i] = snake[i - 1];
			}
			// Snake tail collision check
			for (size_t i = 1; i < snake.size(); i++) {
				if ((snake[0].x == snake[i].x) && (snake[0].y + 1 == snake[i].y)) return false;
			}
			snake[0].y++; // Head moving
			break;

		case LEFT:
			if (snake[0].x - 1 < 0) return false; // Map bounds check
			if (map.getField()[snake[0].y][snake[0].x - 1] == 2) grow(map); // Apple check and grow

			map.set(snake[snake.size() - 1].x, snake[snake.size() - 1].y, 0); // Map pixel return

			// Tail moving
			for (size_t i = snake.size() - 1; i > 0; i--) {
				snake[i] = snake[i - 1];
			}
			// Snake tail collision check
			for (size_t i = 1; i < snake.size(); i++) {
				if ((snake[0].x - 1 == snake[i].x) && (snake[0].y == snake[i].y)) return false;
			}
			snake[0].x--; // Head moving
			break;

		case RIGHT:
			if (snake[0].x + 1 > map.getWidth() - 1) return false; // Map bounds check
			if (map.getField()[snake[0].y][snake[0].x + 1] == 2) grow(map); // Apple check and grow

			map.set(snake[snake.size() - 1].x, snake[snake.size() - 1].y, 0); // Map pixel return

			// Tail moving
			for (size_t i = snake.size() - 1; i > 0; i--) {
				snake[i] = snake[i - 1];
			}
			// Snake tail collision check
			for (size_t i = 1; i < snake.size(); i++) {
				if ((snake[0].x + 1 == snake[i].x) && (snake[0].y == snake[i].y)) return false;
			}
			snake[0].x++; // Head moving
			break;
		}

		set(map); // Snake pixels set on the map
		return true;
	}

private:
	struct Segment {
		Segment(int x, int y) {
			this->x = x;
			this->y = y;
		}
		int x;
		int y;
	};
	std::vector<Segment> snake;
};


class Apple {
public:
	Apple() {
		x = 1;
		y = 1;
	}
	void generate(Map& map, Snake *snake) {

		
		while (true && snake->getSnake().size() < map.getHeight() * map.getWidth()) {
			x = std::rand() % map.getWidth();
			y = std::rand() % map.getHeight();

			bool isExist = false;
			for (size_t i = 0; i < snake->getSnake().size(); i++) {
				if (x == snake->getSnake()[i].x && y == snake->getSnake()[i].y) isExist = true; // Snake on position check
			}

			// Apple position is not snake
			if (!isExist) {
				set(map);
				break;
			}
		}
	}

	// Getters
	int getX() { return x; }
	int getY() { return y; }

	void set(Map& map) const {
		map.set(x, y, 2);
	}
private:
	int x;
	int y;
};


int main() {
	std::srand(time(NULL));
	hideConsoleCursor();

	Map map(15, 15);
	Snake snake(map);
	Apple apple;
	apple.generate(map, &snake); // First apple generation

	direction snakeDirection = UP;
	bool playing = true;
	
	map.display();
	while (playing) {

		if (GetAsyncKeyState('W') & 0x8000) {
			if (snakeDirection != DOWN) snakeDirection = UP;
		}
		if (GetAsyncKeyState('S') & 0x8000) {
			if (snakeDirection != UP) snakeDirection = DOWN;
		}
		if (GetAsyncKeyState('A') & 0x8000) {
			if (snakeDirection != RIGHT) snakeDirection = LEFT;
		}
		if (GetAsyncKeyState('D') & 0x8000) {
			if (snakeDirection != LEFT) snakeDirection = RIGHT;
		}
		if (GetAsyncKeyState('E') & 0x8000) {
			if (!snake.grow(map)) playing = false;
		}

		if (snake.move(snakeDirection, map)) {
			if (!map.isAppleExist(apple.getX(), apple.getY())) apple.generate(map, &snake);
			map.display();
			std::this_thread::sleep_for(std::chrono::milliseconds(gameTick));
		}
		else playing = false;
	}
	
	if (snake.getSnake().size() > map.getHeight() * map.getWidth() - 1) std::cout << "\nYou won!" << std::endl;
	else std::cout << "\nYou lost!\nScore: " << snake.getSnake().size();

	return 0;
}