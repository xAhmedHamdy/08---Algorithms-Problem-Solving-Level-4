#pragma warning(disable : 4996)
#include <iostream>
#include <ctime>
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

int GetAgeInDays(stDate BirthDate)
{
	stDate CurrentDate;
	int Difference = 0;

	time_t now = time(0); //Get Current Time
	tm* ltm = localtime(&now); //Convert to Local Time Structure

	CurrentDate.Day = ltm->tm_mday;
	CurrentDate.Month = ltm->tm_mon + 1;
	CurrentDate.Year = ltm->tm_year + 1900;
	

	if (!isFirstDateLessThanSecondDate(BirthDate, CurrentDate))
		SwapTwoDates(BirthDate, CurrentDate);

	while ((BirthDate.Year != (CurrentDate.Year - 1)) && (BirthDate.Year != CurrentDate.Year))
	{
		Difference += (isLeapYear(BirthDate.Year + 1)) ? 366 : 365;
		BirthDate.Year++;
	}

	while (isFirstDateLessThanSecondDate(BirthDate, CurrentDate))
	{
		Difference++;
		BirthDate = IncreaseDateByOne(BirthDate);
	}

	return Difference;
}

int main()
{
	stDate Date;

	printf("Please Enter Your Birth Date : \n\n");

	Date.Day = ReadNumber("Enter a Day : ");
	Date.Month = ReadNumber("Enter a Month : ");
	Date.Year = ReadNumber("Enter a Year : ");

	cout << endl;

	cout << "\nYour Age is " << GetAgeInDays(Date) << " Day(s)." << endl;

	return 0;
}