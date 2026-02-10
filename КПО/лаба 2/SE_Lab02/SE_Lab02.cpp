#include <iostream>

void printdata() {
    std::cout << "Дата";
}

int main() {
    bool bool1 = false;
    bool bool2 = true;

    char sym1 = 'o'; // Второй символ фамилии на английском
    char sym2 = 'о'; // Второй символ фамилии на русском

    wchar_t sym3 = L'V'; // Первый символ фамилии на английском
    wchar_t sym4 = L'В'; // Первый символ фамилии на русском

    short short1 = 11; // hex = B
    short short2 = -11; // hex = -B

    short short3 = 0x7FFF; // 32767
    short short4 = -0x8000; // -32768

    unsigned short short5 = 0xFFFF; // 65535
    unsigned short short6 = 0x0; // 0

    int int1 = 12; // hex = C
    int int2 = -12; // hex = -C

    int int3 = 0x7FFFFFFF; // 2147483647
    int int4 = -0x7FFFFFFF; // 2147483648

    unsigned int int5 = 0xFFFFFFFF; // 4294967295
    unsigned int int6 = 0x0; // 0

    long long1 = 13; // hex = D
    long long2 = -13; // hex = -D

    long long3 = 0x7FFFFFFFL; // 2147483647
    long long4 = -0x7FFFFFFFL; // 2147483648

    unsigned long long5 = 0xFFFFFFFF; // 4294967295
    unsigned long long6 = 0x0; // 0

    float float1 = 3.0f; // hex = 3
    float float2 = -3.0f; // hex = -3

    double d1 = 1;
    double d2 = 0;
    double double1 = -d1 / 0; // -INF
    double double2 = d1 / 0;  // INF
    double double3 = d2 / 0;  // NaN

    char* charptr = &sym1;
    wchar_t* wcharptr = &sym3;
    short* shortptr = &short1;
    int* intptr = &int1;
    float* floatptr = &float1;
    double* doubleptr = &double1;

    void (*funcptr)() = printdata;

    int& ref = int1;

    std::cout << sizeof(long);
    std::cout << "Конец"; 
}
