// Zadanie_5_Var.2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <random>

using namespace std;

const int ROWS = 7;
const int COLS = 7;
const int MAX_CELLS = ROWS * COLS;


int maze[ROWS][COLS]; // Лабиринт
int dist[ROWS][COLS]; // Расстояния
int parentY[ROWS][COLS]; // Координаты "родительской" клетки
int parentX[ROWS][COLS];


int qx[MAX_CELLS];
int qy[MAX_CELLS];
int qHead = 0;
int qTail = 0;


int pathX[MAX_CELLS];
int pathY[MAX_CELLS];
int pathLen = 0;


void generateMaze() { // Генерирует случайный лабиринт 7x7 со стенами
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> distrib(1, 100);

	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			if (distrib(gen) <= 25) {
				maze[i][j] = 1;
			}
			else {
				maze[i][j] = 0;
			}
		}
	}

	maze[0][0] = 0;
	maze[ROWS - 1][COLS - 1] = 0;
}

bool findShortestPath() { // Находит кратчайший путь от старта до финиша волновым алгоритмом (BFS) и восстанавливает его координаты
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			dist[i][j] = -1; 
			parentX[i][j] = -1; // Ещё не посящена
			parentY[i][j] = -1; // Ещё не посящена
		}
	}

	qHead = 0;
	qTail = 0;
	pathLen = 0;

	qx[qTail] = 0;
	qy[qTail] = 0;
	qTail++;
	dist[0][0] = 0;

	int dx[] = {-1, 1, 0, 0}; // Векторы смещений по вертикали и горизонтали для проверки 4 соседних клеток (вверх, вниз, влево, вправо)
	int dy[] = {0, 0, -1, 1};

	while (qHead < qTail) { // Основной цикл распространения волны: извлекаем следующую клетку из очереди, пока она не пуста
		int x = qx[qHead];
		int y = qy[qHead];
		qHead++;

		if (x == ROWS - 1 && y == COLS - 1) { // Если достигнута конечная (нижняя правая) клетка лабиринта, досрочно завершаем поиск
			break;
		}

		for (int i = 0; i < 4; i++) { // Проверяем все 4 соседние клетки: если сосед в пределах поля, проходим и еще не посещен — обновляем расстояние и добавляем в очередь
			int nx = x + dx[i];
			int ny = y + dy[i];

			if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && maze[nx][ny] == 0 && dist[nx][ny] == -1) { //фильтр безопасности и логики шага волны, который проверяет, можно ли перейти в соседнюю клетку с координатами
				dist[nx][ny] = dist[x][y] + 1; // Шаг на 1 больше тек.
				parentX[nx][ny] = x;
				parentY[nx][ny] = y;
				qx[qTail] = nx;
				qy[qTail] = ny;
				qTail++;
			}
		}
	}

	if (dist[ROWS - 1][COLS - 1] == -1) { // Если конечная клетка осталась непосещенной, путь до выхода не существует
		return false;
	}

	pathLen = 0;
	int cx = ROWS - 1;
	int cy = COLS - 1;
	while (pathLen < ROWS * COLS && cx >= 0 && cy >= 0 && (cx != 0 || cy != 0)) {
		pathX[pathLen] = cx;
		pathY[pathLen] = cy;
		pathLen++;
		int px = parentX[cx][cy];
		int py = parentY[cx][cy];
		cx = px;
		cy = py;
	}

	if (cx == 0 && cy == 0) { // Добавляем стартовую клетку (0, 0) в конец массива восстановленного пути
		pathX[pathLen] = 0;
		pathY[pathLen] = 0;
		pathLen++;
	}

	for (int i = 0; i < pathLen / 2; i++) {
		int tmp = pathX[i];
		pathX[i] = pathX[pathLen - 1 - i];
		pathX[pathLen - 1 - i] = tmp;

		tmp = pathY[i];
		pathY[i] = pathY[pathLen - 1 - i];
		pathY[pathLen - 1 - i] = tmp;
	}

	return true;
}

bool isOnPath(int i, int j) { // Проверяет, принадлежит ли клетка с координатами (i, j) найденному кратчайшему пути
	for (int k = 0; k < pathLen; k++) {
		if (pathX[k] == i && pathY[k] == j) {
			return true;
		}
	}
	return false;
}

int main()
{

	setlocale(LC_ALL, "ru");
	bool pathFound = false;
	

	while (!pathFound) { // Перегенерируем лабиринт до тех пор, пока не будет создан вариант с проходимым путем до финиша
		generateMaze();
		pathFound = findShortestPath();
	}

	if (!findShortestPath()) { // Контрольная проверка существования пути на случай ручного задания лабиринта без перегенерации
		cout << "Путь не найден!\n";
		return 0;
	}

	cout << "Кратчайший путь: " << pathLen - 1 << " шагов\n\n";


	for (int i = 0; i < ROWS; i++) { // Отрисовываем лабиринт в консоли с помощью ANSI-цветов (зеленый — старт, синий — финиш, красный — путь, серый — стены, белый — проходы)
		for (int j = 0; j < COLS; j++) {
			if (i == 0 && j == 0) {
				cout << "\033[42m  \033[0m";
			}
			else if (i == ROWS - 1 && j == COLS - 1) {
				cout << "\033[44m  \033[0m";
			}
			else if (isOnPath(i, j)) {
				cout << "\033[41m  \033[0m";
			}
			else if (maze[i][j] == 1) {
				cout << "\033[100m  \033[0m";
			}
			else{
				cout << "\033[47m  \033[0m";
			}
		}
		cout << "\n";
	}
	return 0;
}