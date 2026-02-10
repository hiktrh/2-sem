#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    setlocale(LC_ALL, "rus");

    int n;
    cout << "Введите до какого числа должен происходить поиск: ";
    cin >> n;

    int left = 0, right = n;
    int mid, choice = 0, iter = 0;

    mid = ceil(((double)left + right) / 2);

    while (choice != 3)
    {
        iter++;

        if (left > right)
        {
            cout << "Ошибка: диапазон исчерпан! Проверьте корректность ваших ответов." << endl;
            return 1;
        }

        cout << "Ваше число " << mid << "?" << endl;
        cout << "Введите 1 - много, 2 - мало, 3 - угадал: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            right = mid;
            mid = ceil(((double)left + right) / 2);
            continue;

        case 2:
            left = mid;
            mid = ceil(((double)left + right) / 2);
            continue;

        case 3:
            cout << endl << "Ваше число " << mid << endl;
            continue;

        default:
            cout << "Неверный ввод! Используйте 1, 2 или 3." << endl;
            continue;
        }
    }

    cout << "Количество итераций: " << iter << endl;

    int maxSteps = ceil(log2(n));
    cout << "Максимальное количество шагов = " << maxSteps << endl;

    int current = n;
    for (int i = 0; i <= maxSteps; i++)
    {
        cout << current << endl;
        current = (current + 1) / 2;
    }

    return 0;
}
