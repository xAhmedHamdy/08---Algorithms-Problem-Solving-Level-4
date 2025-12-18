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

string ReplaceWord(string Text, string Old, string New)  //Using bulit in func replace()
{
	int Pos = 0;
	while ((Pos = Text.find(Old)) != string::npos)
	{
		Text.replace(Pos, Old.length(), New);
	}
	return Text;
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

string PrintDate(stDate& Date, const string& Format = "dd/mm/yyyy")
{
	string FormatedDate = Format;

	FormatedDate = ReplaceWord(FormatedDate, "dd", to_string(Date.Day));
	FormatedDate = ReplaceWord(FormatedDate, "mm", to_string(Date.Month));
	FormatedDate = ReplaceWord(FormatedDate, "yyyy", to_string(Date.Year));

	return FormatedDate;
}

int main()
{
	string strDate = ReadStringDate();
	stDate Date = ConvertDateStringToStruct(strDate);

	cout << endl;
	cout << PrintDate(Date) << '\n' << endl;
	cout << PrintDate(Date, "yyyy/dd/mm") << '\n' << endl;
	cout << PrintDate(Date, "mm/dd/yyyy") << '\n' << endl;
	cout << PrintDate(Date, "mm-dd-yyyy") << '\n' << endl;
	cout << PrintDate(Date, "dd-mm-yyyy") << '\n' << endl;
	cout << PrintDate(Date, "dd~mm~yyyy") << '\n' << endl;
	cout << PrintDate(Date, "Date:dd, Month:mm, Year:yyyy") << '\n' << endl;

	return 0;
}