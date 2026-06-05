#include <iostream>
#include <fstream>
#include <string>
#include <iomanip> 
#include <vector>

using namespace std;

void PrintTransactionsScreen();

const string ClientsFileName = "Clients.txt";

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool  MarkForDelete = false;

};

enum enTransactionsMenueOptions
{
	Deposit = 1, Withdraw = 2, TotalBalances = 3, ToMainMenu = 4
};

void PrintMenuScreen() {

	cout << "===================================\n";
	cout << "===================================\n";
	cout << "         Main Menu Screen         \n";
	cout << "===================================\n";
	cout << "===================================\n";
	cout << "		[1] Show Client List.\n";
	cout << "		[2] Add new Client.\n";
	cout << "		[3] Delete Client.\n";
	cout << "		[4] Update Client.\n";
	cout << "		[5] Find Client.\n";
	cout << "		[6] Transactions.\n";
	cout << "		[7] Exit.\n";
	cout << "===================================\n";
	cout << "choose what do you want to do ? [ 1 to 7 ]? \n";

}

short ReadTransactionsMenueOption()
{
	cout << "Choose what do you want to do? [1 to 4]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}

void EndProgramScreen() {

	cout << "---------------------------------- - \n";
	cout << "		Program Ends :-)     \n";
	cout << "---------------------------------- - \n";
}

void PrintClientCard(const sClient & Client) {
	cout << "---------------------------------------------------\n";
	cout << " AccountNumber : " << Client.AccountNumber << endl;
	cout << " PinCode       : " << Client.PinCode << endl;
	cout << " Name          : " << Client.Name << endl;
	cout << " Phone         : " << Client.Phone << endl;
	cout << " Balance       : " << fixed << setprecision(2) << Client.AccountBalance << endl;
	cout << "---------------------------------------------------\n";
}

vector <string> SplitString(string S1, string delim)
{
	vector <string> WordsStorage;
	short pos = 0;
	string sWord;

	while ((pos = S1.find(delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos);
		if (sWord != "")
		{
			WordsStorage.push_back(sWord);
		}
		S1.erase(0, pos + delim.length());
	}

	if (S1 != "")
	{
		WordsStorage.push_back(S1);
	}
	return WordsStorage;
}

sClient ConvertLineToRecord(string S, string seperator = "#//#") {
	sClient Client;
	vector<string> vRecordList = SplitString(S, seperator);

	// التأكد أن السطر يحتوي على جميع الحقول (5 حقول) لتجنب خطأ الـ Vector
	if (vRecordList.size() >= 5) {
		Client.AccountNumber = vRecordList[0];
		Client.PinCode = vRecordList[1];
		Client.Name = vRecordList[2];
		Client.Phone = vRecordList[3];
		Client.AccountBalance = stod(vRecordList[4]);
	}
	return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;
}

vector <sClient> LoadClientsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line, "#//#");
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

bool FindClientByAccountNumber(string AccountNumber, sClient& Client)
{
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient>& vClients, sClient& Client)
{

	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

sClient ReadNewClient()
{
	sClient Client;
	cout << "Enter Account Number? ";
	// Usage of std::ws will extract all the whitespace character
	getline(cin >> ws, Client.AccountNumber);

	while (FindClientByAccountNumber(Client.AccountNumber, Client)) {
		cout << "client with " << Client.AccountNumber << " is already Exist, Enter another Acount Number ? ";
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}

void PrintClientRecordLine(sClient Client)
{
	cout << "| "
		<< left << setw(18) << Client.AccountNumber << " | "
		<< setw(10) << Client.PinCode << " | "
		<< setw(25) << Client.Name << " | "
		<< setw(15) << Client.Phone << " | "
		<< setw(10) << Client.AccountBalance
		<< endl;

}




void ReadClientsList() {     // CAN BE MORE EASER BY JUST USE VECTOR CONCEPT . 1. LOAD FROM FILE TO VECTOR 2.VECTOR.SIZE() 3.PRINT EACH ELEMENT OF THE VECTOR 
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	cout << "                 Clients list ( " << vClients.size() << ") Client (s).\n";
	cout << "____________________________________________________________________________________________________\n";
	cout << "| "
		<< left << setw(18) << "Account Number" << " | "
		<< setw(10) << "Pin Code" << " | "
		<< setw(25) << "Client Name" << " | "
		<< setw(15) << "Phone" << " | "
		<< setw(10) << "Balance"
		<< endl;	cout << "____________________________________________________________________________________________________\n";

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else

		for (sClient Client : vClients)
		{
			PrintClientRecordLine(Client);
			
		}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddClients()
{

	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";

	char AddMore = 'Y';
	do
	{
		/*system("cls");*/
		cout << "Adding New Client:\n\n";

		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');

}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients) {

	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

vector <sClient> SaveClientsDataToFile(string FileName, vector <sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite
	string DataLine;
	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveClientsDataToFile(ClientsFileName, vClients);
			//Refresh Clients
			vClients = LoadClientsDataFromFile(ClientsFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}

void DeleteClient()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want update this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveClientsDataToFile(ClientsFileName, vClients);
			cout << "\n\nClient Updated Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}

void UpdateClient() {

	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);
}

void FindClientByID()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";

	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, Client))
	{
		PrintClientCard(Client);
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber <<
			") is Not Found!";
	}
}

void	ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\t    Deposit Screen";
	cout << "\n-----------------------------------\n";

	sClient Client;
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	/////////////////////////////////////
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";

		AccountNumber = ReadClientAccountNumber();
	}
	cout << "the Following are the client details :\n ";
	PrintClientCard(Client);
    
	double DepositAmount = 0;
	cout << "Please Enter Deposit Amount ? ";
	cin >> DepositAmount;
	char Answer = 'n';
	cout << "\n\nAre you sure you want perform this transaction ? y/n ? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += DepositAmount;
				cout << "\n\nClient Updated Successfully. to become " << C.AccountBalance ;
				break;
			}
		}
		SaveClientsDataToFile(ClientsFileName, vClients);
		

	}
}

