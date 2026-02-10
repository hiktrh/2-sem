#include <iostream>
#include <vector>
#include <string>

typedef unsigned char day;
typedef unsigned char month;
typedef unsigned char year;
struct Date {
	day dd;
	month mm;
	year yyyy;
};
bool operator<(const Date& date1, const Date& date2)
{
	if (date1.yyyy != date2.yyyy) return date1.yyyy < date2.yyyy;
	if (date1.mm != date2.mm)return date1.mm < date2.mm;
	return date1.dd < date2.dd;
}
bool operator>(const Date& date1, const Date& date2)
{
	if (date1.yyyy != date2.yyyy)return date1.yyyy > date2.yyyy;
	if (date1.mm != date2.mm)return date1.mm > date2.mm;
	return date1.dd > date2.dd;
}
bool operator==(const Date& date1, const Date& date2)
{
	return date1.yyyy == date2.yyyy && date1.mm == date2.mm && date1.dd == date2.dd;
}
int main()
{
	setlocale(LC_CTYPE, "");
	Date date1 = { 7,1,1980 };
	Date date2 = { 7,2,1993 };
	Date date3 = { 7,1,1980 };
	
	if (date1 < date2)std::cout << "истина" << std::endl;
	else std::cout << "ложь" << std::endl;
	if (date1 > date2)std::cout << "истина" << std::endl;
	else std::cout << "ложь" << std::endl;
	if (date1 == date2)std::cout << "истина" << std::endl;
	else std::cout << "ложь" << std::endl;
	if (date1 == date3)std::cout << "истина" << std::endl;
	else std::cout << "ложь" << std::endl;
}