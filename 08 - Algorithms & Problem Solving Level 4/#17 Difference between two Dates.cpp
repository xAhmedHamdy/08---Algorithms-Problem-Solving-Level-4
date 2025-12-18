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

bool isFirstDateLessThanSecondDate(const stDate& FirstDate, const stDate& SecondDate)
{
	if (FirstDate.Year != SecondDate.Year)
		return (FirstDate.Year < SecondDate.Year);
	if (FirstDate.Month != SecondDate.Month)
		return (FirstDate.Month < SecondDate.Month);
	return (FirstDate.Day < SecondDate.Day);
}

void SwapTwoDates(stDate& FirstDate, stDate& SecondDate)
{
	stDate TempDate;

	TempDate.Day = FirstDate.Day;
	TempDate.Month = FirstDate.Month;
	TempDate.Year = FirstDate.Year;

	FirstDate.Day = SecondDate.Day;
	FirstDate.Month = SecondDate.Month;
	FirstDate.Year = SecondDate.Year;

	SecondDate.Day = TempDate.Day;
	SecondDate.Month = TempDate.Month;
	SecondDate.Year = TempDate.Year;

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

int main()
{
	stDate FirstDate, SecondDate;

	FirstDate.Day = ReadNumber("Enter First Date Day : ");
	FirstDate.Month = ReadNumber("Enter First Date Month : ");
	FirstDate.Year = ReadNumber("Enter First Date Year : ");

	cout << endl;

	SecondDate.Day = ReadNumber("Enter Second Date Day : ");
	SecondDate.Month = ReadNumber("Enter Second Date Month : ");
	SecondDate.Year = ReadNumber("Enter Second Date Year : ");

	cout << endl;

	printf("\nDifference is : %d", GetDifferenceBetweenTwoDates(FirstDate, SecondDate));
	printf("\nDifference (Including End Day) : %d", GetDifferenceBetweenTwoDates(FirstDate, SecondDate, true));

	return 0;
}