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

bool isFirstDateEqualToSecondDate(const stDate& FirstDate, const stDate& SecondDate)
{
	return (FirstDate.Year == SecondDate.Year && FirstDate.Month == SecondDate.Month && FirstDate.Day == SecondDate.Day);
}

void PrintComparisonResults(bool FirstDateLessThanSecondDate)
{
	if (FirstDateLessThanSecondDate)
	{
		printf("Yes, First Date is Equal to Second Date");
	}
	else
	{
		printf("No, First Date is NOT Equal to Second Date");
	}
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

	PrintComparisonResults(isFirstDateEqualToSecondDate(FirstDate, SecondDate));

	return 0;
}