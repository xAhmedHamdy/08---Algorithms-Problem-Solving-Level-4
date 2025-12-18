#include <iostream>
using namespace std;

//get all days in the previous months till current month
//get all days in this month till current day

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

bool isLeapYear(short Year)
{
	return ((Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0));
}

short NumberOfDaysInMonth(short Year, short Month)
{
	short Days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	return (Month == 2) ? (isLeapYear(Year) ? 29 : 28) : Days[Month - 1];
}

short NumberOfDaysTillSpecificDay(short CurrentDay, short CurrentMonth, short CurrentYear)
{
	short NumberOfDays = CurrentDay;

	for (int Month = 1; Month < CurrentMonth; Month++)
	{
		NumberOfDays += NumberOfDaysInMonth(CurrentYear, Month);
	}

	return NumberOfDays;
}

int main()
{
	short Day = ReadNumber("Enter a Day : ");
	short Month = ReadNumber("Enter a Month : ");
	short Year = ReadNumber("Enter a Year : ");
	printf("\nNumber of days from the beginning of year is %d", NumberOfDaysTillSpecificDay(Day, Month, Year));

	return 0;
}