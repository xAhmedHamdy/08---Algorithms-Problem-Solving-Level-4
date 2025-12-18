#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

const string ClientsFileName = "ClientsData.txt";

struct stClientData
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	int AccountBalance;
};

stClientData CurrentClient;

enum enProcess { QuickWithdraw = 1, NormalWithdraw = 2, Deposit = 3, CheckBalance = 4, Logout = 5 };

enum enQuickWithdrawOptions { Twenty = 1, Fifty = 2, OneHundred = 3, TwoHundred = 4, FourHundred = 5, SixHundred = 6, EightHundred = 7, OneThousand = 8, Exit = 9 };

//Functions Declartions

void _NormalWithdraw();
void _Deposit();
enProcess ReadProcess();
void PerformProcess(enProcess);
void ShowMainMenuScreen();
void ShowQuickWithdrawScreen();
void ShowNormalWithdrawScreen();
void ShowDepositScreen();
void ShowCheckBalanceScreen();
void GoBackToMainMenu(); 
void LoginScreen();

int ReadNumberInRange(string Message, int Start, int End) {
	while (true) {
		int Num;
		cout << Message;
		cin >> Num;
		if (Num >= Start && Num <= End) {
			return Num;
		}
	}
}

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

stClientData ConvertLineToClientData(string Line, string Delim = "##")
{
	stClientData ClientData;
	vector <string> vClientData = SplitString(Line, Delim);

	if (vClientData.size() != 5)
	{
		cout << "Invalid line format: " << Line << endl;
		return {};
	}

	ClientData.AccountNumber = vClientData[0];
	ClientData.PinCode = vClientData[1];
	ClientData.Name = vClientData[2];
	ClientData.Phone = vClientData[3];
	ClientData.AccountBalance = stoi(vClientData[4]);

	return ClientData;
}

string ConvertClientDataToSingleLine(const stClientData& Data, string Delim = "##")
{
	string ClientRecord;

	ClientRecord += Data.AccountNumber + Delim;
	ClientRecord += Data.PinCode + Delim;
	ClientRecord += Data.Name + Delim;
	ClientRecord += Data.Phone + Delim;
	ClientRecord += to_string(Data.AccountBalance);

	return ClientRecord;
}

vector<stClientData> LoadClientsDataFromFile(string FileName) {
	fstream File;
	vector<stClientData> vClients_Data;
	File.open(FileName, ios::in); //ReadMode
	if (File.is_open())
	{
		string Line;
		while (getline(File, Line))
		{
			if (Line != "")
			{
				vClients_Data.push_back(ConvertLineToClientData(Line));
			}
		}
		File.close();
	}
	return vClients_Data;
}

void AddClientsToFile(vector <stClientData> Clients_Data)
{
	fstream File;
	File.open(ClientsFileName, ios::out); //Write Mode
	if (File.is_open())
	{
		for (const stClientData& ClientData : Clients_Data)
		{
			File << ConvertClientDataToSingleLine(ClientData) << endl;
		}
		File.close();
	}
}

void UpdateCurrentClientDataInFile(stClientData& CurrentClient)
{
	vector<stClientData> vClients_Data = LoadClientsDataFromFile(ClientsFileName);

	for (int i = 0; i < vClients_Data.size(); i++)
	{
		if (vClients_Data[i].AccountNumber == CurrentClient.AccountNumber)
		{
			vClients_Data[i] = CurrentClient;
			break;
		}
	}
	AddClientsToFile(vClients_Data);
}

void _QuickWithdraw(short WithdrawAmount)
{

	if (WithdrawAmount > CurrentClient.AccountBalance)
	{
		cout << "\nAmount Exceeds the Balance, You Can Withdraw Up to " << CurrentClient.AccountBalance << endl;
		return;
	}

	char ConfirmWithdraw;

	cout << "\nAre You Sure You Want to Withdraw Amount " << WithdrawAmount << " from  Your Account (Y/N) ? ";
	cin >> ConfirmWithdraw;

	if (toupper(ConfirmWithdraw) == 'Y')
	{
		CurrentClient.AccountBalance -= WithdrawAmount;
		cout << "\nWithdraw Done Successfully, The New Balance is " << CurrentClient.AccountBalance;
		UpdateCurrentClientDataInFile(CurrentClient); // to Update the Current Client Data
	}
}

