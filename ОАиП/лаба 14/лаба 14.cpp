#include <iostream>
#include <string> 

using namespace std;

const int TABLE_SIZE = 13;

struct Subscriber {
    string email;
    string surname;
    int creation_year;
    Subscriber* next;
};

Subscriber* table[TABLE_SIZE] = { nullptr };

int hashFunction(int key) {
    return key % TABLE_SIZE;
}

// Функция добавления абонента
void addSubscriber(string email, string surname, int year) {
    int index = hashFunction(year);

    Subscriber* newSub = new Subscriber{ email, surname, year, nullptr };

    if (table[index] == nullptr) {
        table[index] = newSub;
    }
    else {
        newSub->next = table[index];
        table[index] = newSub;
    }

    cout << "Абонент добавлен!\n";
}

// Функция поиска по году
void findSubscribersByYear(int year) {
    int index = hashFunction(year);
    cout << "Абоненты за " << year << " год:\n";
    bool found = false;

    Subscriber* current = table[index];
    while (current != nullptr) {
        if (current->creation_year == year) {
            cout << "Email: " << current->email << ", Фамилия: " << current->surname << endl;
            found = true;
        }
        current = current->next;
    }

    if (!found) {
        cout << "Абоненты не найдены.\n";
    }
}

// Функция удаления абонента
void removeSubscriber(string email, int year) {
    int index = hashFunction(year);

    Subscriber* current = table[index];
    Subscriber* prev = nullptr;

    while (current != nullptr) {
        if (current->email == email && current->creation_year == year) {
            if (prev == nullptr) {
                table[index] = current->next;
            }
            else {
                prev->next = current->next;
            }

            delete current;
            cout << "Абонент " << email << " удален!\n";
            return;
        }
        prev = current;
        current = current->next;
    }

    cout << "Абонент не найден.\n";
}

void displayTable() {
    cout << "\nХеш-таблица email-абонентов:\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << "[" << i << "]: ";
        Subscriber* current = table[i];
        while (current != nullptr) {
            cout << "{" << current->email << ", " << current->surname << ", " << current->creation_year << "} ";
            current = current->next;
        }
        cout << endl;
    }
}

void displayMenu() {
    cout << "\nМеню:\n";
    cout << "1. Добавить абонента\n";
    cout << "2. Найти абонента по году\n";
    cout << "3. Удалить абонента\n";
    cout << "4. Показать хеш-таблицу\n";
    cout << "0. Выход\n";
    cout << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    system("chcp 1251");
    system("pause");
    int choice;

    do {
        displayMenu();
        cin >> choice;
        cin.ignore();

        string email, surname;
        int year;

        switch (choice) {
        case 1:
            cout << "Введите email: ";
            getline(cin, email);
            cout << "Введите фамилию: ";
            getline(cin, surname);
            cout << "Введите год создания: ";
            cin >> year;
            cin.ignore();
            addSubscriber(email, surname, year);
            break;
        case 2:
            cout << "Введите год: ";
            cin >> year;
            cin.ignore();
            findSubscribersByYear(year);
            break;
        case 3:
            cout << "Введите email: ";
            getline(cin, email);
            cout << "Введите год: ";
            cin >> year;
            cin.ignore();
            removeSubscriber(email, year);
            break;
        case 4:
            displayTable();
            break;
        case 0:
            cout << "Выход из программы...\n";
            break;
        default:
            cout << "Неверный ввод! Попробуйте снова.\n";
        }
    } while (choice != 0);

    for (int i = 0; i < TABLE_SIZE; i++) {
        while (table[i] != nullptr) {
            Subscriber* temp = table[i];
            table[i] = table[i]->next;
            delete temp;
        }
    }

    return 0;
}
