#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int SIZE = 15;
const int WIN = 5;

char board[SIZE][SIZE];

void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard() {
    cout << "    ";
    for (int j = 0; j < SIZE; j++) {
        if (j < 10) {
            cout << " " << j;
        }
        else {
            cout << " " << (char)('A' + j - 10);
        }
    }
    cout << endl;

    cout << "   +";
    for (int j = 0; j < SIZE; j++) {
        cout << "--";
    }
    cout << "+" << endl;

    for (int i = 0; i < SIZE; i++) {
        if (i < 10) {
            cout << " " << i << " |";
        }
        else {
            cout << " " << (char)('A' + i - 10) << " |";
        }

        for (int j = 0; j < SIZE; j++) {
            cout << " " << board[i][j];
        }
        cout << " |" << endl;
    }

    cout << "   +";
    for (int j = 0; j < SIZE; j++) {
        cout << "--";
    }
    cout << "+" << endl;
}

bool checkWin(int row, int column, char player) {
    int delta_row[4] = { 0, 1, 1, 1 };
    int delta_column[4] = { 1, 0, 1, -1 };

    for (int delta = 0; delta < 4; delta++) {
        int count = 1;

        for (int step = 1; step < WIN; step++) {
            int nr = row + step * delta_row[delta];
            int nc = column + step * delta_column[delta];

            if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE && board[nr][nc] == player) {
                count++;
            }
            else {
                break;
            }
        }

        for (int step = 1; step < WIN; step++) {
            int nr = row - step * delta_row[delta];
            int nc = column - step * delta_column[delta];

            if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE && board[nr][nc] == player) {
                count++;
            }
            else {
                break;
            }
        }

        if (count >= WIN) {
            return true;
        }
    }

    return false;
}

bool isFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '.') {
                return false;
            }
        }
    }
    return true;
}

bool computerMove(char computer, char human, int& last_row, int& last_column) {
    // Приоритет 1: Попытаться выиграть
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '.') {
                board[i][j] = computer;

                if (checkWin(i, j, computer)) {
                    last_row = i;
                    last_column = j;
                    return true;
                }

                board[i][j] = '.';
            }
        }
    }

    // Приоритет 2: Заблокировать игрока
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '.') {
                board[i][j] = human;

                if (checkWin(i, j, human)) {
                    board[i][j] = computer;
                    last_row = i;
                    last_column = j;
                    return true;
                }

                board[i][j] = '.';
            }
        }
    }

    // Приоритет 3: Случайный ход
    int attempts = 0;
    while (attempts < 10000) {
        int i = rand() % SIZE;
        int j = rand() % SIZE;

        if (board[i][j] == '.') {
            board[i][j] = computer;
            last_row = i;
            last_column = j;
            return true;
        }

        attempts++;
    }

    return false;
}

bool parseNumber(const char* str, int& result) {
    if (str == nullptr || *str == '\0') {
        return false;
    }

    result = 0;
    int sign = 1;
    int i = 0;

    while (str[i] == ' ') {
        i++;
    }

    if (str[i] == '-') {
        sign = -1;
        i++;
    }
    else if (str[i] == '+') {
        i++;
    }

    if (str[i] < '0' || str[i] > '9') {
        return false;
    }

    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    while (str[i] == ' ') {
        i++;
    }

    if (str[i] != '\0') {
        return false;
    }

    result *= sign;
    return true;
}

bool readTwoNumbers(int& num1, int& num2) {
    char buffer[100];
    cin.getline(buffer, 100);

    int i = 0;

    while (buffer[i] == ' ') {
        i++;
    }

    int start1 = i;
    if (buffer[i] == '-' || buffer[i] == '+') {
        i++;
    }

    while (buffer[i] >= '0' && buffer[i] <= '9') {
        i++;
    }

    if (i == start1 || (i == start1 + 1 && (buffer[start1] == '-' || buffer[start1] == '+'))) {
        return false;
    }

    char num1_str[50];
    int len1 = i - start1;
    for (int j = 0; j < len1; j++) {
        num1_str[j] = buffer[start1 + j];
    }
    num1_str[len1] = '\0';

    while (buffer[i] == ' ') {
        i++;
    }

    int start2 = i;
    if (buffer[i] == '-' || buffer[i] == '+') {
        i++;
    }

    while (buffer[i] >= '0' && buffer[i] <= '9') {
        i++;
    }

    if (i == start2 || (i == start2 + 1 && (buffer[start2] == '-' || buffer[start2] == '+'))) {
        return false;
    }

    char num2_str[50];
    int len2 = i - start2;
    for (int j = 0; j < len2; j++) {
        num2_str[j] = buffer[start2 + j];
    }
    num2_str[len2] = '\0';

    while (buffer[i] == ' ') {
        i++;
    }

    if (buffer[i] != '\0') {
        return false;
    }

    if (!parseNumber(num1_str, num1)) {
        return false;
    }

    if (!parseNumber(num2_str, num2)) {
        return false;
    }

    return true;
}

bool readOneNumber(int& num) {
    char buffer[100];
    cin.getline(buffer, 100);
    return parseNumber(buffer, num);
}

int main() {
    setlocale(LC_ALL, "ru");
    srand((unsigned)time(NULL));

    cout << "=== Крестики-нолики: 5 в ряд на поле 15x15 ===" << endl;
    cout << "Выберите режим игры:" << endl;
    cout << "1. Два игрока" << endl;
    cout << "2. Игра с компьютером" << endl;

    int gamemode;
    cout << "Ваш выбор (1 или 2): ";

    while (!readOneNumber(gamemode) || (gamemode != 1 && gamemode != 2)) {
        cout << "Неверный выбор! Введите 1 или 2." << endl;
        cout << "Ваш выбор (1 или 2): ";
    }

    initBoard();
    printBoard();

    char player_one = 'X';
    char player_two = 'O';
    int turn = 0;
    bool gameover = false;

    while (!gameover) {
        char current;

        if (turn == 0) {
            current = player_one;
        }
        else {
            current = player_two;
        }

        int last_row = -1;
        int last_column = -1;

        if (gamemode == 2 && turn == 1) {
            bool isMove = computerMove(player_two, player_one, last_row, last_column);

            if (isMove == false) {
                cout << "Ничья! Поле заполнено." << endl;
                gameover = true;
            }
            else {
                cout << "Компьютер (" << player_two << ") ходит: " << last_row << " " << last_column << endl;
            }
        }
        else {
            bool validateMove = false;

            while (validateMove == false) {
                int row;
                int column;

                cout << "Ход игрока " << current << ". Введите строку и столбец (0-" << SIZE - 1 << "): ";

                if (readTwoNumbers(row, column)) {
                    if (row < 0 || row >= SIZE || column < 0 || column >= SIZE || board[row][column] != '.') {
                        cout << "Неверный ход! Координаты вне диапазона или клетка занята. Попробуйте снова." << endl;
                    }
                    else {
                        board[row][column] = current;
                        last_row = row;
                        last_column = column;
                        validateMove = true;
                    }
                }
                else {
                    cout << "Ошибка ввода! Нужно вводить два числа через пробел (например: 7 7). Попробуйте снова." << endl;
                }
            }
        }

        if (gameover == false) {
            printBoard();

            if (checkWin(last_row, last_column, current)) {
                cout << "Победил игрок " << current << "!" << endl;
                gameover = true;
            }
            else if (isFull()) {
                cout << "Ничья! Поле заполнено." << endl;
                gameover = true;
            }
            else {
                turn = 1 - turn;
            }
        }
    }

    return 0;
}