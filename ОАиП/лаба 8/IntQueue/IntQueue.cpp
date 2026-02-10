#include <iostream>
#include <queue>
using namespace std;
void enqueue(queue<int>& q, int maxSize) {
    if (q.size() >= static_cast<size_t>(maxSize)) {
        cout << "Очередь заполнена!" << endl;
        return;
    }
    int value;
    cout << "Введите элемент для добавления: ";
    cin >> value;
    q.push(value);
    cout << "Элемент " << value << " добавлен в очередь." << endl;
}

void dequeue(queue<int>& q) {
    if (q.empty()) {
        cout << "Очередь пуста! Невозможно удалить элемент." << endl;
        return;
    }
    cout << "Элемент " << q.front() << " удалён из очереди." << endl;
    q.pop();
}

void printQueue(queue<int> q) {
    if (q.empty()) {
        cout << "Очередь пуста!" << endl;
        return;
    }
    cout << "Элементы очереди: ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;
}

void findElementsBetweenExtremes(queue<int> q) {
    if (q.size() < 2) {
        cout << "Недостаточно элементов для выполнения операции." << endl;
        return;
    }

    int minElement = INT_MAX, maxElement = INT_MIN;
    int minIndex = -1, maxIndex = -1, index = 0;

    queue<int> tempQueue = q; 
    while (!tempQueue.empty()) {
        int current = tempQueue.front();
        tempQueue.pop();

        if (current < minElement) {
            minElement = current;
            minIndex = index;
        }
        if (current > maxElement) {
            maxElement = current;
            maxIndex = index;
        }
        index++;
    }

    int count = abs(maxIndex - minIndex) - 1;

    cout << "Количество элементов между минимальным (" << minElement
        << ") и максимальным (" << maxElement << ") элементами: " << count << endl;
}


void menu() {
    queue<int> q;
    int maxSize;
    cout << "Введите максимальный размер очереди: ";
    cin >> maxSize;

    int choice;
    do {
        cout << "\n--- Меню ---" << endl;
        cout << "1. Добавить элемент в очередь" << endl;
        cout << "2. Удалить элемент из очереди" << endl;
        cout << "3. Вывести элементы очереди" << endl;
        cout << "4. Найти количество элементов между максимальным и минимальным" << endl;
        cout << "0. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            enqueue(q, maxSize);
            break;
        case 2:
            dequeue(q);
            break;
        case 3:
            printQueue(q);
            break;
        case 4:
            findElementsBetweenExtremes(q);
            break;
        case 0:
            cout << "Выход из программы." << endl;
            break;
        default:
            cout << "Неверный выбор. Попробуйте снова." << endl;
        }
    } while (choice != 0);
}

int main() {
    setlocale(LC_ALL, "RU");
    menu();
    return 0;
}