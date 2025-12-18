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

stDate IncreaseDateByOne(stDate CurrentDate)
{

	if (!isLastDayInMonth(CurrentDate))
	{
		CurrentDate.Day += 1;
	}

	else
	{
		if (!isLastMonthInYear(CurrentDate.Month))
		{
			CurrentDate.Day = 1;
			CurrentDate.Month += 1;
		}
		else
		{
			CurrentDate.Day = 1;
			CurrentDate.Month = 1;
			CurrentDate.Year += 1;
		}
	}
	return CurrentDate;
}

void PrintDate(stDate Date)
{
	printf("%d/%d/%d", Date.Day, Date.Month, Date.Year);
}

int main()
{
	stDate Date;

	Date.Day = ReadNumber("Enter a Day : ");
	Date.Month = ReadNumber("Enter a Month : ");
	Date.Year = ReadNumber("Enter a Year : ");

	cout << endl;

	printf("Date after adding one day is : ");
	PrintDate(IncreaseDateByOne(Date));

	return 0;
}