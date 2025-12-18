#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

//1. Split Number into parts of length 3 from left to right
//2. Implement a function to take number of length 3 and return an eq string
//3. Implement a function to take eq string of number and scope and return eq string in a speci scope

string Digits[10] = { "", "One" ,"Two","Three","Four","Five","Six","Seven","Eight","Nine" };
string Tens[10] = { "", "","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
string Teens[10] = { "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen","Sixteen", "Seventeen", "Eighteen", "Nineteen" };
string Appendix[5] = { "","Thousand","Million","Billion","Trillion" };

long long ReadNumber(string Message)
{
	long long Num;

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

vector<short> DivideNumberIntoThreeDigitParts(long long Num)
{
	vector<short> NumParts;
	short Remainder = 0;

	while (Num > 0)
	{
		Remainder = Num % 1000;
		NumParts.push_back(Remainder);
		Num /= 1000;
	}

	return NumParts;
}

string ThreeDigitNumberToText(short Num)
{
	string eqText;

	short _Hundred = Num / 100;

	if (Num == 0)
	{
		return "Zero";
	}

	if (_Hundred > 0)
	{
		eqText += Digits[_Hundred] + " " + "Hundred" + " ";
	}

	short Remainder = Num % 100;

	if (Remainder > 0)
	{
		if (Remainder >= 10 && Remainder <= 19)
		{
			eqText += Teens[Remainder - 10];
		}
		else
		{
			short _Unit = Remainder % 10;
			short _Ten = Remainder / 10;

			eqText += Tens[_Ten];

			if (_Unit > 0)
			{
				if (_Ten > 0)
				{
					eqText += "-";
				}
				eqText += Digits[_Unit];
			}
		}
	}

	return eqText;
}

string ConvertNumberToText(long long Num)
{
	string eqText;
	vector<short> NumParts = DivideNumberIntoThreeDigitParts(Num);

	for (int i = NumParts.size() - 1; i >= 0; i--)
	{
		eqText += ThreeDigitNumberToText(NumParts[i]);
		eqText += " ";
		eqText += Appendix[i];
		eqText += " ";
	}

	return eqText;
}

int main()
{
	cout << ConvertNumberToText(ReadNumber("Enter a Number : "));

	cout << endl;
	system("pause");
	return 0;
}