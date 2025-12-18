#include <iostream>
#include <limits>
using namespace std;

enum enWeekDays { Sun, Mon, Tue, Wed, Thr, Fri, Sat };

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

short getDayIndex(short Year, short Month, short Day)
{
	short A = (14 - Month) / 12;
	short Y = Year - A;
	short M = Month + 12*A - 2;

	short _indexOfDay = (Day + Y + (Y / 4) - (Y / 100) + (Y / 400) + ((31 * M) / 12)) % 7;
	return _indexOfDay;
}

string DayName(short Year, short Month, short Day)
{
	switch (getDayIndex(Year, Month, Day))
	{
	case enWeekDays::Sun:
		return "Sun";
	case enWeekDays::Mon:
		return "Mon";
	case enWeekDays::Tue:
		return "Tue";
	case enWeekDays::Wed:
		return "Wed";
	case enWeekDays::Thr:
		return "Thr";
	case enWeekDays::Fri:
		return "Fri";
	case enWeekDays::Sat:
		return "Sat";
	}
	return "Invalid Day!";
}

int main()
{
	short Year = ReadNumber("Enter a Year : ");
	short Month = ReadNumber("Enter a Month : ");
	short Day = ReadNumber("Enter a Day : ");
	cout << "\nDay "<< Day << "/" << Month << "/" << Year << " is : " << DayName(Year, Month, Day);
	return 0;
}