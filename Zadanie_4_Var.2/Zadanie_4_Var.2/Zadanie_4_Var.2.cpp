#include <iostream>
#include <limits>

using namespace std;

const int N = 8;
const int INF = numeric_limits<int>::max();


double dist[N][N] = {
    {  0,   4, INF, INF, INF, INF, INF,   3},
    {  4,   0, INF,   3, INF,   6, INF,   2},
    {INF, INF,   0,   5, INF, INF,   4, INF},
    {INF,   3,   5,   0,   2,   3, INF, INF},
    {INF, INF, INF,   2,   0,   5, INF, INF},
    {INF,   6, INF,   3,   5,   0, INF,   2},
    {INF, INF,   4, INF, INF, INF,   0,   5},
    {  3,   2, INF, INF, INF,   2,   5,   0}
};

int cities[N];
bool used[N];
int num_cities;

double min_cost = INF;
int best_path[N];
int path_count = 0;
int valid_path_count = 0;

void print_route(int depth) { // Выводит на экран текущий замкнутый маршрут с началом и концом в городе 1
    cout << "1";
    for (int i = 0; i < depth; i++) {
        cout << " -> " << cities[i] + 1;
    }
    cout << " -> 1";
}

void generate_permutations(int depth) { // Рекурсивно перебирает все перестановки городов, проверяет существование пути, считает его стоимость и находит минимальную
    if (depth == num_cities) { // Если маршрут через все города составлен, проверяем его существование и считаем стоимость
        double current_cost = 0;
        bool is_valid = true;
        int prev_city = 0;

        for (int i = 0; i < num_cities; i++) { // Последовательно проверяем наличие дорог между городами и суммируем стоимость билетов
            int current_city = cities[i];

            if (dist[prev_city][current_city] == INF) {
                is_valid = false;
                break;
            }
            current_cost += dist[prev_city][current_city];
            prev_city = current_city;
        }

        if (is_valid && dist[prev_city][0] != INF) { // Проверяем возможность вернуться из последнего города в начальный город 1 и добавляем цену билета
            current_cost += dist[prev_city][0];
        }
        else {
            is_valid = false;
        }
        
        print_route(depth);
        cout << "\t| ";

        if (is_valid) {
            valid_path_count++;
            cout << (int)current_cost << " руб." << endl;
            if (current_cost < min_cost) {
                min_cost = current_cost;
                for (int i = 0; i < num_cities; i++) {
                    best_path[i] = cities[i];
                }
            }
        }
        else {
            cout << "Маршрут невозможен" << endl;
        }

        path_count++;
        return;
    }

    for (int i = 1; i < N; i++) { // Перебираем все еще не посещенные города для следующего шага маршрута (поиск с возвратом)
        if (!used[i]) {
            used[i] = true;
            cities[depth] = i;
            generate_permutations(depth + 1);
            used[i] = false;
        }
    }
}

int main()
{
    setlocale(LC_ALL, "rus");

    num_cities = N - 1;

    for (int i = 0; i < N; i++) {
        used[i] = false;
    }


    cout << "Маршрут\t\t\t| Стоимость" << endl;
    cout << "----------------------------------------" << endl;

    generate_permutations(0); // Печатаем шапку таблицы и запускаем рекурсивный перебор всех маршрутов из города 1

    cout << endl << "========================================" << endl;
    if (min_cost != INF) { // Если найден хотя бы один замкнутый маршрут, выводим оптимальный путь и его минимальную стоимость
        cout << "ОПТИМАЛЬНЫЙ МАРШРУТ:" << endl;
        cout << "1";
        for (int i = 0; i < num_cities; i++) {
            cout << " -> " << best_path[i] + 1;
        }
        cout << " -> 1" << endl;
        cout << "НАИМЕНЬШАЯ СУММА ЗАТРАТ: " << (int)min_cost << " руб." << endl;
    }
    else {
        cout << "Невозможно посетить всех друзей и вернуться домой." << endl;
    }
    cout << "========================================" << endl;
    cout << "Всего проверено маршрутов: " << path_count << endl;
    cout << "Всего возможных маршрутов: " << valid_path_count << endl; // Вывод нового счетчика
    cout << "========================================" << endl;
    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
