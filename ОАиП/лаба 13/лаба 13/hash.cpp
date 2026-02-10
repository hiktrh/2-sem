#include "Hash.h"
#include <fstream>

using namespace std;
using namespace std::chrono;

size_t UniversalHash(int key, size_t size) {
    const size_t prime = 2654435761;
    return (key * prime) % size;
}

int Next_hash(int hash, int size, int p) {
    return (hash + p) % size;
}

Object* create(int size, int(*getkey)(void*)) {
    return new Object(size, getkey);
}

void destroy(Object* obj) {
    delete obj;
}

Object::Object(int size, int(*getkey)(void*)) : size(size), N(0), getKey(getkey) {
    data = new void* [size];
    for (int i = 0; i < size; ++i)
        data[i] = NULL;
}

Object::~Object() {
    for (int i = 0; i < size; ++i) {
        if (data[i] != NULL && data[i] != DEL) {
            delete (AAA*)data[i];
        }
    }
    delete[] data;
}

bool Object::insert(void* d) {
    if (N >= size) return false;

    int key = getKey(d);
    for (int i = 0, j = UniversalHash(key, size); i < size; j = Next_hash(j, size, ++i)) {
        if (data[j] == NULL || data[j] == DEL) {
            data[j] = d;
            N++;
            return true;
        }
    }
    return false;
}

int Object::searchInd(int key) {
    for (int i = 0, j = UniversalHash(key, size); i < size; j = Next_hash(j, size, ++i)) {
        if (data[j] == NULL)
            break;
        if (data[j] != DEL && getKey(data[j]) == key)
            return j;
    }
    return -1;
}

void* Object::search(int key) {
    int index = searchInd(key);
    return (index >= 0) ? data[index] : NULL;
}

void* Object::deleteByKey(int key) {
    int index = searchInd(key);
    if (index == -1) return NULL;

    void* temp = data[index];
    data[index] = DEL;
    N--;
    return temp;
}

bool Object::deleteByValue(void* d) {
    return deleteByKey(getKey(d)) != NULL;
}

void Object::scan(void(*f)(void*)) {
    cout << "\nХеш-таблица (размер: " << size << ", элементов: " << N << "):\n";
    for (int i = 0; i < size; i++) {
        cout << i << ": ";
        if (data[i] == NULL) cout << "[пусто]";
        else if (data[i] == DEL) cout << "[удалено]";
        else f(data[i]);
        cout << endl;
    }
}

void Object::measureAndExport(const std::string& filename) {
    ofstream fout(filename);
    fout << "Размер;Время поиска (мкс);Коллизии\n";

    for (int i = 0; i < size; ++i) {
        if (data[i] != NULL && data[i] != DEL) {
            int key = getKey(data[i]);

            auto start = high_resolution_clock::now();
            search(key);
            auto end = high_resolution_clock::now();
            auto duration = duration_cast<microseconds>(end - start);

            int collisions = 0;
            int hash = UniversalHash(key, size);
            while (data[hash] != data[i]) {
                hash = Next_hash(hash, size, ++collisions);
            }

            fout << size << ";" << duration.count() << ";" << collisions << "\n";
        }
    }

    fout.close();
    cout << "Данные сохранены в " << filename << endl;
}

int key(void* d) {
    return ((AAA*)d)->key;
}

void AAA_print(void* d) {
    cout << "Ключ " << ((AAA*)d)->key << " -> " << ((AAA*)d)->mas;
}