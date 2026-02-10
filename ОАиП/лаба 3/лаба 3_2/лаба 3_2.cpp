#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;


bool writeFile(const string& str) {
    ofstream fout("FILE.txt");
    if (!fout.is_open()) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return false;
    }
    fout << str; 
    fout.close();
    return true;
}


void readFile() {
    ifstream fin("FILE.txt");
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    string data, group, shortestGroup;
    fin >> data;
    fin.close();

    istringstream iss(data);
    while (getline(iss, group, '0')) { 
        if (!group.empty() && (shortestGroup.empty() || group.length() < shortestGroup.length())) {
            shortestGroup = group;
        }
    }

    if (!shortestGroup.empty()) {
        cout << "Самая короткая группа цифр: " << shortestGroup << endl;
    }
    else {
        cout << "Групп цифр не найдено!" << endl;
    }
}

int main() {
    setlocale(LC_CTYPE, "ru");

    string str;
    cout << "Введите строку символов, состоящую из групп цифр и нулей: ";
    getline(cin, str);

   
    for (char ch : str) {
        if  (ch < '0' || ch > '9') {
            cout << "Ошибка: вводите только цифры и нули!" << endl;
            return 1;
        }
    }

    if (writeFile(str)) { 
        readFile();
    }

    return 0;
}
