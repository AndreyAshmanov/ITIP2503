#include <iostream>
using namespace std;

const int MAX_V = 8;  // Максимальное количество вершин
const int MAX_PATH = 100; // Максимальная длина пути

// Матрица смежности (глобальная)
int Matrix_adj[MAX_V][MAX_V];
int Number_vertices = 8; // Количество вершин

// Добавление ребра
void addEdge(int u, int v) {
    Matrix_adj[u][v] = 1;
    Matrix_adj[v][u] = 1;
}

// Получение степеней всех вершин
void getDegrees(int Аrray_degrees[]) {
    for (int i = 0; i < Number_vertices; i++) {
        Аrray_degrees[i] = 0;
        for (int j = 0; j < Number_vertices; j++) {
            Аrray_degrees[i] += Matrix_adj[i][j];
        }
    }
}

// Проверка связности графа 
bool isConnected() {
    bool visited[MAX_V];
    int queue[MAX_V];
    int front = 0, back = 0;

    for (int i = 0; i < Number_vertices; i++) {
        visited[i] = false;
    }

    queue[back++] = 0;
    visited[0] = true;

    while (front < back) { // Выполняем цикл обхода графа в ширину (BFS), пока в очереди остаются необработанные вершины
        int vertex = queue[front++];
        for (int i = 0; i < Number_vertices; i++) {
            if (Matrix_adj[vertex][i] == 1 && !visited[i]) { // Проверяем, есть ли ребро от текущей вершины к вершине i и не была ли она посещена ранее
                visited[i] = true;
                queue[back++] = i;
            }
        }
    }

    for (int i = 0; i < Number_vertices; i++) {
        if (!visited[i]) { // Если после обхода осталась хотя бы одна непосещённая вершина, граф не является связным
            return false;
        }
    }
        
}

// Проверка, является ли ребро (u,v) мостом
bool isBridge(int u, int v) {
    // Временно удаляем ребро
    Matrix_adj[u][v] = 0;
    Matrix_adj[v][u] = 0;

    // BFS из u
    bool visited[MAX_V];
    int queue[MAX_V];
    int front = 0;
    int back = 0;

    for (int i = 0; i < Number_vertices; i++) {
        visited[i] = false;
    }

    queue[back++] = u;
    visited[u] = true;

    while (front < back) {
        int vertex = queue[front++];
        for (int i = 0; i < Number_vertices; i++) {
            if (Matrix_adj[vertex][i] == 1 && !visited[i]) {
                visited[i] = true;
                queue[back++] = i;
            }
        }
    }

    // Восстанавливаем ребро
    Matrix_adj[u][v] = 1;
    Matrix_adj[v][u] = 1;

    // Если v не достижима из u — это мост
    return !visited[v];
}

// Подсчет количества ребер, инцидентных вершине u
int countEdges(int u) {
    int count = 0;
    for (int i = 0; i < Number_vertices; i++) {
        if (Matrix_adj[u][i] == 1) {
            count++;
        }
    }
    return count;
}

// Поиск эйлерова цикла (алгоритм Флери)
int findEulerCycle(int path[]) {
    int pathLen = 0;
    int stack[MAX_PATH];
    int stackTop = 0;

    int Аrray_degrees[MAX_V];
    getDegrees(Аrray_degrees);

    // Находим стартовую вершину (с нечетной степенью, если есть)
    int startVertex = 0;
    for (int i = 0; i < Number_vertices; i++) {
        if (Аrray_degrees[i] % 2 != 0) {
            startVertex = i;
            break;
        }
    }

    stack[stackTop++] = startVertex;

    while (stackTop > 0) {
        int current = stack[stackTop - 1];
        bool foundEdge = false;

        for (int i = 0; i < Number_vertices; i++) {
            if (Matrix_adj[current][i] == 1) {
                // Проверяем ограничение: не выбирать мост, если есть другие ребра
                if (!isBridge(current, i) || countEdges(current) <= 1) {
                    // Удаляем ребро
                    Matrix_adj[current][i] = 0;
                    Matrix_adj[i][current] = 0;

                    stack[stackTop++] = i;
                    foundEdge = true;
                    break;
                }
            }
        }

        if (!foundEdge) {
            // Добавляем вершину в результат
            path[pathLen++] = stack[stackTop - 1];
            stackTop--;
        }
    }

    // Разворачиваем путь (он собран в обратном порядке)
    for (int i = 0; i < pathLen / 2; i++) {
        int temp = path[i];
        path[i] = path[pathLen - 1 - i];
        path[pathLen - 1 - i] = temp;
    }

    return pathLen;
}

// Поиск гамильтонова цикла (перебор с возвратом)
bool hamiltonUtil(int path[], int position, bool visited[]) {
    // Базовый случай: все вершины посещены
    if (position == Number_vertices) {
        // Проверяем, есть ли ребро от последней вершины к первой
        return Matrix_adj[path[position - 1]][path[0]] == 1;
    }

    for (int v = 0; v < Number_vertices; v++) {
        // Проверяем: есть ли ребро и не посещена ли вершина
        if (Matrix_adj[path[position - 1]][v] == 1 && !visited[v]) {
            path[position] = v;
            visited[v] = true;

            if (hamiltonUtil(path, position + 1, visited)) {
                return true;
            }

            // Возврат (backtracking)
            visited[v] = false;
            path[position] = -1;
        }
    }

    return false;
}

