#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

const string ClientsFileName = "ClientsData.txt";

const string UsersFileName = "UsersData.txt";

struct stClientData
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	int AccountBalance;
};

struct stUserData
{
	string Username;
	string Password;
	short Permissions;
};

stUserData CurrentUser;

enum enProcess { ShowClientsList = 1, AddNewClient = 2, DeleteClient = 3, UpdateClientData = 4, FindClient = 5, TransactionMenu = 6, ManageUsers = 7, Logout = 8 };

enum enTransaction { Deposit = 1, Withdraw = 2, BackToMainMenuFromTransactionMenu = 3 };

enum enManageUsers { ShowUserList = 1, AddNewUser = 2, DeleteUser = 3, UpdateUserDate = 4, FindUser = 5, BackToMainMenuFromManageUsersMenu = 6};

enum enUserPermissions{pAll = -1, pShowClientsList = 1, pAddNewClient = 2, pDeleteClient = 4, pUpdateClientData = 8, pFindClient = 16, pTransactionMenu = 32, pManageUsers = 64 };


//Functions Declartions
void _AddNewClients();
void _DeleteClient();
void _UpdateClient();
void _FindClient();
void _Deposit();
void _Withdraw();
void ShowMainMenuScreen();
void ShowClientsListScreen();
void AddNewClientScreen();
void DeleteClientScreen();
void UpdateClientDataScreen();
void FindClientScreen();
void ShowTransactionMenuScreen();
void DepositScreen();
void WithdrawScreen();
enProcess ReadProcess();
enTransaction ReadTransaction();
enManageUsers ReadManageUserProcess();
void PerformProcess(enProcess);
void PerformTransaction(enTransaction);
void PerformManageUserProcess(enManageUsers);
void GoBackToMainMenu();
void GoBackToTransactionMenu();
void GoBackToManageUsersMenu();
void ShowAccessDeniedMessage();
void LoginScreen();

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

string ConvertUserDataToSingleLine(const stUserData& Data, string Delim = "##")
{
	string UserRecord;

	UserRecord += Data.Username + Delim;
	UserRecord += Data.Password + Delim;
	UserRecord += to_string(Data.Permissions);

	return UserRecord;
}

void AddLineToFile(string FileName, string Line)
{
	fstream File;
	File.open(FileName, ios::out | ios::app);
	if (File.is_open())
	{
		File << Line << endl;
		File.close();
	}
}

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

