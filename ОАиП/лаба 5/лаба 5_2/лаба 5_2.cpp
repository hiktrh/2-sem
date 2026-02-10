#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;


union TrainSchedule {
    struct {
        int trainNumber;
        char destination[50];
        char daysOfOperation[30];
        char arrivalTime[10];
        char departureTime[10];
    };
    char buffer[sizeof(int) + 100];
};

TrainSchedule schedule[100];
int scheduleCount = 0;


void addSchedule();
void displaySchedule();
void saveToFile(const string& filename);
void loadFromFile(const string& filename);
void searchByDestination();

int main() {

    system("chcp 1251");
    int choice;
    string filename = "schedule.txt";

    do {
        cout << "\nМеню:\n";
        cout << "1. Добавить расписание\n";
        cout << "2. Показать расписание\n";
        cout << "3. Сохранить расписание в файл\n";
        cout << "4. Загрузить расписание из файла\n";
        cout << "5. Поиск по пункту назначения\n";
        cout << "6. Выйти\n";
        cout << "Введите ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addSchedule();
            break;
        case 2:
            displaySchedule();
            break;
        case 3:
            saveToFile(filename);
            break;
        case 4:
            loadFromFile(filename);
            break;
        case 5:
            searchByDestination();
            break;
        case 6:
            cout << "Выход...\n";
            break;
        default:
            cout << "Неверный выбор. Пожалуйста, попробуйте снова.\n";
        }
    } while (choice != 6);

    return 0;
}

void addSchedule() {
    if (scheduleCount >= 100) {
        cout << "Превышено максимальное количество записей!\n";
        return;
    }
    TrainSchedule ts;
    cout << "Введите номер поезда: ";
    cin >> ts.trainNumber;
    cout << "Введите пункт назначения: ";
    cin.ignore();
    cin.getline(ts.destination, 50);
    cout << "Введите дни следования: ";
    cin.getline(ts.daysOfOperation, 30);
    cout << "Введите время прибытия: ";
    cin.getline(ts.arrivalTime, 10);
    cout << "Введите время отправления: ";
    cin.getline(ts.departureTime, 10);

    schedule[scheduleCount++] = ts;
    cout << "Расписание добавлено!\n";
}


void displaySchedule() {
    cout << left << setw(15) << "Номер поезда"
        << setw(20) << "Пункт назначения"
        << setw(20) << "Дни следования"
        << setw(15) << "Время прибытия"
        << setw(15) << "Время отправления" << endl;

    for (int i = 0; i < scheduleCount; ++i) {
        const TrainSchedule& ts = schedule[i];
        cout << left << setw(15) << ts.trainNumber
            << setw(20) << ts.destination
            << setw(20) << ts.daysOfOperation
            << setw(15) << ts.arrivalTime
            << setw(15) << ts.departureTime << endl;
    }
}

void saveToFile(const string& filename) {
    ofstream outFile(filename, ios::binary);
    if (outFile.is_open()) {
        outFile.write(reinterpret_cast<char*>(&scheduleCount), sizeof(scheduleCount));
        for (int i = 0; i < scheduleCount; ++i) {
            outFile.write(schedule[i].buffer, sizeof(schedule[i].buffer));
        }
        outFile.close();
        cout << "Расписание сохранено в файл!\n";
    }
    else {
        cout << "Ошибка открытия файла для записи!\n";
    }
}

void loadFromFile(const string& filename) {
    ifstream inFile(filename, ios::binary);
    if (inFile.is_open()) {
        inFile.read(reinterpret_cast<char*>(&scheduleCount), sizeof(scheduleCount));
        for (int i = 0; i < scheduleCount; ++i) {
            inFile.read(schedule[i].buffer, sizeof(schedule[i].buffer));
        }
        inFile.close();
        cout << "Расписание загружено из файла!\n";
    }
    else {
        cout << "Ошибка открытия файла для чтения!\n";
    }
}


void searchByDestination() {
    char destination[50];
    cout << "Введите пункт назначения для поиска: ";
    cin.ignore();
    cin.getline(destination, 50);

    cout << "Результаты поиска:\n";
    cout << left << setw(15) << "Номер поезда"
        << setw(20) << "Пункт назначения"
        << setw(20) << "Дни следования"
        << setw(15) << "Время прибытия"
        << setw(15) << "Время отправления" << endl;

    for (int i = 0; i < scheduleCount; ++i) {
        const TrainSchedule& ts = schedule[i];
        if (strcmp(ts.destination, destination) == 0) {
            cout << left << setw(15) << ts.trainNumber
                << setw(20) << ts.destination
                << setw(20) << ts.daysOfOperation
                << setw(15) << ts.arrivalTime
                << setw(15) << ts.departureTime << endl;
        }
    }
}
