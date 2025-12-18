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

bool ValidateDate(const stDate& Date)
{
	return ((Date.Year > 0) && (Date.Month > 0 && Date.Month <= 12) && (Date.Day > 0 && Date.Day <= NumberOfDaysInMonth(Date.Year, Date.Month))); 
}

stDate GetDateInfo()
{
	stDate Date;
	Date.Day = ReadNumber("Enter First Date Day : ");
	Date.Month = ReadNumber("Enter First Date Month : ");
	Date.Year = ReadNumber("Enter First Date Year : ");
	return Date;
}

int main()
{
	stDate Date = GetDateInfo();

	cout << endl;

	(ValidateDate(Date)) ? printf("\nYes, Date is a valid date") : printf("\nNo, Date is NOT a valid date");

	return 0;
}