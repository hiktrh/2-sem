#include "stack.h"

void menu() {
    Stack stack;
    int choice, value;
    std::string filename = "stack_data.txt";

    do {
        std::cout << "1. Добавить элемент\n2. Удалить первый отрицательный\n3. Очистить стек\n4. Сохранить в файл\n5. Загрузить из файла\n6. Вывести стек\n0. Выход\nВаш выбор: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка ввода! Попробуйте снова.\n";
            continue;
        }

        switch (choice) {
        case 1:
            std::cout << "Введите число: ";
            std::cin >> value;
            stack.push(value);
            break;
        case 2:
            stack.removeFirstNegative();
            break;
        case 3:
            stack.clear();
            break;
        case 4:
            stack.saveToFile(filename);
            break;
        case 5:
            stack.loadFromFile(filename);
            break;
        case 6:
            stack.display();
            break;
        }
    } while (choice != 0);
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    menu();
    return 0;
}
