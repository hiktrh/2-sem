#include"stdafx.h"


int daysBeforeHB(int day, int month, int year, int dayBirthday, int monthBirthday, int yearBirthday)
{
	int currentDayOfYear = dayOfYear(day, month, year);
	int currentYearDays = checkLeapYear(year) ? 366 : 365;

	int nextBirthdayYear;
	if (yearBirthday > year)
	{
		nextBirthdayYear = yearBirthday;
	}
	else
	{
		if (monthBirthday < month || (monthBirthday == month && dayBirthday <= day))
			nextBirthdayYear = year + 1;
		else
			nextBirthdayYear = year;
	}

	if (monthBirthday == 2 && dayBirthday == 29)
	{
		while (!checkLeapYear(nextBirthdayYear))
		{
			nextBirthdayYear++;
		}
	}

	int birthdayDayOfYear = dayOfYear(dayBirthday, monthBirthday, nextBirthdayYear);

	if (nextBirthdayYear == year)
	{
		return birthdayDayOfYear - currentDayOfYear;
	}
	else
	{
		int days = currentYearDays - currentDayOfYear;
		for (int y = year + 1; y < nextBirthdayYear; y++)
		{
			days += checkLeapYear(y) ? 366 : 365;
		}
		days += birthdayDayOfYear;
		return days;
	}
}
