#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    setlocale(LC_CTYPE, "ru");

    
    ifstream fin("FILE1.txt");
    if (!fin.is_open()) {
        cout << "Ошибка открытия FILE1.txt" << endl;
        return 1;
    }
    else {
        cout << "Файл FILE1.txt успешно открыт" << endl;
    }

  
    ofstream fout("FILE2.txt");
    if (!fout.is_open()) {
        cout << "Ошибка открытия FILE2.txt" << endl;
        return 1;
    }
    else {
        cout << "Файл FILE2.txt успешно создан и открыт" << endl;
    }

    string str;
    int wordCount = 0;

    while (getline(fin, str)) {
        if (!str.empty() && str[0] == 'А') {  
            fout << str << endl;
            cout << "\033[31m" << str << "\033[0m" << endl;  

          
            int wordsInLine = 0;
            bool inWord = false;

            for (char ch : str) {
                if (ch == ' ') {
                    inWord = false;
                }
                else if (!inWord) {
                    inWord = true;
                    wordsInLine++;
                }
            }
            wordCount += wordsInLine;
        }
        else {

            cout << str << endl;
        }
    }

    fin.close();
    fout.close();

    cout << "Запись в FILE2.txt успешно завершена" << endl;
    cout << "Количество слов в FILE2: " << wordCount << endl;

    return 0;
}
