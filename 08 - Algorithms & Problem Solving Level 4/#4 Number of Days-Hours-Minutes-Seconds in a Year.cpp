#include <iostream>
#include <limits>
using namespace std;

int ReadNumber(string Message)
{
	int Num;

	cout << Message;
	cin >> Num;

	while (cin.fail())
	{
		cout << "Invalid Input, Please Enter a Numeric Value! : ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cin >> Num;
	}

	return Num;
}

bool isLeapYear(int Year)
{
	return ((Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0));
}

short NumberOfDaysInYear(int Year)
{
	return (isLeapYear(Year)) ?  366 :  365;
}

int NumberOfHoursInYear(int Year)
{
	return NumberOfDaysInYear(Year) * 24;
}

int NumberOfMinutesInYear(int Year)
{
	return NumberOfHoursInYear(Year) * 60;
}

int NumberOfSecondsInYear(int Year)
{
	return NumberOfMinutesInYear(Year) * 60;
}

void PrintNumberOf_Days_Hours_Minutes_Seconds_InYear(int Year)
{
	cout << "Number Of Days in Year    : " << NumberOfDaysInYear(Year) << endl;
	cout << "Number Of Hours in Year   : " << NumberOfHoursInYear(Year) << endl;
	cout << "Number Of Minutes in Year : " << NumberOfMinutesInYear(Year) << endl;
	cout << "Number Of Seconds in Year : " << NumberOfSecondsInYear(Year) << endl;
}

int main()
{

	PrintNumberOf_Days_Hours_Minutes_Seconds_InYear(ReadNumber("Enter a Year : "));

	return 0;
}