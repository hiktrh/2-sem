#include "stack.h"

Stack::Stack() : top(nullptr) {}

Stack::~Stack() { clear(); }

void Stack::push(int value) {
    Node* newNode = new Node{ value, top };
    top = newNode;
}

bool Stack::pop(int& value) {
    if (isEmpty()) return false;
    Node* temp = top;
    value = top->data;
    top = top->next;
    delete temp;
    return true;
}

bool Stack::isEmpty() { return top == nullptr; }

void Stack::display() {
    Node* current = top;
    while (current) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

void Stack::removeFirstNegative() {
    if (isEmpty()) return;

    Node* current = top;
    Node* prev = nullptr;

    while (current) {
        if (current->data < 0) {
            if (prev) prev->next = current->next;
            else top = current->next;
            delete current;
            return;
        }
        prev = current;
        current = current->next;
    }
}

void Stack::clear() {
    int temp;
    while (pop(temp));
}

void Stack::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    Node* current = top;
    while (current) {
        file << current->data << " ";
        current = current->next;
    }
    file.close();
}

void Stack::loadFromFile(const std::string& filename) {
    clear();
    std::ifstream file(filename);
    int value;
    Stack tempStack;
    while (file >> value) tempStack.push(value);

    while (!tempStack.isEmpty()) {
        tempStack.pop(value);
        push(value);
    }
}
