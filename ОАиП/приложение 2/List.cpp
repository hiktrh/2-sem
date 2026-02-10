#include "List.h"
#include <iostream>

bool Object::Insert(void* data) {
    Head = new Element(nullptr, data, Head);
    if (Head->Next != nullptr)
        Head->Next->Prev = Head;
    return true;
}

Element* Object::Search(void* data, bool (*compare)(void*, void*)) {
    Element* current = Head;
    while (current != nullptr) {
        if (compare(current->Data, data)) {
            return current;
        }
        current = current->Next;
    }
    return nullptr;
}

bool Object::Delete(void* key, bool (*compare)(void*, void*)) {
    Element* toDelete = Search(key, compare);
    return Delete(toDelete);
}

void Object::PrintList(void(*f)(void*)) {
    Element* e = Head;
    while (e != nullptr) {
        f(e->Data);
        e = e->Next;
    }
}

bool Object::Delete(Element* e) {
    if (e == nullptr) return false;

    if (e->Next != nullptr)
        e->Next->Prev = e->Prev;
    if (e->Prev != nullptr)
        e->Prev->Next = e->Next;
    else
        Head = e->Next;

    delete e;
    return true;
}

bool Object::DeleteList() {
    while (Head != nullptr) {
        Element* temp = Head;
        Head = Head->Next;
        delete temp;
    }
    return true;
}

int Object::CountList() {
    int count = 0;
    Element* e = Head;
    while (e != nullptr) {
        count++;
        e = e->Next;
    }
    return count;
}

Element* Object::GetLast() {
    Element* e = Head;
    while (e != nullptr && e->Next != nullptr)
        e = e->Next;
    return e;
}

bool Object::InsertEnd(void* data) {
    Element* last = GetLast();
    if (last == nullptr) {
        return Insert(data);
    }
    else {
        last->Next = new Element(last, data, nullptr);
        return true;
    }
}

Object Create() {
    return Object();
}