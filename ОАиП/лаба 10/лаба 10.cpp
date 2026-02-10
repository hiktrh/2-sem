#include <iostream>
#include <algorithm> 
using namespace std;

int F(int m, int n) {
    if (m == 0 || n == 0) {
        return max(m, n);
    }
    if ((m + n) % 2 == 0) {
        return max(m, n); 
    }

    return F((m + n + 1) / 2, n + 1) + F(m, (m + n + 1) / 2);
}

int main() {
    setlocale(LC_ALL, "RU");
    int m, n;
    cout << "Введите значения m и n: ";
    cin >> m >> n;
    cout << "Результат: " << F(m, n) << endl;
    return 0;
}
