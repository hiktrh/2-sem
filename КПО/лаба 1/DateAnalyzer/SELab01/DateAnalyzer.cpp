#include"stdafx.h"



int main()
{
	setlocale(LC_CTYPE, "ru");
	string date;
	do
	{
		cout << "введите дату в формате ДДММГГГГ " << endl;
		getline(cin, date);

	} while (checkDate(date));

	string birthday;
	do
	{
		cout << "введите дату дня рождения в формате ДДММГГГГ " << endl;
		getline(cin, birthday);

	} while (checkDate(birthday));

	int yearBirthday = stoi(birthday.substr(4, 4));
	int monthBirthday = stoi(birthday.substr(2, 2));
	int dayBirthday = stoi(birthday.substr(0, 2));
	int year = stoi(date.substr(4, 4));
	int month = stoi(date.substr(2, 2));
	int day = stoi(date.substr(0, 2));
	if (checkLeapYear(year))
	{
		cout << "год високосный" << endl;
	}
	else
	{
		cout << "год не високосный" << endl;
	}
	cout << "порядковый номер дня: " << dayOfYear(day, month, year) << endl;
	cout << "Дней до ближайшего дня рождения: " << daysBeforeHB(day, month, year, dayBirthday, monthBirthday, yearBirthday) << endl;
}