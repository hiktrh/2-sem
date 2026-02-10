#pragma once
#include <cstddef>
#include <cstring>

struct Element {
    Element* Prev;
    Element* Next;
    void* Data;

    Element(Element* prev, void* data, Element* next)
        : Prev(prev), Data(data), Next(next) {}

    Element* GetNext() { return Next; }
    Element* GetPrev() { return Prev; }
};

struct Object {
    Element* Head;

    Object() : Head(nullptr) {}
    ~Object() { DeleteList(); }

    // Основные методы
    bool Insert(void* data);
    bool InsertEnd(void* data);
    bool Delete(Element* e);
    bool Delete(void* data);
    bool DeleteList();
    void PrintList(void(*f)(void*));
    int CountList();
    Element* Search(void* data, bool (*compare)(void*, void*));
    bool Delete(void* key, bool (*compare)(void*, void*));

    // Вспомогательные методы
    Element* GetFirst() { return Head; }
    Element* GetLast();
};

Object Create();