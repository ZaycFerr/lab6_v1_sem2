#include <iostream>
#include <stdexcept>
#include <string>
#include <iomanip>

using namespace std;

// Класс "Время"
class Time {
private:
    int hours;
    int minutes;
    int seconds;

    // Вспомогательная функция для проверки корректности времени
    static bool isValidTime(int h, int m, int s) {
        return (h >= 0 && h <= 23) &&
               (m >= 0 && m <= 59) &&
               (s >= 0 && s <= 59);
    }

public:
    // Конструктор с инициализацией
    Time(int h, int m, int s) : hours(h), minutes(m), seconds(s) {
        if (!isValidTime(hours, minutes, seconds)) {
            throw InvalidTimeException(*this);
        }
    }

    // Геттеры
    int getHours() const { return hours; }
    int getMinutes() const { return minutes; }
    int getSeconds() const { return seconds; }

    // Метод для вывода времени
    void print() const {
        cout << setfill('0') << setw(2) << hours << ":"
             << setw(2) << minutes << ":"
             << setw(2) << seconds << endl;
    }

    // Класс исключения, производный от out_of_range
    class InvalidTimeException : public out_of_range {
    private:
        int invalidHours;
        int invalidMinutes;
        int invalidSeconds;

    public:
        // Конструктор исключения с сохранением некорректных данных времени
        explicit InvalidTimeException(const Time& invalidTime)
            : out_of_range("Ошибка: Некорректное время!"),
              invalidHours(invalidTime.hours),
              invalidMinutes(invalidTime.minutes),
              invalidSeconds(invalidTime.seconds) {}

        // Метод для печати всех данных ошибки
        void printErrorData() const {
            cout << "=== Исключение InvalidTimeException ===" << endl;
            cout << "Сообщение: " << what() << endl;
            cout << "Недопустимые параметры объекта Time: "
                 << invalidHours << " ч, "
                 << invalidMinutes << " мин, "
                 << invalidSeconds << " сек" << endl;
            cout << "Причина: ";

            if (invalidHours < 0 || invalidHours > 23)
                cout << "часы должны быть в диапазоне 0-23; ";
            if (invalidMinutes < 0 || invalidMinutes > 59)
                cout << "минуты должны быть в диапазоне 0-59; ";
            if (invalidSeconds < 0 || invalidSeconds > 59)
                cout << "секунды должны быть в диапазоне 0-59; ";
            cout << endl;
        }
    };
};

int main() {
    setlocale(LC_ALL, "ru_RU");

    // ===== Демонстрация 1: Без возникновения исключения =====
    cout << "=== Демонстрация 1: Корректные данные ===" << endl;
    try {
        Time t1(14, 30, 45);
        cout << "Объект Time успешно создан: ";
        t1.print();
    }
    catch (const Time::InvalidTimeException& e) {
        e.printErrorData();
    }
    cout << endl;

    // ===== Демонстрация 2: С возникновением исключения (некорректные часы) =====
    cout << "=== Демонстрация 2: Некорректные часы (25) ===" << endl;
    try {
        Time t2(25, 10, 5);
        cout << "Объект Time успешно создан: "; // Эта строка не выполнится
        t2.print();
    }
    catch (const Time::InvalidTimeException& e) {
        e.printErrorData();
    }
    cout << endl;

    // ===== Демонстрация 3: Некорректные минуты =====
    cout << "=== Демонстрация 3: Некорректные минуты (75) ===" << endl;
    try {
        Time t3(12, 75, 30);
        t3.print();
    }
    catch (const Time::InvalidTimeException& e) {
        e.printErrorData();
    }
    cout << endl;

    // ===== Демонстрация 4: Некорректные секунды =====
    cout << "=== Демонстрация 4: Некорректные секунды (99) ===" << endl;
    try {
        Time t4(8, 20, 99);
        t4.print();
    }
    catch (const Time::InvalidTimeException& e) {
        e.printErrorData();
    }
    cout << endl;

    // ===== Демонстрация 5: Отрицательные значения =====
    cout << "=== Демонстрация 5: Отрицательное значение (-1 час) ===" << endl;
    try {
        Time t5(-1, 0, 0);
        t5.print();
    }
    catch (const Time::InvalidTimeException& e) {
        e.printErrorData();
    }

    return 0;
}