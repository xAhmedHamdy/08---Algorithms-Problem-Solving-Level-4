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

stDate GetDateInfo()
{
	stDate Date;
	Date.Day = ReadNumber("Enter First Date Day : ");
	Date.Month = ReadNumber("Enter First Date Month : ");
	Date.Year = ReadNumber("Enter First Date Year : ");
	return Date;
}

stPeriod GetPeriodInfo()
{
	stPeriod Period;

	printf("\nEnter Start Date : \n");

	Period.StartDate.Day = ReadNumber("Enter a Day : ");
	Period.StartDate.Month = ReadNumber("Enter a Month : ");
	Period.StartDate.Year = ReadNumber("Enter a Year : ");

	printf("\nEnter End Date : \n");

	Period.EndDate.Day = ReadNumber("Enter a Day : ");
	Period.EndDate.Month = ReadNumber("Enter a Month : ");
	Period.EndDate.Year = ReadNumber("Enter a Year : ");

	return Period;
}

bool isDateWithinPeriod(stDate Date, stPeriod Period)
{
	return (CompareTwoDates(Date, Period.StartDate) == enComparison::After && CompareTwoDates(Date, Period.EndDate) == enComparison::Before);
}

int main()
{
	printf("Enter Period : \n");
	stPeriod Period = GetPeriodInfo();

	cout << "\n";

	printf("Enter Date to Check : \n");
	stDate Date = GetDateInfo();

	(isDateWithinPeriod(Date, Period)) ? printf("Yes, Date is within Period") : printf("No, Date is NOT within Period");

	return 0;
}