void _NormalWithdraw()
{
	int Withdraw;
	char ConfirmWithdraw;

	cout << "\nEnter Withdraw Amount (Note: Only Amounts Of Multiple Of 5's) : ";
	cin >> Withdraw;

	while ((Withdraw > CurrentClient.AccountBalance) || ((Withdraw % 5) != 0))
	{
		if (Withdraw > CurrentClient.AccountBalance)
		{
			cout << "\nAmount Exceeds the Balance, You Can Withdraw Up to " << CurrentClient.AccountBalance << endl;
			cout << "\nPlease Enter Withdraw Amount  : ";
			cin >> Withdraw;
		}

		else if (Withdraw % 5 != 0)
		{
			cout << "\nPlease Enter an Amount that Multiple Of 5's! : ";
			cin >> Withdraw;
		}
	}

	cout << "\nAre You Sure You Want to Withdraw Amount " << Withdraw << " from  Your Account (Y/N) ? ";
	cin >> ConfirmWithdraw;

	if (toupper(ConfirmWithdraw) == 'Y')
	{
		CurrentClient.AccountBalance -= Withdraw;
		cout << "\nWithdraw Done Successfully, The New Balance is " << CurrentClient.AccountBalance;
		UpdateCurrentClientDataInFile(CurrentClient); // to Update the Current Client Data
	}
}

void _Deposit()
{
	int Deposit;
	char ConfirmDeposit;

	cout << "\nEnter Deposit Amount : ";
	cin >> Deposit;

	cout << "\nAre You Sure You Want to Deposit Amount " << Deposit << " to Your Account (Y/N) ? ";
	cin >> ConfirmDeposit;

	if (toupper(ConfirmDeposit) == 'Y')
	{
		CurrentClient.AccountBalance += Deposit;
		cout << "\nDeposit Done Successfully, The New Balance is " << CurrentClient.AccountBalance;
		UpdateCurrentClientDataInFile(CurrentClient); // to Update the Current Client Data
	}
}

enProcess ReadProcess()
{
	short Process = ReadNumberInRange("Choose What Do You Want to Do [1..5] ? ", 1, 5);
	return (enProcess)Process;
}

enQuickWithdrawOptions ReadQuickWithdrawOption()
{
	short Option = ReadNumberInRange("Choose What Do You Want to Do [1..9] ? ", 1, 9);
	return (enQuickWithdrawOptions)Option;
}

void PerformProcess(enProcess Procces)
{
	switch (Procces)
	{
	case enProcess::QuickWithdraw:
		ShowQuickWithdrawScreen();
		break;
	case enProcess::NormalWithdraw:
		ShowNormalWithdrawScreen();
		break;
	case enProcess::Deposit:
		ShowDepositScreen();
		break;
	case enProcess::CheckBalance:
		ShowCheckBalanceScreen();
		break;
	case enProcess::Logout:
		LoginScreen();
		break;
	}
}

void PerformQuickWithdrawAmount(enQuickWithdrawOptions Option)
{
	switch (Option)
	{
	case enQuickWithdrawOptions::Twenty:
		_QuickWithdraw(20);
		break;
	case enQuickWithdrawOptions::Fifty:
		_QuickWithdraw(50);
		break;
	case enQuickWithdrawOptions::OneHundred:
		_QuickWithdraw(100);
		break;
	case enQuickWithdrawOptions::TwoHundred:
		_QuickWithdraw(200);
		break;
	case enQuickWithdrawOptions::FourHundred:
		_QuickWithdraw(400);
		break;
	case enQuickWithdrawOptions::SixHundred:
		_QuickWithdraw(600);
		break;
	case enQuickWithdrawOptions::EightHundred:
		_QuickWithdraw(800);
		break;
	case enQuickWithdrawOptions::OneThousand:
		_QuickWithdraw(1000);
		break;
	case enQuickWithdrawOptions::Exit:
		ShowMainMenuScreen();
		break;
	}
}

