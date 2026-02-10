#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
struct Guest
{
	string surname;
	string passport;
	string arrivalDate;
	string departureDate;
	string roomNumber;
	string roomType;
};
void addGuest(vector<Guest>& guests)
{
	Guest guest;
	cout << "Введите фамилию: ";
	cin >> guest.surname;
	cout << "Введите паспортные данные: ";
	cin >> guest.passport;
	cout << "Введите дату приезда (дд.мм.гггг): ";
	cin >> guest.arrivalDate;
	cout << "Введите дату отъезда (дд.мм.гггг): ";
	cin >> guest.departureDate;
	cout << "Введите номер комнаты: ";
	cin >> guest.roomNumber;
	cout << "Введите тип размещения (люкс, одноместный, двухместный, трёхместный): ";
	cin >> guest.roomType;
	guests.push_back(guest);
	cout << "Гость успешно добавлен!\n";
}
void displayGuests(const vector<Guest>& guests)
{
	if (guests.empty())
	{
		cout << "Список гостей пуст.\n";
		return;
	}
	cout << "\nСписок гостей:\n";
	for (const auto& guest : guests)
	{
		cout << "Фамилия: " << guest.surname << "\n"
			<< "Пасторт: " << guest.passport << "\n"
			<< "Дата приезда: " << guest.arrivalDate << "\n"
			<< "Дата отъезда: " << guest.departureDate << "\n"
			<< "Номер комнаты: " << guest.roomNumber << "\n"
			<< "Тип размещения: " << guest.roomType << "\n"
			<< "---------------------\n";
	}
}
void removeGuest(vector<Guest>& guests)
{
	if (guests.empty())
	{
		cout << "Список гостей пуст.\n";
		return;
	}
	string surname;
	cout << "Введите фамилию гостя для удаления: ";
	cin >> surname;
	for (auto it = guests.begin(); it != guests.end();++it)
	{
		if (it->surname == surname)
		{
			guests.erase(it);
			cout << "Гость " << surname << " удалён.\n";
			return;
		}
	}
	cout << "Гость с такой фамилией не найден.\n";
}
void searchGuest(const vector<Guest>& guests)
{
	if (guests.empty())
	{
		cout << "Список гостей пуст.\n";
		return;
	}
	string surname;
	cout << "Введите фамилию гостя для поиска: ";
	cin >> surname;
	for (const auto& guest : guests)
	{
		if (guest.surname == surname)
		{
			cout << "\nИнформация о госте:\n"
				<< "Фамилия:" << guest.surname << "\n"
				<< "Паспорт:" << guest.passport << "\n"
				<< "Дата приезда:" << guest.arrivalDate << "\n"
				<< "Дата отъезда:" << guest.departureDate << "\n"
				<< "Номер комнаты:" << guest.roomNumber << "\n"
				<< "Тип размещения:" << guest.roomType << "\n";
			return;
		}
	}
	cout << "Гость с такой фамилией не найден.\n";
}
void saveToFile(const vector<Guest>& guests)
{
	ofstream file("guests.txt");
	if (!file)
	{
		cout << "Ошибка при открыти файла!\n";
		return;
	}
	for (const auto& guest : guests)
	{
		file << guest.surname << " "
			<< guest.passport << " "
			<< guest.arrivalDate << " "
			<< guest.departureDate << " "
			<< guest.roomNumber << " "
			<< guest.roomType << "\n";
	}
	file.close();
	cout << "Данные сохранены в файл.\n";
}
void loadFromFile(vector<Guest>& guests)
{
	ifstream file("guests.txt");
	if (!file)
	{
		cout << "Файл не найден!\n";
		return;
	}
	Guest guest;
	guests.clear();
	while (file >> guest.surname >> guest.passport >> guest.arrivalDate >> guest.departureDate >> guest.roomNumber >> guest.roomType)
	{
		guests.push_back(guest);
	}
	file.close();
	cout << "Данные загружены.\n";
}
int main()
{
	system("chcp 1251");
	setlocale(LC_CTYPE, "Russian");
	vector<Guest> guests;
	int choice;
	do
	{
		cout << "\n1. Добавить гостя\n2. Показать гостей\n3. Найти гостя\n4. Сохранить в файл\n5. Загрузить из файла\n6. Выход\nВыберите: ";
		cin >> choice;
		switch (choice)
		{
		case 1:addGuest(guests);
			break;
		case 2:displayGuests(guests);
			break;
		case 3:searchGuest(guests);
			break;
		case 4:saveToFile(guests);
			break;
		case 5:loadFromFile(guests);
			break;
		default:cout << "Неверный ввод!\n";
		}
	} while (choice != 6);
	return 0;
}