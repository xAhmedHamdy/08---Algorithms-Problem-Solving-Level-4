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

short NumberOfDaysInMonth(short Year, short Month)
{
	if (Month == 2)
	{
		return (isLeapYear(Year)) ? 29 : 28;
	}

	else if (Month == 4 || Month == 6 || Month == 9 || Month == 11)
	{
		return 30;
	}

	else
	{
		return 31;
	}
}

int NumberOfHoursInMonth(short Year, short Month)
{
	return NumberOfDaysInMonth(Year, Month) * 24;
}

int NumberOfMinutesInMonth(short Year, short Month)
{
	return NumberOfHoursInMonth(Year, Month) * 60;
}

int NumberOfSecondsInMonth(short Year, short Month)
{
	return NumberOfMinutesInMonth(Year, Month) * 60;
}

void PrintNumberOf_Days_Hours_Minutes_Seconds_InYear(short Year, short Month)
{
	cout << endl;
	cout << "Number Of Days in Month [" << Month << "] : " << NumberOfDaysInMonth(Year, Month) << endl;
	cout << "Number Of Hours in Month [" << Month << "] : " << NumberOfHoursInMonth(Year, Month) << endl;
	cout << "Number Of Minutes in Month [" << Month << "] : " << NumberOfMinutesInMonth(Year, Month) << endl;
	cout << "Number Of Seconds in Month [" << Month << "] : " << NumberOfSecondsInMonth(Year, Month) << endl;
}

int main()
{
	short Year = ReadNumber("Enter a Year : ");
	short Month = ReadNumber("Enter a Month : ");
	PrintNumberOf_Days_Hours_Minutes_Seconds_InYear(Year, Month);
	system("pause");
	return 0;
}