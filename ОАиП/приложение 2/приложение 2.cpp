#include "List.h"
#include <iostream>
#include <windows.h>
using namespace std;

struct Guest {
    char surname[30];
    char passport[20];
    char arrivalDate[11];
    char departureDate[11];
    int roomNumber;
    char roomType[20];
};

void printGuest(void* data) {
    Guest* guest = (Guest*)data;
    cout << "Фамилия: " << guest->surname << endl;
    cout << "Паспорт: " << guest->passport << endl;
    cout << "Дата приезда: " << guest->arrivalDate << endl;
    cout << "Дата отъезда: " << guest->departureDate << endl;
    cout << "Номер комнаты: " << guest->roomNumber << endl;
    cout << "Тип размещения: " << guest->roomType << endl;
    cout << "---------------------------------" << endl;
}

bool compareBySurname(void* data, void* key) {
    Guest* guest = (Guest*)data;
    char* surname = (char*)key;
    return strcmp(guest->surname, surname) == 0;
}

void displayMenu() {
    cout << "\nМеню управления гостиницей:" << endl;
    cout << "1. Добавить гостя" << endl;
    cout << "2. Удалить гостя" << endl;
    cout << "3. Найти гостя по фамилии" << endl;
    cout << "4. Показать всех гостей" << endl;
    cout << "5. Подсчитать количество гостей" << endl;
    cout << "6. Удалить весь список гостей" << endl;
    cout << "7. Выход" << endl;
    cout << "Выберите действие: ";
}

Guest* createGuest() {
    Guest* guest = new Guest();
    cout << "Введите фамилию: ";
    cin.getline(guest->surname, 30);
    cout << "Введите паспортные данные: ";
    cin.getline(guest->passport, 20);
    cout << "Дата приезда : ";
    cin.getline(guest->arrivalDate, 11);
    cout << "Дата отъезда : ";
    cin.getline(guest->departureDate, 11);
    cout << "Номер комнаты: ";
    cin >> guest->roomNumber;
    cin.ignore();
    cout << "Тип размещения (люкс, одноместный, двухместный, трехместный, апартаменты): ";
    cin.getline(guest->roomType, 20);
    return guest;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Object hotel = Create();
    int choice;
    char surname[30];

    do {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            Guest* newGuest = createGuest();
            hotel.Insert(newGuest);
            cout << "Гость добавлен!" << endl;
            break;
        }
        case 2: {
            cout << "Введите фамилию гостя для удаления: ";
            cin.getline(surname, 30);
            if (hotel.Delete(surname, compareBySurname)) {
                cout << "Гость удален!" << endl;
            }
            else {
                cout << "Гость не найден!" << endl;
            }
            break;
        }
        case 3: {
            cout << "Введите фамилию гостя: ";
            cin.getline(surname, 30);
            Element* found = hotel.Search(surname, compareBySurname);
            if (found != nullptr) {
                cout << "\nНайденный гость:" << endl;
                printGuest(found->Data);
            }
            else {
                cout << "Гость не найден!" << endl;
            }
            break;
        }
        case 4: {
            cout << "\nСписок всех гостей:" << endl;
            hotel.PrintList(printGuest);
            break;
        }
        case 5: {
            cout << "Количество гостей: " << hotel.CountList() << endl;
            break;
        }
        case 6: {
            hotel.DeleteList();
            cout << "Список гостей очищен!" << endl;
            break;
        }
        case 7: {
            hotel.DeleteList();
            cout << "Выход из программы..." << endl;
            break;
        }
        default: {
            cout << "Неверный выбор! Попробуйте снова." << endl;
        }
        }
    } while (choice != 7);

    return 0;
}