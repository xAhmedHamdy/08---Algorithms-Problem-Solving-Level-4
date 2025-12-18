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

stDate IncreaseDateByXDays(int Days, stDate CurrentDate)
{
	for (int Day = 1; Day <= Days; Day++)
	{
		CurrentDate = IncreaseDateByOne(CurrentDate);
	}
	return CurrentDate;
}

stDate IncreaseDateByOneWeek(stDate CurrentDate)
{
	for (int Day = 1; Day <= 7; Day++)
	{
		CurrentDate = IncreaseDateByOne(CurrentDate);
	}
	return CurrentDate;
}

stDate IncreaseDateByXWeeks(int Weeks, stDate CurrentDate)
{
	for (int Week = 1; Week <= Weeks; Week++)
	{
		CurrentDate = IncreaseDateByOneWeek(CurrentDate);
	}
	return CurrentDate;
}

stDate IncreaseDateByOneMonth(stDate CurrentDate)
{
	if (CurrentDate.Month == 12)
	{
		CurrentDate.Month = 1;
		CurrentDate.Year++;
	}
	else 
	{
		CurrentDate.Month++;
	}

	short NumberOfDaysInFutureMonth = NumberOfDaysInMonth(CurrentDate.Year, CurrentDate.Month);

	if (CurrentDate.Day > NumberOfDaysInFutureMonth)
	{
		CurrentDate.Day = NumberOfDaysInFutureMonth;
	}
	return CurrentDate;
}

stDate IncreaseDateByXMonths(int Months, stDate CurrentDate)
{
	for (int Month = 1; Month <= Months; Month++)
	{
		CurrentDate = IncreaseDateByOneMonth(CurrentDate);
	}
	return CurrentDate;
}

stDate IncreaseDateByOneYear(stDate CurrentDate)
{
	CurrentDate.Year++;
	
	if (CurrentDate.Month == 2 && (CurrentDate.Day == 28 || CurrentDate.Day == 29))
	{
		CurrentDate.Day = NumberOfDaysInMonth(CurrentDate.Year, 2);
	}

	return CurrentDate;
}

stDate IncreaseDateByXYears(int Years, stDate CurrentDate)
{
	for (int Year = 1 ; Year <= Years; Year++)
	{
		CurrentDate = IncreaseDateByOneYear(CurrentDate);
	}
	return CurrentDate;
}

stDate IncreaseDateByXYearsFaster(int Years, stDate CurrentDate)
{
	CurrentDate.Year += Years;
	return CurrentDate;
}

stDate IncreaseDateByOneDecade(stDate CurrentDate)
{
	CurrentDate.Year += 10;
	return CurrentDate;
}

stDate IncreaseDateByXDecades(int Decades, stDate CurrentDate)
{
	for (int Decade = 1; Decade <= Decades; Decade++)
	{
		CurrentDate = IncreaseDateByOneDecade(CurrentDate);
	}
	return CurrentDate;
}

stDate IncreaseDateByXDecadesFaster(int Decades, stDate CurrentDate)
{
	CurrentDate.Year += Decades * 10;
	return CurrentDate;
}

stDate IncreaseDateByOneCentury(stDate CurrentDate)
{
	CurrentDate.Year += 100;
	return CurrentDate;
}

stDate IncreaseDateByOneMillennium(stDate CurrentDate)
{
	CurrentDate.Year += 1000;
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

	Date = IncreaseDateByOne(Date);
	printf("\n01 - Adding One Day is : "); PrintDate(Date);

	Date = IncreaseDateByXDays(10, Date);
	printf("\n02 - Adding 10 Days is : "); PrintDate(Date);

	Date = IncreaseDateByOneWeek(Date);
	printf("\n03 - Adding One Week is : "); PrintDate(Date);

	Date = IncreaseDateByXWeeks(10, Date);
	printf("\n04 - Adding 10 Weeks is : "); PrintDate(Date);

	Date = IncreaseDateByOneMonth(Date);
	printf("\n05 - Adding One Month is : "); PrintDate(Date);

	Date = IncreaseDateByXMonths(5, Date);
	printf("\n06 - Adding 5 Months is : "); PrintDate(Date);

	Date = IncreaseDateByOneYear(Date);
	printf("\n07 - Adding One Year is : "); PrintDate(Date);

	Date = IncreaseDateByXYears(10, Date);
	printf("\n08 - Adding 10 Years is : "); PrintDate(Date);

	Date = IncreaseDateByXYearsFaster(10, Date);
	printf("\n09 - Adding 10 Years (Faster) is : "); PrintDate(Date);

	Date = IncreaseDateByOneDecade(Date);
	printf("\n10 - Adding One Decade is : "); PrintDate(Date);

	Date = IncreaseDateByXDecades(10, Date);
	printf("\n11 - Adding 10 Decades is : "); PrintDate(Date);

	Date = IncreaseDateByXDecadesFaster(10, Date);
	printf("\n12 - Adding 10 Decades (Faster) is : "); PrintDate(Date);

	Date = IncreaseDateByOneCentury(Date);
	printf("\n13 - Adding One Century is : "); PrintDate(Date);

	Date = IncreaseDateByOneMillennium(Date);
	printf("\n14 - Adding One Millennium is : "); PrintDate(Date);

	return 0;
}