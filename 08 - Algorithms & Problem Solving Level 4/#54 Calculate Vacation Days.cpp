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

bool isLastDayInMonth(const stDate& Date)
{
	return (Date.Day == NumberOfDaysInMonth(Date.Year, Date.Month));
}

bool isLastMonthInYear(short Month)
{
	return (Month == 12);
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

bool isFirstDateEqualToSecondDate(const stDate& FirstDate, const stDate& SecondDate)
{
	return (FirstDate.Year == SecondDate.Year && FirstDate.Month == SecondDate.Month && FirstDate.Day == SecondDate.Day);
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

short CalculateVacationDays(stDate VacationStartDate, stDate VacationEndDate)
{
	short VacationDays = 0;
	while (!isFirstDateEqualToSecondDate(VacationStartDate, VacationEndDate))
	{
		if (!isWeekend(VacationStartDate))
		{
			VacationDays++;
		}
		VacationStartDate = IncreaseDateByOne(VacationStartDate);
	}
	return VacationDays;
}

void PrintDate(stDate CurrentDate)
{
	printf("%s", DayName(CurrentDate).c_str());
	printf(", %d/%d/%d \n", CurrentDate.Day, CurrentDate.Month, CurrentDate.Year);
}

int main()
{
	stDate VacationStartDate, VacationEndDate;

	printf("Vacation Starts : \n");
	VacationStartDate.Day = ReadNumber("Enter First Date Day : ");
	VacationStartDate.Month = ReadNumber("Enter First Date Month : ");
	VacationStartDate.Year = ReadNumber("Enter First Date Year : ");

	cout << endl;

	printf("Vacation Ends : \n");
	VacationEndDate.Day = ReadNumber("Enter Second Date Day : ");
	VacationEndDate.Month = ReadNumber("Enter Second Date Month : ");
	VacationEndDate.Year = ReadNumber("Enter Second Date Year : ");

	cout << endl;

	printf("Vacation From : "); PrintDate(VacationStartDate);
	printf("Vacation To   : "); PrintDate(VacationEndDate);

	cout << endl;

	printf("Acual Vacation Days is : %d", CalculateVacationDays(VacationStartDate, VacationEndDate));

}