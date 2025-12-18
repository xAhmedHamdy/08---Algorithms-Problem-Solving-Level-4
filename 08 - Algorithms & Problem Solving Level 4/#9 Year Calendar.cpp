#include <iostream>
#include <limits>
#include <iomanip>
using namespace std;

enum enWeekDays { Sun, Mon, Tue, Wed, Thr, Fri, Sat };
enum enMonths { Jan = 1, Feb, Mar, Apr, May, Jun, Jul, Aug, Sep, Oct, Nov, Dec };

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

short getDayIndex(short Year, short Month, short Day)
{
	short A = (14 - Month) / 12;
	short Y = Year - A;
	short M = Month + 12 * A - 2;

	short _indexOfDay = (Day + Y + (Y / 4) - (Y / 100) + (Y / 400) + ((31 * M) / 12)) % 7;
	return _indexOfDay;
}

string MonthName(short Month)
{
	switch (Month)
	{
	case enMonths::Jan:
		return "Jan";
	case enMonths::Feb:
		return "Feb";
	case enMonths::Mar:
		return "Mar";
	case enMonths::Apr:
		return "Apr";
	case enMonths::May:
		return "May";
	case enMonths::Jun:
		return "Jun";
	case enMonths::Jul:
		return "Jul";
	case enMonths::Aug:
		return "Aug";
	case enMonths::Sep:
		return "Sep";
	case enMonths::Oct:
		return "Oct";
	case enMonths::Nov:
		return "Nov";
	case enMonths::Dec:
		return "Dec";
	}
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
	return "Invalid Day Number!";
}

void PrintMonthCalendar(short Year, short Month)
{
	short _FirstDayIndex = getDayIndex(Year, Month, 1);
	short _NumberOfDays = NumberOfDaysInMonth(Year, Month);
	short Day;

	printf("\n_________________%s_________________\n\n", MonthName(Month).c_str());

	printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat  \n");

	for (Day = 0; Day < _FirstDayIndex; Day++)
	{
		printf("     ");
	}

	for (int i = 1; i <= _NumberOfDays; i++)
	{

		printf("%5d", i);
		Day++;

		if (Day == 7)
		{
			printf("\n");
			Day = 0;
		}
	}

	printf("\n____________________________________\n\n");

}

void PrintYearCalendar(short Year)
{

	printf("\n____________________________________\n\n");
	  printf("            Calendar - %d           ", Year);
	printf("\n____________________________________\n\n");
	for (int Month = 1; Month <= 12; Month++)
	{
		PrintMonthCalendar(Year, Month);
	}
}

int main()
{
	short Year = ReadNumber("Enter a Year : ");
	PrintYearCalendar(Year);

	return 0;
}