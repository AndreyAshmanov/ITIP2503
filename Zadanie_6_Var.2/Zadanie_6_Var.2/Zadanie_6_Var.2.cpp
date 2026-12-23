// Zadanie_6_Var.2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>

using namespace std;


class Detail //Класс Детали
{
protected:
    string Name;
    string Material;
    double Weight;
public:
    Detail() {
        Name = "Неизвестно";
        Material = "Неизвестно";
        Weight = 0.0;
    }

    Detail(string n, string m, double w) {
        Name = n;
        Material = m;
        setWeight(w);
    }

    string getName()  const { // Возвращение наименование детали
        return Name;
    }
    string getMaterial() const { // Возвращение материала детали
        return Material;
    }
    double getWeight() const { // Возвращение вес детали
        return Weight;
    }

    void setName(string n) {
        if (!n.empty()) {
            Name = n;
        }
        else {
            cout << "Ошибка! Название не может быть пустым!!!" << endl;
        }
    }

    void setMaterial(string m) {
        if (!m.empty()) {
            Material = m;
        }
        else {
            cout << "Ошибка! Материал не может быть пустым!!!" << endl;
        }
    }

    void setWeight(double w) {
        if (w > 0) {
            Weight = w;
        }
        else {
            cout << "Ошибка! Вес должен быть больше 0!!!" << endl;
        }
    }

    void Display() const { // Отображение
        cout << "---Деталь---" << endl;
        cout << "Название: " << Name << endl;
        cout << "Материал: " << Material << endl;
        cout << "Вес: " << Weight << endl;
    }
};

class Node : public Detail//Класс Узел
{
protected:
    int Number_of_parts;
public:
    Node() : Detail() {
        Number_of_parts = 0;
    }
    Node(string n, string m, double w, int n_of_p) : Detail(n, m, w) { // Параметризованный конструктор: передает базовые поля в Detail и задает количество деталей
        setNumberOfParts(n_of_p);
    }

    int getNumberOfParts() const { // Возвращает количество деталей в узле
        return Number_of_parts;
    }

    void setNumberOfParts(int n_of_p) {
        if (n_of_p > 0) {
            Number_of_parts = n_of_p;
        }
        else {
            cout << "Ошибка! Кол-во деталий должен быть больше 0!!!" << endl;
        }
    }

    void Display() const { // Отображение
        Detail::Display();
        cout << "Тип: Узел" << endl;
        cout << "Кол-во деталий: " << Number_of_parts << endl;
    }
};

class Mechanism : public Node//Класс Механизм
{
protected:
    double Power_in_watts;
    string Purpose;
public:
    Mechanism() : Node() {
        Power_in_watts = 0.0;
        Purpose = "Неизвестно";
    }
    Mechanism(string n, string m, double w, int n_of_p, double p_in_w, string p) : Node(n, m, w, n_of_p) { // Параметризованный конструктор: инициализирует поля узла, мощность и назначение механизма
        setPowerInWatts(p_in_w);
        setPurpose(p);
    }

    double getPowerInWatts() const { // Возвращает мощность механизма в ваттах
        return Power_in_watts;
    }

    string getPurpose() const { // Возвращает назначение механизма
        return Purpose;
    }

    void setPowerInWatts(double p_in_w) {
        if (p_in_w > 0) {
            Power_in_watts = p_in_w;
        }
        else {
            cout << "Ошибка! Мощьность не может быть отрицательной!!!" << endl;
        }
    }

    void setPurpose(string p) {
        if (!p.empty()) {
            Purpose = p;
        }
        else {
            cout << "Ошибка! Назначение не может быть пустым!!!" << endl;
        }
    }

    void Display() const { // Отображение
        Node::Display();
        cout << "Класс: Механизм" << endl;
        cout << "Мощность: " << Power_in_watts << " Вт" << endl;
        cout << "Назначение: " << Purpose << endl;
    }
};

class Product : public Mechanism//Класс Изделие
{
protected:
    double Price_in_rubles;
    int Warranty_in_years;
public:
    Product() : Mechanism() {
        Price_in_rubles = 0.0;
        Warranty_in_years = 0;
    }

    Product(string n, string m, double w, int n_of_p, 
        double p_in_w, string p, double p_in_r, int w_in_y) 
        : Mechanism (n, m, w, n_of_p, p_in_w, p) { // Параметризованный конструктор: задает все характеристики механизма, цену и срок гарантии
        setPriceInRubles(p_in_r);
        setWarrantyInYears(w_in_y);
    }

    double getPriceInRubles() const { // Возвращает цену изделия в рублях
        return Price_in_rubles;
    }

    int getWarrantyInYears() const { // Возвращает срок гарантии на изделие в годах
        return Warranty_in_years;
    }

    void setPriceInRubles(double p_in_r) {
        if (p_in_r > 0) {
            Price_in_rubles = p_in_r;
        }
        else {
            cout << "Ошибка! Цена должна быть больше 0!!!" << endl;
        }
    }

    void setWarrantyInYears(int w_in_y) {
        if (w_in_y >= 0) {
            Warranty_in_years = w_in_y;
        }
        else {
            cout << "Ошибка! Гарантия не может быть отрицательной!!!" << endl;
        }
    }

    void Display() const { // Отображение
        Mechanism::Display();
        cout << ">>> ИЗДЕЛИЕ <<<" << endl;
        cout << "Цена: " << Price_in_rubles << " руб." << endl;
        cout << "Грантия: " << Warranty_in_years << " лет" << endl;
        cout << "------------------------" << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "ru");

    cout << "1. Создание изделия через конструктор:" << endl;
    Product product("Редуктор цилиндрический", "Сталь 45", 25.5, 42, 750.0, "Передача крутящего момента", 18500.0, 2);
    product.Display();

    cout << "\n2. Попытка установить некорректные данные (инкапсуляция):" << endl;
    product.setWeight(-10.0);
    product.setPriceInRubles(-500.0);
    product.setNumberOfParts(0);

    cout << "\n3. Корректное изменение данных через сеттеры:" << endl;
    product.setPriceInRubles(22000.0);
    product.setWarrantyInYears(3);
    product.setPowerInWatts(800.0);
    product.Display();

    cout << "\n4. Получение данных через геттеры:" << endl;
    cout << "Название: " << product.getName() << endl;
    cout << "Мтериал: " << product.getMaterial() << endl;
    cout << "Вес: " << product.getWeight() << endl;
    cout << "Кол-во деталий" << product.getNumberOfParts() << endl;
    cout << "Мощность: " << product.getPowerInWatts() << " Вт" << endl;
    cout << "Цена: " << product.getPriceInRubles() << " руб." << endl;
    cout << "Гарантия: " << product.getWarrantyInYears() << " лет" << endl;

    cout << "\n5. Другие объекты иерархии:" << endl << endl;

    cout << "Объект класса Деталь:" << endl;
    Detail d1("Болт М10", "Сталь", 0.05);
    d1.Display();

    cout << "\nОбъект класса Узел:" << endl;
    Node n1("Подшипниковый узел", "Чугун", 3.2, 8);
    n1.Display();

    cout << "\nОбъект класса Механизм:" << endl;
    Mechanism m1("Насос центробежный", "Нерж. сталь", 12.0, 25, 1500.0, "Перекачка жидкости");
    m1.Display();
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
