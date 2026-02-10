#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

enum Gender {
    Male,
    Female
};

struct Date {
    unsigned int day : 5;
    unsigned int month : 4;
    unsigned int year : 23;
};

struct Citizen {
    string lastName;
    string firstName;
    string middleName;
    Date birthDate;
    string address;
    Gender gender;
};

Citizen citizens[100];
int citizenCount = 0;

void addCitizen();
void displayCitizens();
void deleteCitizen();
void searchByYear();
void menu();

int main() {
    setlocale(LC_ALL, "Russian");
    menu();
    return 0;
}

void addCitizen() {
    if (citizenCount >= 100) {
        cout << "Превышено максимальное количество горожан!\n";
        return;
    }
    Citizen citizen;
    cout << "Введите фамилию: ";
    cin >> citizen.lastName;
    cout << "Введите имя: ";
    cin >> citizen.firstName;
    cout << "Введите отчество: ";
    cin >> citizen.middleName;

    unsigned int day, month, year;
    cout << "Введите дату рождения (день месяц год): ";
    cin >> day >> month >> year;
    citizen.birthDate.day = day;
    citizen.birthDate.month = month;
    citizen.birthDate.year = year;

    cout << "Введите адрес: ";
    cin.ignore();
    getline(cin, citizen.address);
    int gender;
    cout << "Введите пол (0 - мужской, 1 - женский): ";
    cin >> gender;
    citizen.gender = static_cast<Gender>(gender);
    citizens[citizenCount++] = citizen;
    cout << "Горожанин добавлен!\n";
}

void displayCitizens() {
    cout << setw(15) << left << "Фамилия"
        << setw(15) << left << "Имя"
        << setw(15) << left << "Отчество"
        << setw(10) << left << "Дата"
        << setw(20) << left << "Адрес"
        << setw(10) << left << "Пол" << endl;

    for (int i = 0; i < citizenCount; ++i) {
        const Citizen& citizen = citizens[i];
        cout << setw(15) << left << citizen.lastName
            << setw(15) << left << citizen.firstName
            << setw(15) << left << citizen.middleName
            << setw(2) << setfill('0') << right << citizen.birthDate.day << "."
            << setw(2) << setfill('0') << right << citizen.birthDate.month << "."
            << setw(4) << setfill('0') << right << citizen.birthDate.year << "  "
            << setw(20) << left << setfill(' ') << citizen.address
            << setw(10) << left << (citizen.gender == Male ? "Мужской" : "Женский") << endl;
    }
}

void deleteCitizen() {
    string lastName;
    cout << "Введите фамилию для удаления: ";
    cin >> lastName;
    for (int i = 0; i < citizenCount; ++i) {
        if (citizens[i].lastName == lastName) {
            for (int j = i; j < citizenCount - 1; ++j) {
                citizens[j] = citizens[j + 1];
            }
            --citizenCount;
            cout << "Горожанин удален!\n";
            return;
        }
    }
    cout << "Горожанин не найден!\n";
}

void searchByYear() {
    int year;
    cout << "Введите год рождения для поиска: ";
    cin >> year;
    cout << "Результаты поиска:\n";
    for (int i = 0; i < citizenCount; ++i) {
        if (citizens[i].birthDate.year == year) {
            const Citizen& citizen = citizens[i];
            cout << citizen.lastName << " " << citizen.firstName << " " << citizen.middleName << " "
                << setw(2) << setfill('0') << right << citizen.birthDate.day << "."
                << setw(2) << setfill('0') << right << citizen.birthDate.month << "."
                << setw(4) << setfill('0') << right << citizen.birthDate.year << "  "
                << citizen.address << " "
                << (citizen.gender == Male ? "Мужской" : "Женский") << endl;
        }
    }
}

void menu() {
    system("chcp 1251");
    system("pause");
    setlocale(LC_ALL, "RU");
    int choice;
    do {
        cout << "\nМеню:\n";
        cout << "1. Добавить горожанина\n";
        cout << "2. Показать всех горожан\n";
        cout << "3. Удалить горожанина\n";
        cout << "4. Поиск по году рождения\n";
        cout << "5. Выйти\n";
        cout << "Введите ваш выбор: ";
        cin >> choice;
        switch (choice) {
        case 1:
            addCitizen();
            break;
        case 2:
            displayCitizens();
            break;
        case 3:
            deleteCitizen();
            break;
        case 4:
            searchByYear();
            break;
        case 5:
            cout << "Выход...\n";
            break;
        default:
            cout << "Неверный выбор. Пожалуйста, попробуйте снова.\n";
        }
    } while (choice != 5);
}
