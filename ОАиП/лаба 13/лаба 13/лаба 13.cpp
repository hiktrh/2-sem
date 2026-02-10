#include "Hash.h"
#include <iostream>

using namespace std;

void showMenu() {
    cout << "\nМеню:\n"
        << "1 - Вывод таблицы\n"
        << "2 - Добавить элемент\n"
        << "3 - Удалить по ключу\n"
        << "4 - Найти по ключу\n"
        << "5 - Измерить время поиска и экспорт в CSV\n"
        << "0 - Выход\n"
        << "Выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    int siz, choice, k;
    cout << "Введите размер хеш-таблицы: ";
    cin >> siz;
    Object* H = create(siz, key);
    string s;

    while (true) {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 0:
            destroy(H);
            return 0;

        case 1:
            H->scan(AAA_print);
            break;

        case 2: {
            cout << "Ключ: ";
            cin >> k;
            cout << "Значение: ";
            cin.ignore();
            getline(cin, s);
            AAA* a = new AAA(k, s);
            if (H->insert(a))
                cout << "Добавлено!\n";
            else {
                cout << "Таблица полна!\n";
                delete a;
            }
            break;
        }

        case 3: {
            cout << "Ключ для удаления: ";
            cin >> k;
            void* res = H->deleteByKey(k);
            if (res) {
                cout << "Удалено: ";
                AAA_print(res);
                cout << endl;
                delete (AAA*)res;
            }
            else {
                cout << "Не найдено!\n";
            }
            break;
        }

        case 4: {
            cout << "Ключ для поиска: ";
            cin >> k;
            void* res = H->search(k);
            if (res) {
                cout << "Найдено: ";
                AAA_print(res);
                cout << endl;
            }
            else {
                cout << "Не найдено!\n";
            }
            break;
        }

        case 5:
            H->measureAndExport("search_results.csv");
            break;

        default:
            cout << "Неверный выбор!\n";
        }
    }
}