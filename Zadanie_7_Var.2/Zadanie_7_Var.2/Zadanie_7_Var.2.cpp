// Zadanie_7_Var.2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

class IInterfaceOne {
public:
    virtual void Show() = 0;
    virtual ~IInterfaceOne() = default; // Диструктор
};

class IInterfaceTwo {
public:
    virtual void Print() = 0;
    virtual ~IInterfaceTwo() = default; // Диструктор
};

class IInterfaceThree {
public:
    virtual void Output() = 0;
    virtual ~IInterfaceThree() = default; // Диструктор
};

class Writing_style : public IInterfaceOne, public IInterfaceTwo, public IInterfaceThree // Базовый класс, реализующий три интерфейса и задающий виртуальный метод Display()
{
public:
    string Title;
    string Author;
    string Text;

    Writing_style(string author, string title) : Author(author), Title(title), Text("") {} // Конструктор: инициализирует автора, название и пустой текст произведения

    virtual ~Writing_style() = default; // Диструктор
    
    virtual void Display() {
        cout << Author << " \"" << Title << "\"" << endl;
    }

    void Show() override { // Реализация метода интерфейса IInterfaceOne
        cout << "[Show] " << Author << " - " << Title << endl;
    }

    void Print() override { // Реализация метода интерфейса IInterfaceTwo
        cout << "[Print] " << Author << " - " << Title << endl;
    }

    void Output() override { // Реализация метода интерфейса IInterfaceThree
        cout << "[Output] " << Author << " - " << Title << endl;
    }
};

class Poem : public Writing_style//Стихотворение
{
public:
    string Genre;

    Poem(string author, string title, string genre) : Writing_style(author, title), Genre(genre) {} // Конструктор стихотворения: передает базовые данные в Writing_style и задает жанр

    void Display() override { // Переопределенный метод вывода информации
        cout << Author << " " << Title << " - " << Genre << " (стихотворение)" << endl;
    }
};

class Prose : public Writing_style // Производный класс «Проза», добавляющий издательство
{
public:
    string Publisher;

    Prose(string author, string title, string publisher) : Writing_style(author, title), Publisher(publisher) {}

    void Display(){ // Метод вывода информации
        cout << Author << " " << Title << " - изд. " << Publisher << endl;
    }
};

class Rhyme : public Writing_style // Производный класс «Рифма», добавляющий схему рифмовки
{
public:
    string Scheme;

    Rhyme(string author, string title, string scheme) : Writing_style(author, title), Scheme(scheme) {} // Конструктор рифмы: передает базовые данные в Writing_style и задает схему рифмовки

    void Display() override { // Переопределенный метод, вызывающий базовый Display() и дополняющий его схемой рифмовки
        Writing_style::Display();
        cout << "  Схема рифмовки:  " << Scheme << endl;
    }
};

class Literary_work //Литературная произведение
{
public:
    string Title;
    string Author;

    Literary_work(string author, string title) : Author(author), Title(title) {} // Конструктор абстрактного класса: задает автора и название

    virtual void Display() = 0;
};

class Novel : public Literary_work // Конкретный класс-наследник «Роман», добавляющий количество страниц
{
public:
    int Pages;
    
    Novel(string author, string title, int pages) : Literary_work(author, title), Pages(pages) {} // Конструктор романа: инициализирует базовые поля и число страниц

    void Display() override { // Обязательная реализация чисто виртуального метода Display() для романа
        cout << "[Абстрактный] " << Author << " " << Title << ", стр.: " << Pages << endl;
    }
};

class Circulation // Класс «Тираж», демонстрирующий перегрузку операторов сложения и сравнения
{
public:
    string Name;
    int Amount;
    double Price;

    Circulation(string name, int amount, double price) : Name(name), Amount(amount), Price(price) {} // Конструктор тиража: задает название, количество экземпляров и цену