stUserData ConvertLineToUserData(string Line, string Delim = "##")
{
	stUserData UserData;
	vector <string> vUserData = SplitString(Line, Delim);

	if (vUserData.size() != 3)
	{
		cout << "Invalid line format: " << Line << endl;
		return {};
	}

	UserData.Username = vUserData[0];
	UserData.Password = vUserData[1];
	UserData.Permissions = stoi(vUserData[2]);

	return UserData;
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

vector<stUserData> LoadUsersDataFromFile(string FileName) {
	fstream File;
	vector<stUserData> vUsers_Data;
	File.open(FileName, ios::in); //ReadMode
	if (File.is_open())
	{
		string Line;
		while (getline(File, Line))
		{
			if (Line != "")
			{
				vUsers_Data.push_back(ConvertLineToUserData(Line));
			}
		}
		File.close();
	}
	return vUsers_Data;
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

void AddUsersToFile(vector <stUserData> Users_Data)
{
	fstream File;
	File.open(UsersFileName, ios::out); //Write Mode
	if (File.is_open())
	{
		for (const stUserData& UserData : Users_Data)
		{
			File << ConvertUserDataToSingleLine(UserData) << endl;
		}
		File.close();
	}
}

void PrintClientCard(stClientData& Client)
{
	cout << "\n\nThe following are the Client Details :\n\n";

	cout << "AccountNumber  : " << Client.AccountNumber << endl;
	cout << "PinCode        : " << Client.PinCode << endl;
	cout << "Name           : " << Client.Name << endl;
	cout << "Phone          : " << Client.Phone << endl;
	cout << "AccountBalance : " << Client.AccountBalance << endl;
}

void PrintUserCard(stUserData& User)
{
	cout << "\n\nThe following are the User Details :\n\n";

	cout << "Username    : " << User.Username << endl;
	cout << "Password    : " << User.Password << endl;
	cout << "Premissions : " << User.Permissions << endl;
}

bool isExistingAccount(string FileName, string AccountNumber)
{
	fstream File;
	File.open(FileName, ios::in); //Read Mode

	if (File.is_open())
	{
		string Line;
		while (getline(File, Line))
		{
			if (ConvertLineToClientData(Line).AccountNumber == AccountNumber)
			{
				File.close();
				return true;
			}
		}
		File.close();
	}
	return false;
}

bool isExistingUser(string FileName, string Username)
{
	fstream File;
	File.open(FileName, ios::in); //Read Mode

	if (File.is_open())
	{
		string Line;
		while (getline(File, Line))
		{
			if (ConvertLineToUserData(Line).Username == Username)
			{
				File.close();
				return true;
			}
		}
		File.close();
	}
	return false;
}

short ReadUserPermissions()
{
	short Permissions = 0;
	char Ans;

	cout << "\nDo You Want to Give Full Access (Y/N) ? ";
	cin >> Ans;

	if (toupper(Ans) == 'Y')
	{
		return -1;
	}

	cout << "\nDo You Want to Give Access to : \n\n";

	cout << "Show Client List (Y/N) ? ";
	cin >> Ans;
	if (toupper(Ans) == 'Y')
	{
		Permissions += enUserPermissions::pShowClientsList;
	}

	cout << "Add New Client (Y/N) ? ";
	cin >> Ans;
	if (toupper(Ans) == 'Y')
	{
		Permissions += enUserPermissions::pAddNewClient;
	}

	cout << "Delete Client (Y/N) ? ";
	cin >> Ans;
	if (toupper(Ans) == 'Y')
	{
		Permissions += enUserPermissions::pDeleteClient;
	}

	cout << "Update Client (Y/N) ? ";
	cin >> Ans;
	if (toupper(Ans) == 'Y')
	{
		Permissions += enUserPermissions::pUpdateClientData;
	}

	cout << "Find Client (Y/N) ? ";
	cin >> Ans;
	if (toupper(Ans) == 'Y')
	{
		Permissions += enUserPermissions::pFindClient;
	}

	cout << "Transaction Menu (Y/N) ? ";
	cin >> Ans;
	if (toupper(Ans) == 'Y')
	{
		Permissions += enUserPermissions::pTransactionMenu;
	}

	cout << "Manage Users (Y/N) ? ";
	cin >> Ans;
	if (toupper(Ans) == 'Y')
	{
		Permissions += enUserPermissions::pManageUsers;
	}

	return Permissions;

}

bool CheckUserAccess(const enUserPermissions& RequiredPermission)
{
	if ((CurrentUser.Permissions == enUserPermissions::pAll) || (CurrentUser.Permissions & RequiredPermission) == RequiredPermission)
		return true;
	else
		return false;
}

void _AddNewClients()
{
	stClientData Client_Data;
	char AddMore = 'Y';
	while (toupper(AddMore) == 'Y')
	{
		cout << "\nAdding a New Client : \n" << endl;
		cout << "Enter Account Number : ";
		cin >> Client_Data.AccountNumber;
		while (isExistingAccount(ClientsFileName, Client_Data.AccountNumber))
		{
			cout << "Client With [" << Client_Data.AccountNumber << "] Already Exists, Please Enter Another Account : ";
			cin >> Client_Data.AccountNumber;
		}

		cout << "Enter Pin Code : ";
		cin >> Client_Data.PinCode;

		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Enter Name : ";
		getline(cin, Client_Data.Name);

		cout << "Enter Phone : ";
		cin >> Client_Data.Phone;

		cout << "Enter Account Balance : ";
		cin >> Client_Data.AccountBalance;

		AddLineToFile(ClientsFileName, ConvertClientDataToSingleLine(Client_Data));
		cout << "\nClient Added Successfully, Do You Want to Add More Clients (Y/N) ? ";
		cin >> AddMore;
	}
}

void _AddNewUsers()
{
	stUserData User_Data;
	char AddMore = 'Y';
	while (toupper(AddMore) == 'Y')
	{
		cout << "\nAdding a New User : \n" << endl;
		cout << "Enter Username : ";
		cin >> User_Data.Username;
		while (isExistingUser(UsersFileName, User_Data.Username))
		{
			cout << "User With [" << User_Data.Username << "] Already Exists, Please Enter Another Username : ";
			cin >> User_Data.Username;
		}

		cout << "Enter Password : ";
		cin >> User_Data.Password;

		User_Data.Permissions = ReadUserPermissions();

		AddLineToFile(UsersFileName, ConvertUserDataToSingleLine(User_Data));
		cout << "\nUser Added Successfully, Do You Want to Add More Users (Y/N) ? ";
		cin >> AddMore;
	}
} 

void _DeleteClient()
{
	string AccountNumber;
	cout << "Enter Account Number : ";
	cin >> AccountNumber;
	while (!(isExistingAccount(ClientsFileName, AccountNumber)))
	{
		cout << "Client With [" << AccountNumber << "] is Not Exists, Please Enter Right Account : ";
		cin >> AccountNumber;
	}
	vector<stClientData> Clients_Data = LoadClientsDataFromFile(ClientsFileName);

	for (int i = 0; i < Clients_Data.size(); i++)
	{
		if (Clients_Data[i].AccountNumber == AccountNumber)
		{
			char DeleteAcc;
			PrintClientCard(Clients_Data[i]);
			cout << "\nAre You Sure You Want to Delete this Account (Y/N) ? : ";
			cin >> DeleteAcc;

			if (toupper(DeleteAcc) == 'Y')
			{
				Clients_Data.erase(Clients_Data.begin() + i);
				cout << "\nClient Deleted Successfully" << endl;
			}
			break;
		}
	}
	AddClientsToFile(Clients_Data);
}

void _DeleteUser()
{
	string Username;
	cout << "Enter Username : ";
	cin >> Username;
	while (!(isExistingUser(UsersFileName, Username)))
	{
		cout << "User With [" << Username << "] is Not Exists, Please Enter Right Username : ";
		cin >> Username;
	}
	vector<stUserData> Users_Data = LoadUsersDataFromFile(UsersFileName);

	for (int i = 0; i < Users_Data.size(); i++)
	{
		if (Users_Data[i].Username == Username)
		{
			char DeleteUser;
			PrintUserCard(Users_Data[i]);
			cout << "\nAre You Sure You Want to Delete this User (Y/N) ? : ";
			cin >> DeleteUser;

			if (toupper(DeleteUser) == 'Y')
			{
				Users_Data.erase(Users_Data.begin() + i);
				cout << "\nUser Deleted Successfully" << endl;
			}
			break;
		}
	}
	AddUsersToFile(Users_Data);
}

void _UpdateClient()
{
	string AccountNumber;
	cout << "Enter Account Number : ";
	cin >> AccountNumber;
	while (!(isExistingAccount(ClientsFileName, AccountNumber)))
	{
		cout << "Client With [" << AccountNumber << "] is Not Exists, Please Enter Right Account : ";
		cin >> AccountNumber;
	}
	vector<stClientData> vClients_Data = LoadClientsDataFromFile(ClientsFileName);

	for (int i = 0; i < vClients_Data.size(); i++)
	{
		if (vClients_Data[i].AccountNumber == AccountNumber)
		{
			char UpdateAcc;
			PrintClientCard(vClients_Data[i]);
			cout << "\nAre You Sure You Want to Update this Account (Y/N) ? : ";
			cin >> UpdateAcc;

			if (toupper(UpdateAcc) == 'Y')
			{
				cout << "Enter Pin Code : ";
				cin >> vClients_Data[i].PinCode;

				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Enter Name : ";
				getline(cin, vClients_Data[i].Name);

				cout << "Enter Phone : ";
				cin >> vClients_Data[i].Phone;

				cout << "Enter Account Balance : ";
				cin >> vClients_Data[i].AccountBalance;
				cout << "\nClient Updated Successfully" << endl;
			}
			break;
		}
	}
	AddClientsToFile(vClients_Data);
}

void _UpdateUser()
{
	string Username;
	cout << "Enter Username : ";
	cin >> Username;
	while (!(isExistingUser(UsersFileName, Username)))
	{
		cout << "User With [" << Username << "] is Not Exists, Please Enter Right Username : ";
		cin >> Username;
	}
	vector<stUserData> vUsers_Data = LoadUsersDataFromFile(UsersFileName);

	for (int i = 0; i < vUsers_Data.size(); i++)
	{
		if (vUsers_Data[i].Username == Username)
		{
			char UpdateUser;
			PrintUserCard(vUsers_Data[i]);
			cout << "\nAre You Sure You Want to Update this User (Y/N) ? : ";
			cin >> UpdateUser;

			if (toupper(UpdateUser) == 'Y')
			{
				cout << "Enter Password : ";
				cin >> vUsers_Data[i].Password;

				vUsers_Data[i].Permissions = ReadUserPermissions();

				cout << "\nUser Updated Successfully" << endl;
			}
			break;
		}
	}
	AddUsersToFile(vUsers_Data);
}

void _FindClient()
{
	string AccountNumber;
	cout << "Enter Account Number : ";
	cin >> AccountNumber;
	while (!(isExistingAccount(ClientsFileName, AccountNumber)))
	{
		cout << "Client With [" << AccountNumber << "] is Not Exists, Please Enter Right Account : ";
		cin >> AccountNumber;
	}
	vector<stClientData> Clients_Data = LoadClientsDataFromFile(ClientsFileName);

	for (int i = 0; i < Clients_Data.size(); i++)
	{
		if (Clients_Data[i].AccountNumber == AccountNumber)
		{
			PrintClientCard(Clients_Data[i]);
			break;
		}
	}
}

void _FindUser()
{
	string Username;
	cout << "Enter Username : ";
	cin >> Username;
	while (!(isExistingUser(UsersFileName, Username)))
	{
		cout << "User With [" << Username << "] is Not Exists, Please Enter Right Username : ";
		cin >> Username;
	}
	vector<stUserData> Users_Data = LoadUsersDataFromFile(UsersFileName);

	for (int i = 0; i < Users_Data.size(); i++)
	{
		if (Users_Data[i].Username == Username)
		{
			PrintUserCard(Users_Data[i]);
			break;
		}
	}
}

void _Deposit()
{
	string AccountNumber;
	cout << "Enter Account Number : ";
	cin >> AccountNumber;
	while (!(isExistingAccount(ClientsFileName, AccountNumber)))
	{
		cout << "Client With [" << AccountNumber << "] is Not Exists, Please Enter Right Account : ";
		cin >> AccountNumber;
	}
	vector<stClientData> Clients_Data = LoadClientsDataFromFile(ClientsFileName);

	for (int i = 0; i < Clients_Data.size(); i++)
	{
		if (Clients_Data[i].AccountNumber == AccountNumber)
		{
			int Deposit;
			char ConfirmDeposit;
			PrintClientCard(Clients_Data[i]);

			cout << "\nEnter Deposit Amount : ";
			cin >> Deposit;

			cout << "\nAre You Sure You Want to Deposit Amount " << Deposit << " to Account [" << AccountNumber << "] (Y/N) ? ";
			cin >> ConfirmDeposit;

			if (toupper(ConfirmDeposit) == 'Y')
			{
				Clients_Data[i].AccountBalance += Deposit;
				cout << "\nDeposit Done Successfully, The New Balance is " << Clients_Data[i].AccountBalance;
			}
			break;
		}
	}
	AddClientsToFile(Clients_Data);
}

void _Withdraw()
{
	string AccountNumber;
	cout << "Enter Account Number : ";
	cin >> AccountNumber;
	while (!(isExistingAccount(ClientsFileName, AccountNumber)))
	{
		cout << "Client With [" << AccountNumber << "] is Not Exists, Please Enter Right Account : ";
		cin >> AccountNumber;
	}
	vector<stClientData> Clients_Data = LoadClientsDataFromFile(ClientsFileName);

	for (int i = 0; i < Clients_Data.size(); i++)
	{
		if (Clients_Data[i].AccountNumber == AccountNumber)
		{
			int Withdraw;
			char ConfirmWithdraw;
			PrintClientCard(Clients_Data[i]);

			cout << "\nEnter Withdraw Amount : ";
			cin >> Withdraw;

			while (Withdraw > Clients_Data[i].AccountBalance)
			{
				cout << "\nAmount Exceeds the Balance, You Can Withdraw Up to " << Clients_Data[i].AccountBalance << endl;
				cout << "\nPlease Enter Withdraw Amount  : ";
				cin >> Withdraw;
			}

			cout << "\nAre You Sure You Want to Withdraw Amount " << Withdraw << " from Account [" << AccountNumber << "] (Y/N) ? ";
			cin >> ConfirmWithdraw;

			if (toupper(ConfirmWithdraw) == 'Y')
			{
				Clients_Data[i].AccountBalance -= Withdraw;
				cout << "\nWithdraw Done Successfully, The New Balance is " << Clients_Data[i].AccountBalance;
			}
			break;
		}
	}
	AddClientsToFile(Clients_Data);
}

void ShowMainMenuScreen()
{
	system("cls");
	cout << "=========================================" << endl;
	cout << "\t\t" << "Main Menu" << "\t\t" << endl;
	cout << "=========================================" << endl;
	cout << "\t" << "(1) Show Clients List" << endl;
	cout << "\t" << "(2) Add New Client" << endl;
	cout << "\t" << "(3) Delete Client" << endl;
	cout << "\t" << "(4) Update Client Data" << endl;
	cout << "\t" << "(5) Find Client" << endl;
	cout << "\t" << "(6) Transaction Menu" << endl;
	cout << "\t" << "(7) Manage Users" << endl;
	cout << "\t" << "(8) Logout" << endl;
	cout << "=========================================" << endl;
	PerformProcess(ReadProcess());
}

void ShowClientsListScreen()
{
	if (!CheckUserAccess(enUserPermissions::pShowClientsList))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	vector <stClientData> vClients_Data = LoadClientsDataFromFile(ClientsFileName);
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;
	cout << "\t\t\t\t" << "Clients List (" << vClients_Data.size() << ") Client(s)" << endl;
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;
	cout << "|  " << left << setw(14) << "Account Number" << "  |  ";
	cout << left << setw(8) << "Pin Code" << "  |  ";
	cout << left << setw(18) << "Account Owner Name" << "  |  ";
	cout << left << setw(18) << "Owner Phone Number" << "  |  ";
	cout << left << setw(10) << "Account Balance" << endl;
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;

	//Ranged Loop 
	for (const stClientData& Client : vClients_Data)
	{
		cout << "|  " << left << setw(14) << Client.AccountNumber << "  |  ";
		cout << left << setw(8) << Client.PinCode << "  |  ";
		cout << left << setw(18) << Client.Name << "  |  ";
		cout << left << setw(18) << Client.Phone << "  |  ";
		cout << left << setw(10) << Client.AccountBalance << endl;
	}
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;
	GoBackToMainMenu();
}

void ShowUsersListScreen()
{
	system("cls");
	vector <stUserData> vUsers_Data = LoadUsersDataFromFile(UsersFileName);
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;
	cout << "\t\t\t\t" << "Users List (" << vUsers_Data.size() << ") User(s)" << endl;
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;
	cout << "|  " << left << setw(14) << "Username" << "  |  ";
	cout << left << setw(8) << "Password" << "  |  ";
	cout << left << setw(10) << "Premissions" << endl;
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;

	//Ranged Loop 
	for (const stUserData& User : vUsers_Data)
	{
		cout << "|  " << left << setw(14) << User.Username << "  |  ";
		cout << left << setw(8) << User.Password << "  |  ";
		cout << left << setw(10) << User.Permissions << endl;
	}
	cout << "\n-------------------------------------------------------------------------------------------------\n" << endl;
	GoBackToManageUsersMenu();
}

void AddNewClientScreen()
{
	if (!CheckUserAccess(enUserPermissions::pAddNewClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Add New Clients Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_AddNewClients();
	GoBackToMainMenu();
}

void AddNewUserScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Add New Users Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_AddNewUsers();
	GoBackToManageUsersMenu();
}

void DeleteClientScreen()
{
	if (!CheckUserAccess(enUserPermissions::pDeleteClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Delete Client Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_DeleteClient();
	GoBackToMainMenu();
}

void DeleteUserScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Delete User Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_DeleteUser();
	GoBackToManageUsersMenu();
}

void UpdateClientDataScreen()
{
	if (!CheckUserAccess(enUserPermissions::pUpdateClientData))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Update Client Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_UpdateClient();
	GoBackToMainMenu();
}

void UpdateUserDataScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Update User Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_UpdateUser();
	GoBackToManageUsersMenu();
}

void FindClientScreen()
{
	if (!CheckUserAccess(enUserPermissions::pFindClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Find Client Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_FindClient();
	GoBackToMainMenu();
}

void FindUserScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Find User Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_FindUser();
	GoBackToManageUsersMenu();
}

void ShowTransactionMenuScreen()
{
	if (!CheckUserAccess(enUserPermissions::pTransactionMenu))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "==================================================" << endl;
	cout << "\t\t" << "Transaction Menu" << "\t\t" << endl;
	cout << "==================================================" << endl;
	cout << "\t" << "(1) Deposit" << endl;
	cout << "\t" << "(2) Withdraw" << endl;
	cout << "\t" << "(3) Main Menu" << endl;
	cout << "==================================================" << endl;
	PerformTransaction(ReadTransaction());
}

void ShowManageUsersMenuScreen()
{
	if (!CheckUserAccess(enUserPermissions::pManageUsers))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "==================================================" << endl;
	cout << "\t\t" << "Manage Users Menu" << "\t\t" << endl;
	cout << "==================================================" << endl;
	cout << "\t" << "(1) Show Users List" << endl;
	cout << "\t" << "(2) Add New User" << endl;
	cout << "\t" << "(3) Delete User" << endl;
	cout << "\t" << "(4) Update User" << endl;
	cout << "\t" << "(5) Find User" << endl;
	cout << "\t" << "(6) Main Menu" << endl;
	cout << "==================================================" << endl;
	PerformManageUserProcess(ReadManageUserProcess());
}

void DepositScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Deposit Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_Deposit();
	GoBackToTransactionMenu();
}

void WithdrawScreen()
{
	system("cls");
	cout << "\n---------------------------------------\n" << endl;
	cout << "\t" << "Withdraw Screen\t" << endl;
	cout << "\n---------------------------------------\n" << endl;
	_Withdraw();
	GoBackToTransactionMenu();
}

enProcess ReadProcess()
{
	short Process = ReadNumberInRange("Choose What Do You Want to Do [1..8] ? ", 1, 8);
	return (enProcess)Process;
}

enTransaction ReadTransaction()
{
	short Transaction = ReadNumberInRange("Choose What Do You Want to Do [1..3] ? ", 1, 3);
	return (enTransaction)Transaction;
}

enManageUsers ReadManageUserProcess()
{
	short ManageUserProcess = ReadNumberInRange("Choose What Do You Want to Do [1..6] ? ", 1, 6);
	return (enManageUsers)ManageUserProcess;
}

void PerformProcess(enProcess Procces)
{
	switch (Procces)
	{
	case enProcess::ShowClientsList:
		ShowClientsListScreen();
		break;
	case enProcess::AddNewClient:
		AddNewClientScreen();
		break;
	case enProcess::DeleteClient:
		DeleteClientScreen();
		break;
	case enProcess::UpdateClientData:
		UpdateClientDataScreen();
		break;
	case enProcess::FindClient:
		FindClientScreen();
		break;
	case enProcess::TransactionMenu:
		ShowTransactionMenuScreen();
		break;
	case enProcess::ManageUsers:
		ShowManageUsersMenuScreen();
		break;
	case enProcess::Logout:
		LoginScreen();
		break;
	}
}

void PerformTransaction(enTransaction Transaction)
{
	switch (Transaction)
	{
	case enTransaction::Deposit:
		DepositScreen();
		break;
	case enTransaction::Withdraw:
		WithdrawScreen();
		break;
	case enTransaction::BackToMainMenuFromTransactionMenu:
		ShowMainMenuScreen();
		break;
	}
}

void PerformManageUserProcess(enManageUsers ManageUserProcess)
{
	switch (ManageUserProcess)
	{
	case enManageUsers::ShowUserList:
		ShowUsersListScreen();
		break;
	case enManageUsers::AddNewUser:
		AddNewUserScreen();
		break;
	case enManageUsers::DeleteUser:
		DeleteUserScreen();
		break;
	case enManageUsers::UpdateUserDate:
		UpdateUserDataScreen();
		break;
	case enManageUsers::FindUser:
		FindUserScreen();
		break;
	case enManageUsers::BackToMainMenuFromManageUsersMenu:
		ShowMainMenuScreen();
		break;
	}
}

void GoBackToMainMenu()
{
	cout << "\n\nPress any key to go back to Main Menu...";
	system("pause>0");
	ShowMainMenuScreen();
}

void GoBackToTransactionMenu()
{
	cout << "\n\nPress any key to go back to Transaction Menu...";
	system("pause>0");
	ShowTransactionMenuScreen();
}

void GoBackToManageUsersMenu()
{
	cout << "\n\nPress any key to go back to Manage Users Menu...";
	system("pause>0");
	ShowManageUsersMenuScreen();
}

bool isValidUser(stUserData& User)
{
	vector<stUserData> vUsers_Data = LoadUsersDataFromFile(UsersFileName);
	for (const stUserData& UserData : vUsers_Data)
	{
		if ((UserData.Username == User.Username) && (UserData.Password == User.Password))
		{
			User = UserData; //Note User is called by reference
			return true;
		}
	}
	return false;
}

stUserData IdentifyCurrentUser()
{
	stUserData CurrentUser;

	cout << "Enter Username : ";
	cin >> CurrentUser.Username;

	cout << "Enter Password : ";
	cin >> CurrentUser.Password;

	while (!isValidUser(CurrentUser))
	{
		cout << "\nInvalid Username Or Password!\n" << endl;

		cout << "Enter Username : ";
		cin >> CurrentUser.Username;

		cout << "Enter Password : ";
		cin >> CurrentUser.Password;
	}

	return CurrentUser;
}

void ShowAccessDeniedMessage()
{
	system("cls");
	cout << "------------------------------------" << endl;
	cout << "            Access Denied!          " << endl;
	cout << "You Don't Have Premissions to Do this" << endl;
	cout << "      Please Contact Your Admin     " << endl;
	cout << "------------------------------------" << endl;
	GoBackToMainMenu();
}

void LoginScreen()
{
	system("cls");
	cout << "------------------------------------" << endl;
	cout << "            Login Screen            " << endl;
	cout << "------------------------------------" << endl;
	CurrentUser = IdentifyCurrentUser();
	ShowMainMenuScreen();
}

int main()
{

	LoginScreen();

	return 0;
}