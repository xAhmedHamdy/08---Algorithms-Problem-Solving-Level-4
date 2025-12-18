#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct stDate
{
	short Day;
	short Month;
	short Year;
};

vector <string> SplitString(string Text, string Delim)
{
	vector <string> Tokens;
	int Start = 0, End = 0;

	while ((End = Text.find(Delim, Start)) != string::npos)
	{
		if (End != 0)
		{
			Tokens.push_back(Text.substr(Start, End - Start));
			Start = End + Delim.length();
		}
		else
		{
			Start = End + Delim.length(); //Shfit to char after delim (because string starting with delim)
		}
	}

	if (Text.substr(Start) != "")
	{
		Tokens.push_back(Text.substr(Start));
	}

	return Tokens;
}

string ReadStringDate()
{
	string strDate;
	cout << "Please Enter Date dd/mm/yyyy ? ";
	getline(cin >> ws, strDate);
	return strDate;
}

stDate ConvertDateStringToStruct(string strDate) 
{
	stDate Date;
	vector <string> Tokens = SplitString(strDate, "/");

	Date.Day = stoi(Tokens[0]);
	Date.Month = stoi(Tokens[1]);
	Date.Year = stoi(Tokens[2]);

	return Date;
}

string PrintDate(stDate Date)
{
	return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
}

int main()
{
	string strDate = ReadStringDate();
	stDate Date = ConvertDateStringToStruct(strDate);

	cout << endl;

	printf("\nDay   : %d", Date.Day);
	printf("\nMonth : %d", Date.Month);
	printf("\nYear  : %d", Date.Year);

	cout << endl;

	printf("\nYou Entered : %s", PrintDate(Date).c_str());

	return 0;
}