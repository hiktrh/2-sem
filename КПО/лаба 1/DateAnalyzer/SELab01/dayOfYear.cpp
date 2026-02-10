#include"stdafx.h"


int dayOfYear(int day, int month, int year)
{
	int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	if (checkLeapYear(year))
	{
		daysInMonth[1] = 29;
	}
	int dayNumber = day;
	for (int i = 0; i < month - 1; i++)
	{
		dayNumber += daysInMonth[i];
	}
	return dayNumber;
}