    Circulation operator+(const Circulation& other) const { // Перегрузка оператора '+': объединяет названия, суммирует тиражи и цены
        return Circulation(this->Name + "+" + other.Name,
            this->Amount + other.Amount,
            this->Price + other.Price);
    }

    bool operator<(const Circulation& other) const { // Перегрузка оператора '<': сравнивает объекты по размеру тиража
        if (this->Amount < other.Amount) {
            return true;
        }
        else {
            return false;
        }
    }

    bool operator>(const Circulation& other) const { // Перегрузка оператора '>': сравнивает объекты по размеру тиража
        if (this->Amount > other.Amount) {
            return true;
        }
        else {
            return false;
        }
    }

    void Print() const { // Выводит сводную информацию о тираже и цене
        cout << Name << ": тираж=" << Amount << ", цена=" << Price << endl;
    }
};

class AnonType { // Вспомогательный класс для имитации анонимного типа данных
public:
    string Name;
    int Age;
    AnonType(string name, int age) : Name(name), Age(age) {}
};

int main()
{
    setlocale(LC_ALL, "rus");

    // Устанавливаем кодовую страницу Windows-1251 для корректного ввода и вывода кириллицы в консоли
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== 1. Обычное наследование ===" << endl;
    Writing_style ws("Пушкин", "Евгений Онегин");
    ws.Display();

    cout << "\n=== 2. Переопределение override ===" << endl;
    Poem p("Есенин", "Берёза", "лирика");
    p.Display();

    cout << "\n=== 3. Скрытие метода ===" << endl;
    Prose pr("Достоевский", "Преступление и наказание", "Азбука");
    pr.Display();

    cout << "\n=== 4. Использование base:: ===" << endl;
    Rhyme r("Маяковский", "Стихи о паспорте", "AABB");
    r.Display();

    cout << "\n=== 5. Полиморфизм ===" << endl;
    Writing_style* poly[4];
    poly[0] = new Writing_style("Чехов", "Каштанка");
    poly[1] = new Poem("Блок", "Ночь, улица", "лирика");
    poly[2] = new Prose("Булгаков", "Мастер и Маргарита", "АСТ");
    poly[3] = new Rhyme("Цветаева", "Мне нравится", "ABAB");

    for (int i = 0; i < 4; i++) {
        poly[i]->Display();
        delete poly[i];
    }

    cout << "\n=== 6. Абстрактный класс ===" << endl;
    Novel n("Толстой", "Война и мир", 1225);
    n.Display();

    cout << "\n=== 7. Перегрузка операторов ===" << endl;
    Circulation c1("Пушкин.Стихи", 5000, 450.0);
    Circulation c2("Лермонтов.Стихи", 3000, 380.0);
    Circulation c3 = c1 + c2;
    c3.Print();

    if (c1 > c2) {
        cout << c1.Name << " > " << c2.Name << endl;
    }

    if (c2 < c1) {
        cout << c2.Name << " < " << c1.Name << endl;
    }

    cout << "\n=== 8. Анонимный тип ===" << endl;
    auto user = AnonType("Том", 34);
    auto student = AnonType("Алиса", 21);
    cout << user.Name << ", возраст " << user.Age << endl;
    cout << student.Name << ", возраст " << student.Age << endl;

    cout << "\n=== 9. Ввод данных ===" << endl;
    string Auth; // Объявляем переменные для считывания данных нового стихотворения с клавиатуры
    string Name;
    string Genre;

    // Считываем поля с клавиатуры с учетом пробелов, создаем объект Poem и выводим информацию о нем
    cout << "Введите автора стихотворения: "; 
    getline(cin, Auth);
    cout << "Введите название: "; 
    getline(cin, Name);
    cout << "Введите жанр: "; 
    getline(cin, Genre);
    Poem inputPoem(Auth, Name, Genre);
    inputPoem.Display();

    cout << "\n=== 10. Демонстрация интерфейсов ===" << endl;
    inputPoem.Show();
    inputPoem.Print();
    inputPoem.Output();

    return 0;
}