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

short NumberOfDaysInYear(int Year)
{
	return (isLeapYear(Year)) ? 366 : 365;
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

stDate DateFromDayOrderInYear(short DayOrder, short Year)
{
	stDate Date;
	short RemainingDays = DayOrder;
	short Month = 1;

	while (RemainingDays > NumberOfDaysInMonth(Year, Month))
	{
		RemainingDays -= NumberOfDaysInMonth(Year, Month);
		Month++;
	}

	Date.Day = RemainingDays;
	Date.Month = Month;
	Date.Year = Year;

	return Date;

}

stDate AddDaysToDate(stDate CurrentDate, short AddedDays)
{
	short DayOrder = NumberOfDaysTillSpecificDay(CurrentDate.Day, CurrentDate.Month, CurrentDate.Year);
	short RemainingDays = DayOrder + AddedDays;
	short Year = CurrentDate.Year;
	while ((RemainingDays) > NumberOfDaysInYear(Year))
	{
		RemainingDays -= NumberOfDaysInYear(Year);
		Year++;
	} 

	return DateFromDayOrderInYear(RemainingDays, Year);
}

void PrintDate(stDate Date)
{
	printf("%d/%d/%d", Date.Day, Date.Month, Date.Year);
}

int main()
{
	stDate CurrentDate;

	CurrentDate.Day = ReadNumber("Enter a Day : ");
	CurrentDate.Month = ReadNumber("Enter a Month : ");
	CurrentDate.Year = ReadNumber("Enter a Year : ");
	short DaysToAdd = ReadNumber("How Many Days to Add : ");

	printf("\n\nDate after adding %d days is : ", DaysToAdd);
	PrintDate(AddDaysToDate(CurrentDate, DaysToAdd));

	return 0;
}