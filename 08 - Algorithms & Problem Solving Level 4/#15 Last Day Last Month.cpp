#include <iostream>
using namespace std;

struct stDate
{
	short Day;
	short Month;
	short Year;
};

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

bool isLastDayInMonth(const stDate& Date)
{
	return (Date.Day == NumberOfDaysInMonth(Date.Year, Date.Month));
}

bool isLastMonthInYear(short Month)
{
	return (Month == 12);
}

void PrintComparisonResults(bool LastDayInMonth, bool LastMonthInYear)
{
	if (LastDayInMonth)
	{
		printf("\nYes, Day is Last Day in Month\n");
	}
	else
	{
		
		printf("\nNo, Day is NOT Last Day in Month\n");
	}

	if (LastMonthInYear)
	{
		printf("\nYes, Month is Last Month in Year\n");
	}
	else
	{
		printf("\nNo, Month is NOT Last Month in Year\n");
	}
}

int main()
{
	stDate Date;

	Date.Day = ReadNumber("Enter a Day : ");
	Date.Month = ReadNumber("Enter a Month : ");
	Date.Year = ReadNumber("Enter a Year : ");

	cout << endl;

	PrintComparisonResults(isLastDayInMonth(Date), isLastMonthInYear(Date.Month));

	return 0;
}