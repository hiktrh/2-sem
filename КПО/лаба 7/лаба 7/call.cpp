#include "call.h"
#include <iostream>

namespace Call {
    int _cdecl cdec(int a, int b, int c) {
        return a + b + c;
    }

    int _stdcall cstd(int& a, int b, int c) {
        return a * b * c;
    }

    int _fastcall cfst(int a, int b, int c, int d) {
        return a + b + c + d;
    }
}

int main() {
    setlocale(LC_CTYPE, "rus");
    int sum_cdecl = Call::cdec(1, 2, 3);
    std::cout << "Результат cdecl: " << sum_cdecl << std::endl << std::endl;

    int x = 2;
    int product_std = Call::cstd(x, 3, 4);
    std::cout << "Результат stdcall: " << product_std << std::endl;
    std::cout << "x после cstd: " << x << std::endl << std::endl;

    int sum_fastcall = Call::cfst(1, 2, 3, 4);
    std::cout << "Результат fastcall: " << sum_fastcall << std::endl;
}