bool findHamiltonCycle(int path[]) { // Запускает поиск гамильтонова цикла из 0-й вершины и замыкает найденный маршрут
    bool visited[MAX_V];
    for (int i = 0; i < Number_vertices; i++) {
        visited[i] = false;
        path[i] = -1;
    }

    path[0] = 0;
    visited[0] = true;

    if (hamiltonUtil(path, 1, visited)) {
        path[Number_vertices] = path[0]; // Замыкаем цикл
        return true;
    }

    return false;
}

int main() {
    setlocale(LC_ALL, "rus");
    // Инициализация матрицы смежности нулями
    for (int i = 0; i < MAX_V; i++) {
        for (int j = 0; j < MAX_V; j++) {
            Matrix_adj[i][j] = 0;
        }
    }

    addEdge(0, 1); // 1-2
    addEdge(0, 7); // 1-8
    addEdge(1, 3); // 2-4
    addEdge(1, 5); // 2-6
    addEdge(1, 7); // 2-8
    addEdge(2, 3); // 3-4
    addEdge(2, 6); // 3-7
    addEdge(3, 4); // 4-5
    addEdge(3, 5); // 4-6
    addEdge(4, 5); // 5-6
    addEdge(5, 7); // 6-8
    addEdge(6, 7); // 7-8

    // Проверка связности
    if (!isConnected()) {
        cout << "Граф несвязный!" << endl;
        return 1;
    }
    cout << "Граф связный." << endl;

    // Анализ степеней вершин
    int Аrray_degrees[MAX_V];
    getDegrees(Аrray_degrees);

    cout << "\nСтепени вершин:" << endl;
    int oddVertices[MAX_V];
    int oddCount = 0;

    for (int i = 0; i < Number_vertices; i++) {
        cout << "  Вершина " << (i + 1) << ": степень " << Аrray_degrees[i];
        if (Аrray_degrees[i] % 2 == 0) {
            cout << " (четная)" << endl;
        }
        else {
            cout << " (нечетная)" << endl;
            oddVertices[oddCount++] = i;
        }
    }

    cout << "\nВершины с нечетной степенью: ";
    for (int i = 0; i < oddCount; i++) {
        cout << (oddVertices[i] + 1) << " ";
    }
    cout << endl;

    if (oddCount == 0) {
        cout << "Граф эйлеров! Все степени четные. Модификация не требуется." << endl;
    }
    else if (oddCount == 2) {
        cout << "Граф полуэйлеров! Существует эйлерова цепь." << endl;
    }
    else {
        cout << "Граф не эйлеров! Нечетных вершин: " << oddCount << endl;
        cout << "\nМодификация графа:" << endl;
        cout << "   " << endl;

        // УНИВЕРСАЛЬНАЯ модификация (вместо хардкода)
        for (int i = 0; i < oddCount - 1; i += 2) {
            addEdge(oddVertices[i], oddVertices[i + 1]);
            cout << "Добавлено ребро: (" << (oddVertices[i] + 1)
                << ", " << (oddVertices[i + 1] + 1) << ")" << endl;
        }

        getDegrees(Аrray_degrees);
        cout << "\nНовые степени вершин:" << endl;
        for (int i = 0; i < Number_vertices; i++) {
            cout << "  Вершина " << (i + 1) << ": степень " << Аrray_degrees[i] << endl;
        }
    }

    // Поиск эйлерова цикла
    cout << "\nПоиск эйлерова цикла (алгоритм Флери)..." << endl;
    int eulerPath[MAX_PATH];
    int eulerLen = findEulerCycle(eulerPath);

    cout << "Эйлеров цикл: ";
    for (int i = 0; i < eulerLen; i++) {
        cout << (eulerPath[i] + 1);
        if (i < eulerLen - 1) {
            cout << " -> ";
        }
    }
    cout << endl;

    // Создаем исходный граф заново (без модификаций для эйлерова)
    for (int i = 0; i < MAX_V; i++) {
        for (int j = 0; j < MAX_V; j++) {
            Matrix_adj[i][j] = 0;
        }
    }

    addEdge(0, 1); // Повторное заполнение матрицы смежности ребрами исходного графа
    addEdge(0, 7);
    addEdge(1, 3); 
    addEdge(1, 5); 
    addEdge(1, 7);
    addEdge(2, 3); 
    addEdge(2, 6);
    addEdge(3, 4); 
    addEdge(3, 5);
    addEdge(4, 5);
    addEdge(5, 7);
    addEdge(6, 7);

    // Проверка условия Дирака
    getDegrees(Аrray_degrees);
    bool diracCondition = true;
    for (int i = 0; i < Number_vertices; i++) {
        if (Аrray_degrees[i] < Number_vertices / 2) {
            diracCondition = false;
            break;
        }
    }
    cout << "Условие Дирака (степень >= " << (Number_vertices / 2) << "): "
        << (diracCondition ? "выполняется" : "не выполняется") << endl;

    cout << "\nПоиск гамильтонова цикла (перебор с возвратом)..." << endl;
    int hamiltonPath[MAX_V + 1];

    if (findHamiltonCycle(hamiltonPath)) {
        cout << "Гамильтонов цикл найден: ";
        for (int i = 0; i <= Number_vertices; i++) {
            cout << (hamiltonPath[i] + 1);
            if (i < Number_vertices) {
                cout << " -> ";
            }
        }
        cout << endl;
    }
    else {
        cout << "Гамильтонов цикл не найден в исходном графе." << endl;
        cout << "Требуется модификация графа (добавление ребер)." << endl;
    }

    return 0;
}