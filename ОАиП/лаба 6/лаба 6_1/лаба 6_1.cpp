#include <iostream>
#include <fstream>
using namespace std;
struct Node
{
	double data;
	Node* next;
};
class LinkedList
{
private:
	Node* head;
public:
	LinkedList() :head(nullptr)
	{}
	void add(double value)
	{
		Node* newNode = new Node{ value,nullptr };
		if (!head)
		{
			head = newNode;
		}
		else
		{
			Node* temp = head;
			while (temp->next)
			{
				temp = temp->next;
			}
			temp->next = newNode;
		}
	}
	void remove(double value)
	{
		if (!head)
			return;
		if (head->data == value)
		{
			Node* temp = head;	
			head = head->next;
			delete temp;
			return;
		}
		Node* temp = head;
		while (temp->next && temp->next->data != value)
		{
			temp = temp->next;
		}
		if (temp->next)
		{
			Node* toDelete = temp->next;
			temp->next = temp->next->next;
			delete toDelete;
		}
	}
	bool search(double value)
	{
		Node* temp = head;
		while (temp)
		{
			if (temp->data == value)
				return true;
			temp = temp->next;
		}
		return false;
	}
	void print()
	{
		Node* temp = head;
		while (temp)
		{
			cout << temp->data << " -> ";
			temp = temp->next;
		}
		cout << "NULL\n";
	}
	void writeToFile(const string& filename)
	{
		ofstream file(filename);
		if (!file)
		{
			cerr << "Ошибка открытия файла!\n";	
			return;
			}
		Node* temp = head;
		while (temp)
		{
			file << temp->data << " ";
			temp = temp->next;
		}
		file.close();
	}
	void readFromFile(const string& filename)
	{
		ifstream file(filename);
		if (!file)
		{
			cerr << "Ошибка открытия файла!\n";
			return;
		}
		double value;
		while (file >> value)
		{
			add(value);
		}
		file.close();
	}
	double averagePositive()
	{
		double sum = 0;
		int count = 0;
		Node* temp = head;
		while (temp)
		{
			if (temp->data > 0)
			{
				sum += temp->data;
				count++;
			}
			temp = temp->next;
		}
		return(count == 0) ? 0 : sum / count;
	}
	~LinkedList()
	{
		while (head)
		{
			Node* temp = head;
			head = head->next;
			delete temp;
		}
	}
};
int main()
{
	setlocale(LC_CTYPE, "Russian");
	LinkedList list;
	int choice;
	double value;
	string filename;
	do
	{
		cout << "\nМеню:\n";
		cout << "1. Добавить элемент\n";
		cout << "2. Удалить элемент\n";
		cout << "3. Найти элемент\n";
		cout << "4. Вывести список\n";
		cout << "5. Записать в файл\n";
		cout << "6. Прочитать из файла\n";
		cout << "7. Найти среднее положительных\n";
		cout << "0. Выйти\n";
		cout << "Ваш выбор: ";
		cin >> choice;
		switch (choice)
		{
		case 1:
			cout << "Введите число: ";
			cin >> value;
			list.add(value);
			break;
		case 2:
			cout << "Введите число для удаления: ";
			cin >> value;
			list.remove(value);
			break;
		case 3:
			cout << "Введите число для поиска: ";
			cin >> value;
			cout << (list.search(value) ? "Найдено" : "Не найдено") << endl;
			break;
		case 4:
			list.print();
			break;
		case 5:
			cout << "Введите имя файла: ";
			cin >> filename;
			list.writeToFile(filename);
			break;
		case 6:
			cout << "Введите имя файла: ";
			cin >> filename;
			list.readFromFile(filename);
			break;
		case 7:
			cout << "Среднее положительных: " << list.averagePositive() << endl;
			break;
		case 0:
			cout << "Выход...\n";
			break;
		default:
			cout << "Некорректный ввод!\n";
		}
	} while (choice != 0);
	return 0;
}