#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";

enum MainMenuOptions{
	eShowClientList =1,
	eAddNewClient=2,
	eDeleteClient=3,
	eUpdateClient=4, 
    eFindClient=5,
    eExit=6
};

void ShowMainMenu();

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

vector <string> SplitString(string s1, string delim)
{
	vector <string> vString;

	short pos = 0;
	string sword = "";

	while ((pos = s1.find(delim)) != std::string::npos)
	{
		sword = s1.substr(0, pos);
		if (sword != "")
		{
			vString.push_back(sword);
		}
		s1.erase(0, pos + delim.length());
	}
	if (s1 != "")
	{
		vString.push_back(s1);
	}
	return vString;
}

sClient ReadNewClient()
{
	sClient Client;
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);

	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance? ";
	cin >> Client.AccountBalance;

	return Client;
}

string ConvertRecordToLine(sClient Client, string Separator = "#//#")
{
	string word;

	word += Client.AccountNumber + Separator;
	word += Client.PinCode + Separator;
	word += Client.Name + Separator;
	word += Client.Phone + Separator;
	word += to_string(Client.AccountBalance);

	return word;
}

sClient ConvertDataToRecord(string Line, string Seprator = "#//#")
{
	sClient Client;

	vector <string> vString;
	vString = SplitString(Line, Seprator);

	Client.AccountNumber = vString[0];
	Client.PinCode = vString[1];
	Client.Name = vString[2];
	Client.Phone = vString[3];
	Client.AccountBalance = stod(vString[4]);

	return Client;
}

void AddDataLineToFile(string FailName, string DataLine)
{
	fstream MyFile;

	MyFile.open(FailName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << DataLine << endl;
		MyFile.close();
	}
}

vector <sClient> LoadClientsdataFromFile(string fileName)
{
	vector <sClient> vClient;

	fstream MyFile;

	MyFile.open(fileName, ios::in);

	sClient Client;
	string Line;


	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			Client = ConvertDataToRecord(Line);
			vClient.push_back(Client);

		}
		MyFile.close();
	}
	return vClient;

}


void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddClients()
{
	char AddMore = 'Y';
	do
	{
		system("cls");
		cout << "Adding New Clients:\n\n";
		AddNewClient();

		cout << "Clients Added Successfully,Do you want to more clients?(Y,N)";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}


void PrintCleintCard(sClient Client)
{
	cout << "\nthe folwing is the extarted client record:\n\n";

	cout << "Account Number : " << Client.AccountNumber << endl;
	cout << "Pin Code       : " << Client.PinCode << endl;
	cout << "Name           : " << Client.Name << endl;
	cout << "Phone          : " << Client.Phone << endl;
	cout << "AccountBalence : " << Client.AccountBalance << endl;
}

void PrintClientRecord(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientRecord(vector<sClient>vClient)
{
	cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ")Client(s).";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (sClient& Client : vClient)
	{
		PrintClientRecord(Client);
		cout << endl;

	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

bool FindClientbyAccountNumber(string AccountNumber, vector <sClient>vClient, sClient& Client)
{

	vClient = LoadClientsdataFromFile(ClientsFileName);

	for (sClient C : vClient)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}

	}
	return false;
}
bool MarkClientForDeleteByAccountNumber(string AccounNumber, vector <sClient>& vClient)
{
	for (sClient& c : vClient)
	{
		if (c.AccountNumber == AccounNumber)
		{
			c.MarkForDelete = true;
			return true;
		}
	}
	return false;

}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "\n\nEter PinCode: ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name: ";
	getline(cin, Client.Name);

	cout << "Enter Phone: ";
	getline(cin, Client.Phone);

	cout << "Enter Accoun Balance: ";
	cin >> Client.AccountBalance;

	return Client;

}



vector <sClient> SaveClientDataFromFile(string fileName, vector <sClient>vClient)
{
	fstream MyFile;
	MyFile.open(fileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient C : vClient)
		{

			if (C.MarkForDelete == false)
			{
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;

			}
		}
		MyFile.close();
	}
	return vClient;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientbyAccountNumber(AccountNumber, vClient, Client))
	{
		PrintCleintCard(Client);

		cout << "Are You sure you want delete this Client (Y|N) \n\n";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClient);
			SaveClientDataFromFile(ClientsFileName, vClient);

			vClient = LoadClientsdataFromFile(ClientsFileName);

			cout << "\n\nClient deleted successfully.";
			return true;

		}

	}
	else
	{
		cout << "\nClient With Account Number:(" << AccountNumber << ") is Not Found!";
		return false;
	}
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientbyAccountNumber(AccountNumber, vClient, Client))
	{
		PrintCleintCard(Client);

		cout << "Are You sure you want Update this Client (Y|N) \n\n";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{

			for (sClient& c : vClient)
			{
				if (c.AccountNumber == AccountNumber)
				{
					c = ChangeClientRecord(AccountNumber);
					break;
				}
			}


			SaveClientDataFromFile(ClientsFileName, vClient);



			cout << "\n\nClient update successfully.";
			return true;

		}

	}
	else
	{
		cout << "\nClient With Account Number:(" << AccountNumber << ") is Not Found!";
		return false;
	}
}


