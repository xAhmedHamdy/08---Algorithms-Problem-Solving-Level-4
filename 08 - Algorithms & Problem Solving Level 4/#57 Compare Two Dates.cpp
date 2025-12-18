#include <iostream>
#include <string>
using namespace std;

struct stDate
{
	short Day;
	short Month;
	short Year;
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

void PrintComparisonResults(enComparison CompartionResults)
{
	printf("Comparison Results : %d", (short)CompartionResults);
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

	PrintComparisonResults(CompareTwoDates(FirstDate,SecondDate));

	return 0;
}