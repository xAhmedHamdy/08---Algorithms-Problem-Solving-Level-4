#include <iostream>
#include <string>
using namespace std;

struct stDate
{
	short Day;
	short Month;
	short Year;
};

struct stPeriod
{
	stDate StartDate;
	stDate EndDate;
};

enum enComparison { Before = -1, Equal = 0, After = 1 };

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

bool isFirstDateLessThanSecondDate(const stDate& FirstDate, const stDate& SecondDate)
{
	if (FirstDate.Year != SecondDate.Year)
		return (FirstDate.Year < SecondDate.Year);
	if (FirstDate.Month != SecondDate.Month)
		return (FirstDate.Month < SecondDate.Month);
	return (FirstDate.Day < SecondDate.Day);
}

bool isFirstDateEqualToSecondDate(const stDate& FirstDate, const stDate& SecondDate)
{
	return (FirstDate.Year == SecondDate.Year && FirstDate.Month == SecondDate.Month && FirstDate.Day == SecondDate.Day);
}

bool isFirstDateGreaterThanSecondDate(const stDate& FirstDate, const stDate& SecondDate)
{
	return ((!isFirstDateLessThanSecondDate(FirstDate, SecondDate)) && (!isFirstDateEqualToSecondDate(FirstDate, SecondDate)));
}

enComparison CompareTwoDates(const stDate& FirstDate, const stDate& SecondDate)
{
	if (isFirstDateLessThanSecondDate(FirstDate, SecondDate))
		return enComparison::Before;
	if (isFirstDateEqualToSecondDate(FirstDate, SecondDate))
		return enComparison::Equal;

	return enComparison::After;
}

void SwapTwoDates(stDate& FirstDate, stDate& SecondDate)
{
	stDate TempDate;

	TempDate = FirstDate;
	FirstDate = SecondDate;
	SecondDate = TempDate;
}

int GetDifferenceBetweenTwoDates(stDate FirstDate, stDate SecondDate, bool _includeEndDay = false)
{
	int Difference = 0;

	if (!isFirstDateLessThanSecondDate(FirstDate, SecondDate))
		SwapTwoDates(FirstDate, SecondDate);

	while ((FirstDate.Year != (SecondDate.Year - 1)) && (FirstDate.Year != SecondDate.Year))
	{
		Difference += (isLeapYear(FirstDate.Year + 1)) ? 366 : 365;
		FirstDate.Year++;
	}

	while (isFirstDateLessThanSecondDate(FirstDate, SecondDate))
	{
		Difference++;
		FirstDate = IncreaseDateByOne(FirstDate);
	}

	return _includeEndDay ? ++Difference : Difference;
}

stPeriod GetPeriodInfo()
{
	stPeriod Period;

	printf("\n\nEnter Start Date : \n\n");

	Period.StartDate.Day = ReadNumber("Enter a Day : ");
	Period.StartDate.Month = ReadNumber("Enter a Month : ");
	Period.StartDate.Year = ReadNumber("Enter a Year : ");

	printf("\n\nEnter End Date : \n\n");

	Period.EndDate.Day = ReadNumber("Enter a Day : ");
	Period.EndDate.Month = ReadNumber("Enter a Month : ");
	Period.EndDate.Year = ReadNumber("Enter a Year : ");

	return Period;
}

bool isOverlappedPeriods(stPeriod& FirstPeriod, stPeriod& SecondPeriod)
{
	// || Because, we don't know which of periods start first
	if (CompareTwoDates(FirstPeriod.EndDate, SecondPeriod.StartDate) == enComparison::Before //First period start first
		|| CompareTwoDates(SecondPeriod.EndDate, FirstPeriod.StartDate) == enComparison::Before) //Second period start first
		return false;
	else
		return true;
}

void SwapTwoPeriods(stPeriod& FirstPeriod, stPeriod& SecondPeriod)
{
	stPeriod Temp;

	Temp = FirstPeriod;
	FirstPeriod = SecondPeriod;
	SecondPeriod = Temp;
}

int NumberOfOverlappedDays(stPeriod& FirstPeriod, stPeriod& SecondPeriod)
{
	int Days = 0;

	if (isFirstDateGreaterThanSecondDate(FirstPeriod.StartDate, SecondPeriod.StartDate))
		SwapTwoPeriods(FirstPeriod, SecondPeriod);

	if (isOverlappedPeriods(FirstPeriod, SecondPeriod))
		Days = GetDifferenceBetweenTwoDates(FirstPeriod.EndDate, SecondPeriod.StartDate);

	return Days;
}

int main()
{
	printf("Enter First Period : ");
	stPeriod FirstPeriod = GetPeriodInfo();

	cout << "\n\n";

	printf("Enter Second Period : ");
	stPeriod SecondPeriod = GetPeriodInfo();

	printf("Overlapped Days Count is : %d", NumberOfOverlappedDays(FirstPeriod, SecondPeriod));
	return 0;
}