string ReadAccountNumber()
{
	string AccountNumber;
	cout << "please enter account number?  ";
	cin >> AccountNumber;

	return AccountNumber;
}

void ShowAllClientsScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tShow All Client Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient>vClient;
	vClient = LoadClientsdataFromFile(ClientsFileName);
	PrintAllClientRecord(vClient);
}

void ShowAddNewClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Client Screen";
	cout << "\n-----------------------------------\n";
	AddClients();
}

void ShowDeleteClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient>vClient = LoadClientsdataFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();

	DeleteClientByAccountNumber(AccountNumber, vClient);
}

void ShowUpdateClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate  Client Screen Info";
	cout << "\n-----------------------------------\n";

	vector <sClient>vClient = LoadClientsdataFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();

	UpdateClientByAccountNumber(AccountNumber, vClient);
}

void ShowFindClientScreen()
{

	cout << "\n-----------------------------------\n";
	cout << "\tfind Client Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient > vClient;
	sClient Client;
	string AccountNumber = ReadAccountNumber();

	if (FindClientbyAccountNumber(AccountNumber,vClient, Client))
	{
		PrintCleintCard(Client);
	}
	else
	{
		cout << "\nClient with Account Number(" << AccountNumber << ") Not Found!" << endl;
	}
}

void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram end";
	cout << "\n-----------------------------------\n";
}

void GoBackMainMenu()
{
	cout << "\n\nPress any key to go back toi main mens...";
	system("pause>0");
	ShowMainMenu();
}

MainMenuOptions ReadMainMenuOption()
{
	short Chose=0;
	do
	{
		cout << "Choose what do you want to do [1 to 6]? ";
		cin >> Chose;
	} while (Chose > 6 || Chose < 1);

	return MainMenuOptions(Chose);

}

void PerformMainMenuOption(MainMenuOptions eMainOption)
{
	switch (eMainOption)
	{
	case MainMenuOptions::eShowClientList:
	{
		system("cls");
		ShowAllClientsScreen();
		GoBackMainMenu();
		break;
	}
	case MainMenuOptions::eAddNewClient:
	{
		system("cls");
		ShowAddNewClientScreen();
		GoBackMainMenu();
		break;
	}
	case MainMenuOptions::eDeleteClient:
	{
		system("cls");
		ShowDeleteClientScreen();
		GoBackMainMenu();
		break;
	}
	case MainMenuOptions::eUpdateClient:
	{
		system("cls");
	    ShowUpdateClientScreen();
		GoBackMainMenu();
		break;
	}
	case MainMenuOptions::eFindClient:
	{
		system("cls");
		ShowFindClientScreen();
		GoBackMainMenu();
		break;
	}
	case MainMenuOptions::eExit:
		system("cls");
		ShowEndScreen();
		break;

	}

}

void ShowMainMenu()
{
	system("cls");
	cout << "===========================================\n";
	cout << "             Main Menu Screen\n\n";
	cout << "===========================================\n";
	cout << "        [1] Show Client List.\n";
	cout << "        [2] Add New Client.\n";
	cout << "        [3] Delete Clientt.\n";
	cout << "        [4] Update Client Info.\n";
	cout << "        [5] Find Client.\n";
	cout << "        [6] Exit.\n";
	cout << "===========================================\n\n";

	PerformMainMenuOption(ReadMainMenuOption());
}

int main()
{
	ShowMainMenu();
	system("pause>0");
	return 0;
}