void	ShowWithdrawScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\t    Withdraw Screen";
	cout << "\n-----------------------------------\n";

	sClient Client;
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();


	/////////////////////////////////////

	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";

		AccountNumber = ReadClientAccountNumber();
	}
	cout << "the Following are the client details :\n ";
	PrintClientCard(Client);

	double WithdrawAmount = 0;

	cout << "\nPlease enter withdraw amount? ";
	cin >> WithdrawAmount;

	while (WithdrawAmount > Client.AccountBalance)
	{
		cout << "\nAmount exceeds the balance.\n";

		cout << "Please enter another amount? ";
		cin >> WithdrawAmount;
	}
	char Answer = 'n';
	cout << "\n\nAre you sure you want perform this transaction ? y/n ? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance -= WithdrawAmount;
				break;
			}
		}
		SaveClientsDataToFile(ClientsFileName, vClients);

		
	
	}
}

void PrintToTalBalancesScreen() {


	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	double TotalBalance = 0;
	cout << "                 Clients list ( " << vClients.size() << ") Client (s).\n";
	cout << "____________________________________________________________________________________________________\n";
	cout << "| "
		<< left << setw(18) << "Account Number" << " | "
		<< setw(10) << "Pin Code" << " | "
		<< setw(25) << "Client Name" << " | "
		<< setw(15) << "Phone" << " | "
		<< setw(10) << "Balance"
		<< endl;	cout << "____________________________________________________________________________________________________\n";

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else

		for (sClient Client : vClients)
		{
			PrintClientRecordLine(Client);
			TotalBalance += Client.AccountBalance;

		}
cout << "\n\n \t\t\tTotal Balance are : " << TotalBalance << "\n\n";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}

void PerfromTransactionsMenueOption(enTransactionsMenueOptions  TransactionsOption) {

	switch (TransactionsOption)
	{
	case enTransactionsMenueOptions::Deposit:
	{
		system("cls");
		ShowDepositScreen();
		system("pause");
		PrintTransactionsScreen();
		
		break;
	}
	case enTransactionsMenueOptions::Withdraw:
	{
		system("cls");
		ShowWithdrawScreen();
		system("pause");
		PrintTransactionsScreen();
		break;
	}
	case enTransactionsMenueOptions::TotalBalances:
	{
		system("cls");
		PrintToTalBalancesScreen();
		system("pause");
		PrintTransactionsScreen();
		break;
	}
	case enTransactionsMenueOptions::ToMainMenu:

	{    // MainMenu(); 
		return;



	}
	}

}

void PrintTransactionsScreen() {
	system("cls");
	cout << "===================================\n";
	cout << "        Transactions Menu Screen   \n";
	cout << "===================================\n";
	cout << "		[1] Deposit.\n";
	cout << "		[2] Withdraw.\n";
	cout << "		[3] TotalBalances.\n";
	cout << "		[4] MainMenu. \n";
	cout << "===================================\n";
	PerfromTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());

}

void MainMenu() {

	short choice;

	while (true)
	{
		system("cls");
		PrintMenuScreen();

		cin >> choice;

		system("cls");

		switch (choice) {

		case 1:
			ReadClientsList();
			system("pause");
			break;

		case 2:
			AddClients();
			system("pause");
			break;

		case 3:
			DeleteClient();
			system("pause");
			break;

		case 4:
			UpdateClient();
			system("pause");
			break;

		case 5:
			FindClientByID();
			system("pause");
			break;

		case 6:
			PrintTransactionsScreen();
			
			break;


		case 7:
			EndProgramScreen();
			system("pause");
			return; // خروج من Menu

		default:
			cout << "Invalid Choice!";
			system("pause");
		}
	}
}

int main() {

	MainMenu();

	return 0;
}