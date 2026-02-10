#include"stdafx.h"


bool checkDate(string date)
{
	int year = stoi(date.substr(4, 4));
	int month = stoi(date.substr(2, 2));
	int day = stoi(date.substr(0, 2));
	if (year == 0)
	{
		cout << "error" << endl;
		return true;
	}
	if (date.length() != 8)
	{
		cout << "error" << endl;
		return true;
	}
	if (month > 12 || month < 1)
	{
		cout << "error" << endl;
		return true;
	}
	if (day > 31 || day < 1)
	{
		cout << "error" << endl;
		return true;
	}
	if (month == 4 || month == 6 || month == 9 || month == 11)
	{
		if (day > 30 || day < 1)
		{
			return true;
		}
	}
	if (month == 2)
	{
		if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		{
			if (day > 29 || day < 1)
			{
				cout << "error" << endl;
				return true;
			}
		}
		else
		{
			if (day > 28 || day < 1)
			{
				cout << "error" << endl;
				return true;
			}
		}
	}

	for (char ch : date)
	{
		if (ch >= '0' && ch <= '9')
		{
			continue;
		}
		else
		{
			cout << "error" << endl;
			return true;
		}
	}
	return false;
}