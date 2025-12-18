#pragma warning(disable : 4996)
#include <iostream>
#include <limits>
#include <ctime>
using namespace std;

enum enWeekDays { Sun, Mon, Tue, Wed, Thr, Fri, Sat };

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

short NumberOfDaysTillSpecificDay(short CurrentDay, short CurrentMonth, short CurrentYear)
{
	short NumberOfDays = CurrentDay;

	for (int Month = 1; Month < CurrentMonth; Month++)
	{
		NumberOfDays += NumberOfDaysInMonth(CurrentYear, Month);
	}

	return NumberOfDays;
}

short getDayIndex(short Year, short Month, short Day)
{
	short A = (14 - Month) / 12;
	short Y = Year - A;
	short M = Month + 12 * A - 2;

	short _indexOfDay = (Day + Y + (Y / 4) - (Y / 100) + (Y / 400) + ((31 * M) / 12)) % 7;
	return _indexOfDay;
}

string DayName(short Year, short Month, short Day)
{
	switch (getDayIndex(Year, Month, Day))
	{
	case enWeekDays::Sun:
		return "Sun";
	case enWeekDays::Mon:
		return "Mon";
	case enWeekDays::Tue:
		return "Tue";
	case enWeekDays::Wed:
		return "Wed";
	case enWeekDays::Thr:
		return "Thr";
	case enWeekDays::Fri:
		return "Fri";
	case enWeekDays::Sat:
		return "Sat";
	}
	return "Invalid Day!";
}

short getDayIndex(const stDate& Date)
{
	return getDayIndex(Date.Year, Date.Month, Date.Day);
}

string DayName(const stDate& Date)
{
	return DayName(Date.Year, Date.Month, Date.Day);
}

bool isEndOfWeek(const stDate& CurrentDate)
{
	return (getDayIndex(CurrentDate) == 6);
}

bool isWeekend(const stDate& CurrentDate)
{
	short DayIndex = getDayIndex(CurrentDate);
	return (DayIndex == 5 || DayIndex == 6);
}

bool isWorkingDay(const stDate& CurrentDate)
{
	return (!isWeekend(CurrentDate));
}

short DaysUntilEndOfWeek(const stDate& CurrentDate)
{
	return (6 - getDayIndex(CurrentDate));
}

short DaysUntilEndOfMonth(const stDate& CurrentDate)
{
	return NumberOfDaysInMonth(CurrentDate.Year, CurrentDate.Month) - CurrentDate.Day;
}

short DaysUntilEndOfYear(const stDate& CurrentDate)
{
	short NumberOfDaysFromStartOfTheYear = NumberOfDaysTillSpecificDay(CurrentDate.Day, CurrentDate.Month, CurrentDate.Year);
	return (isLeapYear(CurrentDate.Year)) ? (366 - NumberOfDaysFromStartOfTheYear) : (365 - NumberOfDaysFromStartOfTheYear);
}

stDate GetSystemDate()
{
	stDate CurrentDate;

	time_t now = time(0); //Get the current time
	tm* ltm = localtime(&now);

	CurrentDate.Day = ltm->tm_mday;
	CurrentDate.Month = ltm->tm_mon + 1;
	CurrentDate.Year = ltm->tm_year + 1900;

	return CurrentDate;

}

void PrintSystemDate(stDate CurrentDate)
{
	printf("Today is %s ", DayName(CurrentDate).c_str());
	printf(", %d/%d/%d \n", CurrentDate.Day, CurrentDate.Month, CurrentDate.Year);
}

int main()
{
	stDate CurrentDate = GetSystemDate();
	PrintSystemDate(CurrentDate);
	(isEndOfWeek(CurrentDate)) ? printf("\nYes, Today is End of the Week\n") : printf("\nNo, Today is NOT End of the Week\n");
	(isWeekend(CurrentDate)) ? printf("\nYes, Today is a Weekend\n") : printf("\nNo, Today is NOT a Weekend\n");
	(isWorkingDay(CurrentDate)) ? printf("\nYes, Today is a Working Day\n") : printf("\nNo, Today is NOT a Working Day\n");
	printf("\nDays until end of week : %d Day(s)\n", DaysUntilEndOfWeek(CurrentDate));
	printf("\nDays until end of month : %d Day(s)\n", DaysUntilEndOfMonth(CurrentDate));
	printf("\nDays until end of year : %d Day(s)\n", DaysUntilEndOfYear(CurrentDate));

}