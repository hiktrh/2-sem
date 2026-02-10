#pragma once
#include<string>
#include<iostream>

using namespace std;


int daysBeforeHB(int day, int month, int year, int dayBirthday, int monthBirthday, int yearBirthday);
int dayOfYear(int day, int month, int year);
bool checkLeapYear(int year);
bool checkDate(string date);