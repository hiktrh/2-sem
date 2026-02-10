#include <iostream>
#include <cmath> 
using namespace std;

int numsq(int a, int b) {
    // Условие завершения рекурсии
    if (b == 0) {
        return 0; //если одна сторона равна 0
    }

    // Рекурсивное разбиение прямоугольника
    return floor(a / b) + numsq(b, a % b);
}

int main() {
    setlocale(LC_ALL, "RU");
    int a, b;

    cout << "Введите длины сторон прямоугольника (a и b): ";
    cin >> a >> b;

    cout << "Количество квадратов: " << numsq(a, b) << endl;

    return 0;
}
