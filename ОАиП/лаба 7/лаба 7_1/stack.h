#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <fstream>

struct Node {
    int data;
    Node* next;
};

class Stack {
private:
    Node* top;
public:
    Stack();
    ~Stack();

    void push(int value);
    bool pop(int& value);
    bool isEmpty();
    void display();
    void removeFirstNegative();
    void clear();
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
};

#endif
