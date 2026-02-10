#pragma once

// Максимальный размер имени словаря
#define DICTNAMEMAXSIZE 20
// Максимальное количество записей в словаре
#define DICTMAXSIZE 100
// Максимальный размер имени записи
#define ENTRYNAMEMAXSIZE 30

// Сообщения об ошибках (возможно, кодировка была сломана при копировании)
#define THROW01 "Create: превышен размер имени словаря"
#define THROW02 "Create: превышен размер максимальной ёмкости словаря"
#define THROW03 "AddEntry: переполнение словаря"
#define THROW04 "AddEntry: дублирование идентификатора"
#define THROW05 "GetEntry: элемент не найден"
#define THROW06 "DelEntry: элемент не найден"
#define THROW07 "UpdEntry: элемент не найден"
#define THROW08 "UpdEntry: дублирование элемента"

namespace Dictionary
{
    // Структура одной записи (элемента) словаря
    struct Entry
    {
        int id;                               // Идентификатор записи
        char name[ENTRYNAMEMAXSIZE];          // Имя записи
    };

    // Структура экземпляра словаря
    struct Instance
    {
        char name[DICTNAMEMAXSIZE];           // Имя словаря
        int maxsize;                          // Максимальное количество записей
        int size;                             // Текущее количество записей
        Entry* dictionary;                    // Указатель на массив записей
    };

    // Создание словаря
    Instance Create(const char* name, int size);

    // Добавление записи в словарь
    void AddEntry(Instance& inst, Entry ed);

    // Удаление записи по идентификатору
    void DelEntry(Instance& inst, int id);

    // Обновление записи по идентификатору
    void UpdEntry(Instance& inst, int id, Entry new_ed);

    // Получение записи по идентификатору
    Entry GetEntry(Instance& inst, int id);

    // Печать всех записей словаря
    void Print(Instance& d);

    // Удаление словаря (освобождение памяти)
    void Delete(Instance& d);
};
