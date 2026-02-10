#pragma once
#include <iostream>
#include <string>
#include <random>
#include <chrono>

#define HASHDEL (void*)-1

struct AAA {
    int key;
    std::string mas;
    AAA(int k, const std::string& z) : key(k), mas(z) {}
};

struct Object {
    void** data;
    Object(int size, int(*getkey)(void*));
    ~Object();
    int size, N;
    int(*getKey)(void*);
    bool insert(void* d);
    int searchInd(int key);
    void* search(int key);
    void* deleteByKey(int key);
    bool deleteByValue(void* d);
    void scan(void(*f)(void*));
    void measureAndExport(const std::string& filename);
};

static void* DEL = (void*)HASHDEL;

Object* create(int size, int(*getkey)(void*));
void destroy(Object* obj);

size_t UniversalHash(int key, size_t size);
int Next_hash(int hash, int size, int p);

int key(void* d);
void AAA_print(void* d);