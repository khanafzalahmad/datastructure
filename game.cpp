#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
// Linux-specific headers for input handling
#include <unistd.h>     // for usleep
#include <termios.h>    // for terminal input
#include <fcntl.h>      // for non-blocking input
#include <sys/ioctl.h>  // for ioctl, FIONREAD
#include <cstdio>       // for getchar

using namespace std;

// Function prototype for kbhit
bool kbhit();

struct position {
    int x, y;
    position(int a = 0, int b = 0) : x(a), y(b) {}
};

class Board {
    int height, width;
    char symbol;
    vector<vector<char>> field;

public:
    Board(int h = 20, int w = 50) : height(h), width(w), symbol('*') {
        field.resize(height + 2, vector<char>(width + 2, ' '));
    }

    void clear_board() {
        for (int i = 0; i < height + 2; ++i)
            for (int j = 0; j < width + 2; ++j)
                field[i][j] = ' ';

        for (int i = 0; i < width + 2; ++i)
            field[0][i] = field[height + 1][i] = symbol;
        for (int i = 0; i < height + 2; ++i)
            field[i][0] = field[i][width + 1] = symbol;
    }

    void show_board() {
        for (auto &row : field) {
            for (char c : row) cout << c;
            cout << endl;
        }
    }

    void set(int row, int col, char c) {
        field[row][col] = c;
    }

    int get_height() { return height; }
    int get_width() { return width; }
};

class Food {
    position food_point;
    char symbol;

public:
    Food() : symbol('X') {}

    void reset(Board &board) {
        food_point.x = rand() % board.get_width() + 1;
        food_point.y = rand() % board.get_height() + 1;
    }

    int x() { return food_point.x; }
    int y() { return food_point.y; }
    char get_symbol() { return symbol; }
};

class Snake {
    vector<position> body;
    int body_size;
    char head_symbol, body_symbol;
    enum Direction { UP, DOWN, LEFT, RIGHT } dir;

public:
    // Forward declaration for kbhit
    friend bool kbhit();
    Snake(int x = 3, int y = 3) : body_size(1), head_symbol('@'), body_symbol('o'), dir(DOWN) {
        body.push_back(position(x, y));
    }

    void get_input() {
        if (!kbhit()) return;
        char ch = getchar();
        if ((ch == 'w' || ch == 'W') && dir != DOWN) dir = UP;
        else if ((ch == 's' || ch == 'S') && dir != UP) dir = DOWN;
        else if ((ch == 'a' || ch == 'A') && dir != RIGHT) dir = LEFT;
        else if ((ch == 'd' || ch == 'D') && dir != LEFT) dir = RIGHT;
    }

    void move(Board &board) {
        position head = body[0];
        position new_head = head;

        if (dir == UP) new_head.y--;
        else if (dir == DOWN) new_head.y++;
        else if (dir == LEFT) new_head.x--;
        else if (dir == RIGHT) new_head.x++;

        if (new_head.x <= 0 || new_head.y <= 0 || new_head.x >= board.get_width() + 1 || new_head.y >= board.get_height() + 1)
            throw string("SNAKE DEAD.....!!!!");

        for (int i = body_size - 1; i > 0; --i)
            body[i] = body[i - 1];
        body[0] = new_head;
    }

    bool found_food(Food &food) {
        if (body[0].x == food.x() && body[0].y == food.y()) {
            body_size++;
            body.push_back(position());
            return true;
        }
        return false;
    }

    void draw(Board &board) {
        board.set(body[0].y, body[0].x, head_symbol);
        for (int i = 1; i < body_size; ++i)
            board.set(body[i].y, body[i].x, body_symbol);
    }
};

// Non-blocking input setup
void init_terminal() {
    termios term;
    tcgetattr(0, &term);
    term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &term);
    fcntl(0, F_SETFL, O_NONBLOCK);
}

bool kbhit() {
    int bytes;
    ioctl(0, FIONREAD, &bytes);
    return bytes > 0;
}

int main() {
    srand(time(0));
    init_terminal();

    Board board;
    Food food;
    Snake snake;

    food.reset(board);

    while (true) {
        board.clear_board();
        snake.get_input();

        try {
            snake.move(board);
        } catch (string &err) {
            cout << err << endl;
            break;
        }

        board.set(food.y(), food.x(), food.get_symbol());
        snake.draw(board);

        if (snake.found_food(food)) food.reset(board);

        board.show_board();
        usleep(100000); // 100ms
        system("clear");
    }

    return 0;
}
