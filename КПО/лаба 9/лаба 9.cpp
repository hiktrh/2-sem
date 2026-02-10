#include <iostream>
#include "Varparm.h"
using namespace Varparm;
using namespace std;

int main()
{
    setlocale(LC_ALL, "RU");

    int результат_один = ivarparm(1, 2);
    int результат_два = ivarparm(2, 7, 4);
    int результат_три = ivarparm(3, 4, 3, 5);
    int результат_четыре = ivarparm(7, 6, 3, 2, 1, 7, 5, 3);
    cout << "Произведение чисел, начиная со второго и заканчивая последним: " << endl;
    cout << результат_один << " " << результат_два << " " << результат_три << " " << результат_четыре << endl;

    int макс_один = svarparm(1, 4);
    int макс_два = svarparm(2, 8, 6);
    int макс_три = svarparm(3, 6, 8, 12);
    int макс_четыре = svarparm(7, 3, 2, 7, 8, 9, 2, 1);
    cout << "Максимальные значения, начиная со второго и заканчивая последним: " << endl;
    cout << макс_один << " " << макс_два << " " << макс_три << " " << макс_четыре << endl;

    double сумма_float_один = fvarparm(FLT_MAX);
    double сумма_float_два = fvarparm(2.5, FLT_MAX);
    double сумма_float_три = fvarparm(5.3, 3.2, FLT_MAX);
    double сумма_float_четыре = fvarparm(5.3, 3.2, 7.3, 8.6, 3.2, 6.4, FLT_MAX);
    cout << "Сумма чисел, начиная с первого и заканчивая предпоследним: " << endl;
    cout << сумма_float_один << " " << сумма_float_два << " " << сумма_float_три << " " << сумма_float_четыре << endl;

    double сумма_double_один = dvarparm(DBL_MAX);
    double сумма_double_два = dvarparm(6.3, DBL_MAX);
    double сумма_double_три = dvarparm(5.9, 6.3, DBL_MAX);
    double сумма_double_четыре = dvarparm(4.1, 3.3, 8.1, 2.5, 1.6, 9.3, DBL_MAX);
    cout << "Сумма чисел, начиная с первого и заканчивая предпоследним: " << endl;
    cout << сумма_double_один << " " << сумма_double_два << " " << сумма_double_три << " " << сумма_double_четыре << endl;

    return 0;
}