void ShowMainMenuScreen()
{
	system("cls");
	cout << "=========================================" << endl;
	cout << "\t\t" << "ATM Main Menu" << "\t\t" << endl;
	cout << "=========================================" << endl;
	cout << "\t" << "(1) Quick Withdraw" << endl;
	cout << "\t" << "(2) Normal Withdraw" << endl;
	cout << "\t" << "(3) Deposit" << endl;
	cout << "\t" << "(4) Check Balance" << endl;
	cout << "\t" << "(5) Logout" << endl;
	cout << "=========================================" << endl;
	PerformProcess(ReadProcess());
}

void ShowQuickWithdrawScreen()
{
	system("cls");
	cout << "=========================================" << endl;
	cout << "\t\t" << "Quick Withdraw" << "\t\t" << endl;
	cout << "=========================================" << endl;
	cout << "\t" << "(1) 20            (2) 50 " << endl;
	cout << "\t" << "(3) 100           (4) 200 " << endl;
	cout << "\t" << "(5) 400           (6) 600 " << endl;
	cout << "\t" << "(7) 800           (8) 1000" << endl;
	cout << "\t" << "        (9) Exit          " << endl;
	cout << "=========================================" << endl;
	cout << "\n";
	cout << "=========================================" << endl;
	cout << "\t" << "Your Balance is : " << CurrentClient.AccountBalance << "\t" << endl;
	cout << "=========================================" << endl;
	PerformQuickWithdrawAmount(ReadQuickWithdrawOption());
	GoBackToMainMenu();
}

void ShowNormalWithdrawScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Normal Withdraw Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_NormalWithdraw();
	GoBackToMainMenu();
}

void ShowDepositScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Deposit Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_Deposit();
	GoBackToMainMenu();
}

void ShowCheckBalanceScreen()
{
	system("cls");
	cout << "=========================================" << endl;
	cout << "\t" << "  Check Balance Screen" << "\t" << endl;
	cout << "=========================================" << endl;
	cout << "\n\n";
	cout << "=========================================" << endl;
	cout << "\t" << "Your Balance is : " << CurrentClient.AccountBalance << "\t" << endl;
	cout << "=========================================" << endl;
	GoBackToMainMenu();
}

void GoBackToMainMenu()
{
	cout << "\n\nPress any key to go back to Main Menu...";
	system("pause>0");
	ShowMainMenuScreen();
}

bool isValidClient(stClientData& Client)
{
	vector<stClientData> vClients_Data = LoadClientsDataFromFile(ClientsFileName);
	for (const stClientData& ClientData : vClients_Data)
	{
		if ((ClientData.AccountNumber == Client.AccountNumber) && (ClientData.PinCode == Client.PinCode))
		{
			Client = ClientData; //Note Client is called by reference
			return true;
		}
	}
	return false;
}

stClientData IdentifyCurrentClient()
{
	stClientData CurrentClient;

	cout << "Enter Account Number : ";
	cin >> CurrentClient.AccountNumber;

	cout << "Enter Pin Code : ";
	cin >> CurrentClient.PinCode;

	while (!isValidClient(CurrentClient))
	{
		cout << "\nInvalid Account Number Or Pin Code!\n" << endl;

		cout << "Enter Username : ";
		cin >> CurrentClient.AccountNumber;

		cout << "Enter Password : ";
		cin >> CurrentClient.PinCode;
	}

	return CurrentClient;
}

void LoginScreen()
{
	system("cls");
	cout << "------------------------------------" << endl;
	cout << "            Login Screen            " << endl;
	cout << "------------------------------------" << endl;
	CurrentClient = IdentifyCurrentClient();
	ShowMainMenuScreen();
}

int main()
{

	LoginScreen();

	return 0;
}