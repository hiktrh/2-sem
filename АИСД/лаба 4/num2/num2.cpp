#include <iostream>
using namespace std;

void fillArray(int array[], int n) {
    for (int i = 0;i != n;++i) {
        array[i] = rand() % 50;
    }
}

void sorting(int array[], int n) {
    int temp = 0;
    for (int i = n - 1; i != -1;--i) {
        for (int j = n - 2;j != -1;--j) {
            if (array[j] < array[j + 1]) {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

bool isThere(int array[], int n, int num) {
    for (int i = 0;i != 3;++i) {
        if (array[i] == num) {
            return true;
        }
    }
    return false;
}

int main() {
    setlocale(LC_ALL, "RU");
    int n;
    cout << "Введите N:";
    cin >> n;

    int score[10000];
    fillArray(score, n);

    sorting(score, n);

    cout << "Результаты:" << endl;
    for (int i = 0;i != n;++i) {
        cout << score[i] << " ";
    }

    int prize[3];
    int currentPrizeIndex = 0;
    int counter = 0;
    for (int i = 0;i != n;++i) {
        if ((isThere(prize, n, score[i])) && currentPrizeIndex <= 3) {
            ++counter;
        }
        else {
            if (currentPrizeIndex == 3) {
                break;
            }
            prize[currentPrizeIndex] = score[i];
            ++currentPrizeIndex;
            ++counter;
        }
    }

    cout << endl << "Призеров: " << counter;
    cout << endl << endl << "Призовые баллы: ";
    for (int i = 0;i != 3;++i) {
        cout << prize[i] << " ";
    }
}
