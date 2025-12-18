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

bool isFirstDateLessThanSecondDate(const stDate& FirstDate,const stDate& SecondDate)
{
	if (FirstDate.Year != SecondDate.Year)
		return (FirstDate.Year < SecondDate.Year);
	if (FirstDate.Month != SecondDate.Month)
		return (FirstDate.Month < SecondDate.Month);
	return (FirstDate.Day < SecondDate.Day);
}

void PrintComparisonResults(bool FirstDateLessThanSecondDate)
{
	if (FirstDateLessThanSecondDate)
	{
		printf("Yes, First Date is Less Than Second Date");
	}
	else
	{
		printf("No, First Date is Greater Than Second Date");
	}
}

int main()
{
	stDate FirstDate,SecondDate;

	FirstDate.Day = ReadNumber("Enter First Date Day : ");
	FirstDate.Month = ReadNumber("Enter First Date Month : ");
	FirstDate.Year = ReadNumber("Enter First Date Year : ");

	cout << endl;

	SecondDate.Day = ReadNumber("Enter Second Date Day : ");
	SecondDate.Month = ReadNumber("Enter Second Date Month : ");
	SecondDate.Year = ReadNumber("Enter Second Date Year : ");

	cout << endl;

	PrintComparisonResults(isFirstDateLessThanSecondDate(FirstDate, SecondDate));

	return 0;
}