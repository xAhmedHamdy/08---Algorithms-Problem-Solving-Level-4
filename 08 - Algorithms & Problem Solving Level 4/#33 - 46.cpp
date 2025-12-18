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

bool isFirstDayInMonth(const stDate& Date)
{
	return (Date.Day == 1);
}

bool isFirstMonthInYear(short Month)
{
	return (Month == 1);
}

stDate DecreaseDateByOne(stDate CurrentDate)
{

	if (!isFirstDayInMonth(CurrentDate))
	{
		CurrentDate.Day -= 1;
	}

	else
	{
		if (!isFirstMonthInYear(CurrentDate.Month))
		{
			CurrentDate.Month -= 1;
			CurrentDate.Day = NumberOfDaysInMonth(CurrentDate.Year, CurrentDate.Month);
		}
		else
		{
			CurrentDate.Year -= 1;
			CurrentDate.Month = 12;
			CurrentDate.Day = 31;
		}
	}
	return CurrentDate;
}

stDate DecreaseDateByXDays(int Days, stDate CurrentDate)
{
	for (int Day = 1; Day <= Days; Day++)
	{
		CurrentDate = DecreaseDateByOne(CurrentDate);
	}
	return CurrentDate;
}

stDate DecreaseDateByOneWeek(stDate CurrentDate)
{
	for (int Day = 1; Day <= 7; Day++)
	{
		CurrentDate = DecreaseDateByOne(CurrentDate);
	}
	return CurrentDate;
}

stDate DecreaseDateByXWeeks(int Weeks, stDate CurrentDate)
{
	for (int Week = 1; Week <= Weeks; Week++)
	{
		CurrentDate = DecreaseDateByOneWeek(CurrentDate);
	}
	return CurrentDate;
}

stDate DecreaseDateByOneMonth(stDate CurrentDate)
{
	if (CurrentDate.Month == 1)
	{
		CurrentDate.Month = 12;
		CurrentDate.Year--;
	}
	else
	{
		CurrentDate.Month--;
	}

	short NumberOfDaysInPreviousMonth = NumberOfDaysInMonth(CurrentDate.Year, CurrentDate.Month);

	if (CurrentDate.Day > NumberOfDaysInPreviousMonth)
	{
		CurrentDate.Day = NumberOfDaysInPreviousMonth;
	}
	return CurrentDate;
}

stDate DecreaseDateByXMonths(int Months, stDate CurrentDate)
{
	for (int Month = 1; Month <= Months; Month++)
	{
		CurrentDate = DecreaseDateByOneMonth(CurrentDate);
	}
	return CurrentDate;
}

stDate DecreaseDateByOneYear(stDate CurrentDate)
{
	CurrentDate.Year--;

	if (CurrentDate.Month == 2 && (CurrentDate.Day == 28 || CurrentDate.Day == 29))
	{
		CurrentDate.Day = NumberOfDaysInMonth(CurrentDate.Year, 2);
	}

	return CurrentDate;
}

stDate DecreaseDateByXYears(int Years, stDate CurrentDate)
{
	for (int Year = 1; Year <= Years; Year++)
	{
		CurrentDate = DecreaseDateByOneYear(CurrentDate);
	}
	return CurrentDate;
}

stDate DecreaseDateByXYearsFaster(int Years, stDate CurrentDate)
{
	CurrentDate.Year -= Years;
	return CurrentDate;
}

stDate DecreaseDateByOneDecade(stDate CurrentDate)
{
	CurrentDate.Year -= 10;
	return CurrentDate;
}

stDate DecreaseDateByXDecades(int Decades, stDate CurrentDate)
{
	for (int Decade = 1; Decade <= Decades; Decade++)
	{
		CurrentDate = DecreaseDateByOneDecade(CurrentDate);
	}
	return CurrentDate;
}

stDate DecreaseDateByXDecadesFaster(int Decades, stDate CurrentDate)
{
	CurrentDate.Year -= Decades * 10;
	return CurrentDate;
}

stDate DecreaseDateByOneCentury(stDate CurrentDate)
{
	CurrentDate.Year -= 100;
	return CurrentDate;
}

stDate DecreaseDateByOneMillennium(stDate CurrentDate)
{
	CurrentDate.Year -= 1000;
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

	printf("\n\nDate After : \n\n");

	Date = DecreaseDateByOne(Date);
	printf("\n01 - Subtracting One Day is : "); PrintDate(Date);

	Date = DecreaseDateByXDays(10, Date);
	printf("\n02 - Subtracting 10 Days is : "); PrintDate(Date);

	Date = DecreaseDateByOneWeek(Date);
	printf("\n03 - Subtracting One Week is : "); PrintDate(Date);

	Date = DecreaseDateByXWeeks(10, Date);
	printf("\n04 - Subtracting 10 Weeks is : "); PrintDate(Date);

	Date = DecreaseDateByOneMonth(Date);
	printf("\n05 - Subtracting One Month is : "); PrintDate(Date);

	Date = DecreaseDateByXMonths(5, Date);
	printf("\n06 - Subtracting 5 Months is : "); PrintDate(Date);

	Date = DecreaseDateByOneYear(Date);
	printf("\n07 - Subtracting One Year is : "); PrintDate(Date);

	Date = DecreaseDateByXYears(10, Date);
	printf("\n08 - Subtracting 10 Years is : "); PrintDate(Date);

	Date = DecreaseDateByXYearsFaster(10, Date);
	printf("\n09 - Subtracting 10 Years (Faster) is : "); PrintDate(Date);

	Date = DecreaseDateByOneDecade(Date);
	printf("\n10 - Subtracting One Decade is : "); PrintDate(Date);

	Date = DecreaseDateByXDecades(10, Date);
	printf("\n11 - Subtracting 10 Decades is : "); PrintDate(Date);

	Date = DecreaseDateByXDecadesFaster(10, Date);
	printf("\n12 - Subtracting 10 Decades (Faster) is : "); PrintDate(Date);

	Date = DecreaseDateByOneCentury(Date);
	printf("\n13 - Subtracting One Century is : "); PrintDate(Date);

	Date = DecreaseDateByOneMillennium(Date);
	printf("\n14 - Subtracting One Millennium is : "); PrintDate(Date);

	return 0;
}