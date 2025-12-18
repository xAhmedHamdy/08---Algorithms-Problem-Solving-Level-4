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

bool isOverlappedPeriods(stPeriod& FirstPeriod, stPeriod& SecondPeriod)
{
	// || Because, we don't know which of periods start first
	if (CompareTwoDates(FirstPeriod.EndDate, SecondPeriod.StartDate) == enComparison::Before //First period start first
		|| CompareTwoDates(SecondPeriod.EndDate, FirstPeriod.StartDate) == enComparison::Before) //Second period start first
		return false;
	else
		return true;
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

int main()
{
	printf("Enter First Period : ");
	stPeriod FirstPeriod = GetPeriodInfo();

	cout << "\n\n";

	printf("Enter Second Period : ");
	stPeriod SecondPeriod = GetPeriodInfo();

	(isOverlappedPeriods(FirstPeriod, SecondPeriod)) ? printf("\nYes, Periods are overlapped") : printf("\nNo, Periods aren't overlapped");

	return 0;
}