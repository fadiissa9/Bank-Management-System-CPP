#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <cctype>
#include <fstream>

using namespace std;

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

void ShowMainMenuScreen();
void ShowTransactionsScreen();
void ShowManageUsersScreen();
void PrintLoginScreen();
void Login();

struct stClient
{
	string AccountNumber;
	string PinCode;
	string UserName;
	string PhoneNumber;
	int AccountBalance;
	bool MarkToDelete = false;
};
struct stUsres
{
	string UserName;
	string Password;
	int permissions;
	bool Mark = false;
	bool ActiveAccount = false;
};
enum enPermission
{
	ShowClient = 1,
	AddClient = 2,
	DeleteClient = 4,
	UpdateClient = 8,
	FindClient = 16,
	Transaction = 32,
	MangeUsers = 64

};

stUsres CurrentUser;

string ReadUserName() {
	string UserName;
	cout << "Enter username? ";
	getline(cin >> ws, UserName);
	return UserName;
}

string ReadPassword() {
	string Password;
	cout << "Enter Password? ";
	getline(cin >> ws, Password);
	return Password;
}

stUsres Access(stUsres& UserData);

vector<string> SplitString(string s1, string delim) {

	vector<string> vString;
	short pos = 0;
	string word;

	while ((pos = s1.find(delim)) != std::string::npos) {

		word = s1.substr(0, pos);

		if (word != "") {

			vString.push_back(word);

		}
		s1.erase(0, pos + delim.length());
	}

	if (s1 != "") {
		vString.push_back(s1);
	}
	return vString;
}

string ConvertRecordToLine(stClient ClientData, string Delim = "/##/") {

	string stClientRecord = "";

	stClientRecord += ClientData.AccountNumber + Delim;
	stClientRecord += ClientData.PinCode + Delim;
	stClientRecord += ClientData.UserName + Delim;
	stClientRecord += ClientData.PhoneNumber + Delim;
	stClientRecord += to_string(ClientData.AccountBalance);

	return stClientRecord;
}

string ConvertRecordToLine(stUsres UserData, string Delim = "/##/") {

	string stUserRecord = "";

	stUserRecord += UserData.UserName + Delim;
	stUserRecord += UserData.Password + Delim;
	stUserRecord += to_string(UserData.permissions);

	return stUserRecord;
}

stClient ConvertLinetoRecord(string Line, string Delim = "/##/") {

	stClient Client;
	vector <string> vClientData;

	vClientData = SplitString(Line, Delim);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.UserName = vClientData[2];
	Client.PhoneNumber = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;
}

bool LoginByUserNameAndPassword(string UserName, string Password, vector <stUsres> vUsers, stUsres& User) {


	for (stUsres U : vUsers) {

		if ((U.UserName == UserName) && (U.Password == Password))
		{
			User = U;
			return true;
		}
	}

	return false;
}

stUsres ConvertUserLinetoRecord(string Line, string Delim = "/##/") {

	stUsres Users;
	vector <string> vUserData;

	vUserData = SplitString(Line, Delim);

	Users.UserName = vUserData[0];
	Users.Password = vUserData[1];
	Users.permissions = stod(vUserData[2]);

	return Users;
}

vector <stUsres> LoadUsersDataFromFile(string FileName) {

	vector <stUsres> vUsers;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//Read Mode;

	if (MyFile.is_open())
	{

		string Line;
		stUsres Users;
		
		while (getline(MyFile, Line)) {

			Users = ConvertUserLinetoRecord(Line);

			vUsers.push_back(Users);
		}


		MyFile.close();
	}
	return vUsers;
}

vector <stClient> LoadClieanDataFromFile(string FileName) {

	vector <stClient> vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//Read Mode;

	if (MyFile.is_open())
	{

		string Line;
		stClient Client;

		while (getline(MyFile, Line)) {

			Client = ConvertLinetoRecord(Line);

			vClient.push_back(Client);
		}


		MyFile.close();
	}
	return vClient;
}

void PrintClientData(stClient Client) {

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.UserName;
	cout << "| " << setw(12) << left << Client.PhoneNumber;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientData(vector <stClient> AllClieants) {



	cout << "\n\t\t\t\t\tClient List (" << AllClieants.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << setw(15) << left << "Account Number";
	cout << "| " << setw(10) << left << "Pin Code";
	cout << "| " << setw(40) << left << "Client Name";
	cout << "| " << setw(12) << left << "Phone Number";
	cout << "| " << setw(12) << left << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (stClient Client : AllClieants) {

		PrintClientData(Client);
		cout << endl;
	}

}

void ShowClientDataScreen() {
	vector <stClient> AllClieants;
	AllClieants = LoadClieanDataFromFile(ClientsFileName);

	PrintAllClientData(AllClieants);
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName) {

	vector<stClient>vClient;
	fstream Myfile;

	Myfile.open(FileName, ios::in);

	if (Myfile.is_open())
	{
		string Line;
		stClient Client;

		while (getline(Myfile, Line)) {
			Client = ConvertLinetoRecord(Line);

			if (Client.AccountNumber == AccountNumber)
			{
				Myfile.close();
				return true;
			}
			vClient.push_back(Client);
		}
		Myfile.close();
	}

	return false;
}

bool UserExistsByUsername(string UserName, string FileName) {

	vector<stUsres>vUser;
	fstream Myfile;

	Myfile.open(FileName, ios::in);

	if (Myfile.is_open())
	{
		string Line;
		stUsres User;

		while (getline(Myfile, Line)) {
			User = ConvertUserLinetoRecord(Line);

			if (User.UserName == UserName)
			{
				Myfile.close();
				return true;
			}
			vUser.push_back(User);
		}
		Myfile.close();
	}

	return false;
}

stClient ReadNewClient() {

	stClient Data;

	cout << "Enter Account Number? ";
	getline(cin >> ws, Data.AccountNumber);

	while (ClientExistsByAccountNumber(Data.AccountNumber, ClientsFileName)) {
		cout << "\nClient with [" << Data.AccountNumber << "] already exists, Enter another Account Number ? \n";

		getline(cin >> ws, Data.AccountNumber);
	}

	cout << "Enter Pin Cod? ";
	getline(cin, Data.PinCode);

	cout << "Enter Name? ";
	getline(cin, Data.UserName);

	cout << "Enter Phone? ";
	getline(cin, Data.PhoneNumber);

	cout << "Enter Account Balance? ";
	cin >> Data.AccountBalance;

	return Data;

}

void AddDataLineToFile(string FileName, string ClientData) {

	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << ClientData << endl;

		MyFile.close();
	}

}

void PrintClientCard(stClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code : " << Client.PinCode;
	cout << "\nName : " << Client.UserName;
	cout << "\nPhone : " << Client.PhoneNumber;
	cout << "\nAccount Balance: " << Client.AccountBalance;
}

void PrintUserCard(stUsres User)
{
	cout << "\nThe following are the client details:\n";
	cout << "\nUsername: " << User.UserName;
	cout << "\nPPassword: " << User.Password;
	cout << "\nPermissions: " << User.permissions;
}

bool FindClietByAccountNumber(string AccountNumber, vector <stClient> vClients, stClient& Client) {


	for (stClient C : vClients) {

		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}

	return false;
}

bool FindUserByUserName(string UserName, vector <stUsres> vUsers, stUsres& User) {


	for (stUsres C : vUsers) {

		if (C.UserName == UserName)
		{
			User = C;
			return true;
		}
	}

	return false;
}

stClient ChangeClientRecord(string AccountNumber) {

	stClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "Enter Pin Code ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name ";
	getline(cin, Client.UserName);
	cout << "Enter Phone Number ";
	getline(cin, Client.PhoneNumber);
	cout << "Enter Account Balance ";
	cin >> Client.AccountBalance;

	return Client;
}

stUsres ChangeUserRecord(string UserName) {

	stUsres User;
	User.UserName = UserName;
	cout << "Enter Password ";
	getline(cin >> ws, User.Password);
	User.permissions = 0;
	Access(User);

	return User;
}

bool MarkClientForDeletFromFile(string AccountNumber, vector <stClient>& vClients) {



	for (stClient& C : vClients) {

		if (C.AccountNumber == AccountNumber)
		{
			C.MarkToDelete = true;
			return true;
		}

	}
	return false;
}

bool MarkUserForDeletFromFile(string UserName, vector <stUsres>& vUser) {



	for (stUsres& C : vUser) {

		if (C.UserName == UserName)
		{
			C.Mark = true;
			return true;
		}

	}
	return false;
}

vector <stClient> SaveCleintsDataToFile(string FileName, vector <stClient>vClient) {

	fstream MyFile;
	MyFile.open(ClientsFileName, ios::out);

	string Line;

	if (MyFile.is_open())
	{
		for (stClient C : vClient) {

			if (C.MarkToDelete == false)
			{
				Line = ConvertRecordToLine(C);
				MyFile << Line << endl;
			}

		}

		MyFile.close();
	}
	return vClient;

}

vector <stUsres> SaveUsersDataToFile(string FileName, vector <stUsres>vUsers) {

	fstream MyFile;
	MyFile.open(UsersFileName, ios::out);

	string Line;

	if (MyFile.is_open())
	{
		for (stUsres C : vUsers) {

			if (C.Mark == false)
			{
				Line = ConvertRecordToLine(C);
				MyFile << Line << endl;
			}

		}

		MyFile.close();
	}
	return vUsers;

}

bool UpdataClientByAccountNumber(string AccountNumber, vector <stClient>& vClients) {

	stClient Client;
	char Answer = 'n';

	if (FindClietByAccountNumber(AccountNumber, vClients, Client))
	{

		PrintClientCard(Client);

		cout << "\n\nAre you sure you want Update this client? y/n ? ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{

			for (stClient& C : vClients) {

				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}

			SaveCleintsDataToFile(ClientsFileName, vClients);

			cout << "\n\nClient Update Successfully.";
			return true;
		}
	}

	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

bool UpdataUserByUserName(string UserName, vector <stUsres>& vUsers) {

	stUsres User;
	char Answer = 'n';

	if (FindUserByUserName(UserName, vUsers, User))
	{

		PrintUserCard(User);

		cout << "\n\nAre you sure you want Update this User? y/n ? ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{

			for (stUsres& C : vUsers) {

				if (C.UserName == UserName)
				{
					C = ChangeUserRecord(UserName);
					break;
				}
			}

			SaveUsersDataToFile(UsersFileName, vUsers);

			cout << "\n\nClient Update Successfully.";
			return true;
		}
	}

	else
	{
		cout << "\nClient with Account Number (" << UserName << ") is Not Found!";
		return false;
	}
}


bool DeleteClientByAccountNumber(string AccountNumber, vector <stClient>& vClients) {

	stClient Client;
	char Answer = 'n';

	if (FindClietByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			MarkClientForDeletFromFile(AccountNumber, vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);

			vClients = LoadClieanDataFromFile(ClientsFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}

	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

bool DeleteUserByUserName(string UserName, vector <stUsres>& vUsers) {

	stUsres User;
	char Answer = 'n';
	
	if (FindUserByUserName(UserName, vUsers, User))
	{
		PrintUserCard(User);
		cout << "\n\nAre you sure you want delete this User? y/n ? ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			MarkUserForDeletFromFile(UserName, vUsers);
			SaveUsersDataToFile(UsersFileName, vUsers);

			vUsers = LoadUsersDataFromFile(UsersFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}

	else
	{
		cout << "\nClient with Account Number (" << UserName << ") is Not Found!";
		return false;
	}
}

string ReadAccountNumber() {

	string AccountNumber = "";
	cout << "Please Enter Account Number? ";
	cin >> AccountNumber;

	return AccountNumber;
}

void ShowDeleteClientScreen() {

	cout << "\n----------------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n----------------------------------------\n";

	vector <stClient> vClients = LoadClieanDataFromFile(ClientsFileName);

	string AccountNumber = ReadAccountNumber();

	DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen() {

	cout << "\n----------------------------------------\n";
	cout << "\Updata Client Screen";
	cout << "\n----------------------------------------\n";

	vector <stClient> vClients = LoadClieanDataFromFile(ClientsFileName);

	string AccountNumber = ReadAccountNumber();

	UpdataClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateUserScreen() {

	cout << "\n----------------------------------------\n";
	cout << "\Updata Client User";
	cout << "\n----------------------------------------\n";

	vector <stUsres> vUsers = LoadUsersDataFromFile(UsersFileName);

	string UserName = ReadUserName();

	UpdataUserByUserName(UserName, vUsers);
}

void AddNewClient() {

	stClient ClientData;
	ClientData = ReadNewClient();

	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(ClientData));
}

void ShowAddClientScreen() {

	char AddMore = 'y';

	do
	{
		system("cls");
		cout << "\n--------------------------------------\n";
		cout << "\t Add Client Screen";
		cout << "\n--------------------------------------\n";

		cout << "Adding New Client:\n\n";
		AddNewClient();

		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
		cin >> AddMore;
	} while (tolower(AddMore) == 'y');
}

void ShowFindClientScreen() {

	cout << "\n----------------------------------------\n";
	cout << "\Find Client Screen";
	cout << "\n----------------------------------------\n";

	stClient Client;
	vector<stClient> stClient = LoadClieanDataFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();

	if (FindClietByAccountNumber(AccountNumber, stClient, Client))
	{
		PrintClientCard(Client);
	}
	else {
		cout << AccountNumber << " is not Found";
	}


}

enum enMainMenueOptions
{
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eTransactions = 6, eManageUsers = 7 ,eExit = 8
};

enum enTransactionsOptions
{
	eDeposit = 1, eWithDraw = 2, eTotalBalance = 3, MainMenu = 4
};

enum enManageUsersOptins {
	ListUser = 1,
	AddNewUser = 2,
	DeleteUser = 3,
	UpdateUser = 4,
	FindUser = 5,
	ManinMenu = 6
};

void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenuScreen();
}

void GoBackToTransactionsMenue()
{
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	ShowTransactionsScreen();
}

void GoBackToMangeuserMenue()
{
	cout << "\n\nPress any key to go back to Manage User Menue...";
	system("pause>0");
	ShowManageUsersScreen();
}

void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}

short ReadMainMenuOptions() {


	short Choice = 0;
	cin >> Choice;
	return Choice;
}


//Transactin Start-----------
bool DepositBalanceToClientByAccountNumber(string AccountNumber, int Amount, vector<stClient>& vClient) {

	char y_n = 'y';
	cout << "Are you sure you want perfrom this transcation ? y/n ? ";
	cin >> y_n;

	if (y_n == 'y' || y_n == 'Y')
	{
		for (stClient& C : vClient) {

			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveCleintsDataToFile(ClientsFileName, vClient);
				cout << "Done. Successfully new balance is : " << C.AccountBalance;
				return true;
			}
		}
	}
	return false;
}

void ShowDepositClientScreen() {

	string AccountNumber = ReadAccountNumber();
	vector <stClient> vClient = LoadClieanDataFromFile(ClientsFileName);
	stClient Client;

	while (!FindClietByAccountNumber(AccountNumber, vClient, Client)) {
		cout << "\nClient with [" << AccountNumber << "] << does not exist.\n";
		AccountNumber = ReadAccountNumber();
	}


	cout << "---------------------";
	PrintClientCard(Client);
	cout << "\n---------------------\n";

	int Amount = 0;
	cout << "Please enter deposit amount ? ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClient);
}

void WithdrawClient() {

	string AccountNumber = ReadAccountNumber();
	vector <stClient> vClient = LoadClieanDataFromFile(ClientsFileName);
	stClient Client;

	while (!FindClietByAccountNumber(AccountNumber, vClient, Client)) {
		cout << "\nClient with [" << AccountNumber << "] << does not exist.\n";
		AccountNumber = ReadAccountNumber();
	}

	cout << "---------------------";
	PrintClientCard(Client);
	cout << "\n---------------------\n";


	int Amount = 0;
	cout << "Please enter withdraw amount ? ";
	cin >> Amount;
	while (Amount > Client.AccountBalance) {
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter another amount? ";
		cin >> Amount;
	}

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClient);

}

void PrintClientBalance(stClient Client) {

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.UserName;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintClientBalance(vector <stClient> AllClieants) {

	cout << "\n\t\t\t\t\tClient List (" << AllClieants.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << setw(15) << left << "Account Number";
	cout << "| " << setw(40) << left << "Client Name";
	cout << "| " << setw(12) << left << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	int TotalBalances = 0;
	if (AllClieants.size() == 0) {
		cout << "\t\t\t\tNo Clients Available In the System!";
	}
	else {
		for (stClient Client : AllClieants) {

			PrintClientBalance(Client);
			TotalBalances += Client.AccountBalance;
			cout << endl;
		}
	}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "\t\t\t\t\t Total Balances = " << TotalBalances;

}

void ShowTotalBalance() {

	vector <stClient> vClient;
	vClient = LoadClieanDataFromFile(ClientsFileName);

	PrintClientBalance(vClient);

}

//Transactin Endl-----------

//===================================
//===================================

//Manage User Start-----------

void PrintUserData(stUsres User) {

	cout << "| " << setw(15) << left << User.UserName;
	cout << "| " << setw(40) << left << User.Password;
	cout << "| " << setw(12) << left << User.permissions;
 }
void PrintUsersList(vector<stUsres> AllUsers) {

	cout << "\n\t\t\t\t\tClient List (" << AllUsers.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << setw(15) << left << "User Name";
	cout << "| " << setw(40) << left << "Password";
	cout << "| " << setw(12) << left << "Permissions";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (AllUsers.size() == 0 )
	{
		cout << "\t\t\t\tNo Users Available In the System!";
	}
	else {
		for (stUsres U : AllUsers) {
			PrintUserData(U);
			cout << endl;
		}
	}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}
void ShowListUserScreen() {

	vector<stUsres>stUsers;
	stUsers = LoadUsersDataFromFile(UsersFileName);
	PrintUsersList(stUsers);
}

stUsres Access(stUsres &UserData) {
	char Access = 'Y';
	cout << "Do you want to give full access? y/n ";
	cin >> Access;
	if (toupper(Access) == 'Y')
	{
		UserData.permissions = -1;
	}
	else
	{
		cout << "\nDo you want to give access to :\n";
		cout << "\nShow Client List? y/n ";
		cin >> Access;
		if (toupper(Access) == 'Y')
		{
			UserData.permissions = UserData.permissions | enPermission::ShowClient;
		}

		cout << "\nAdd New Client? y/n ";
		cin >> Access;
		if (toupper(Access) == 'Y')
		{
			UserData.permissions = UserData.permissions | enPermission::AddClient;
		}

		cout << "\nDelet Client? y/n ";
		cin >> Access;
		if (toupper(Access) == 'Y')
		{
			UserData.permissions = UserData.permissions | enPermission::DeleteClient;
		}

		cout << "\nFind Client? y/n ";
		cin >> Access;
		if (toupper(Access) == 'Y')
		{
			UserData.permissions = UserData.permissions | enPermission::FindClient;
		}

		cout << "\nTransaction? y/n ";
		cin >> Access;
		if (toupper(Access) == 'Y')
		{
			UserData.permissions = UserData.permissions | enPermission::Transaction;
		}

		cout << "\nMange Users? y/n ";
		cin >> Access;
		if (toupper(Access) == 'Y')
		{
			UserData.permissions = UserData.permissions | enPermission::MangeUsers;
		}

	}
	return UserData;
}

stUsres ReadNewUser() {

	stUsres UserData;
	UserData.permissions = 0;

	cout << "Enter User Name? ";
	getline(cin >> ws, UserData.UserName);

	while (UserExistsByUsername(UserData.UserName, UsersFileName)) {
		cout << "\nUser with [" << UserData.UserName << "] already exists, Enter another Username ? ";
		getline(cin >> ws, UserData.UserName);
	}

	cout << "Enter Password? ";
	getline(cin, UserData.Password);

	UserData = Access(UserData);


	return UserData;

}

void AddUser() {

	stUsres UserDate;
	UserDate = ReadNewUser();

	AddDataLineToFile(UsersFileName, ConvertRecordToLine(UserDate));
}

void ShowAddUsersScreen() {

	char AddMore = 'y';

	do
	{
		system("cls");
		cout << "\n--------------------------------------\n";
		cout << "\t Add New User Screen";
		cout << "\n--------------------------------------\n";

		cout << "Adding New User:\n\n";
		AddUser();

		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
		cin >> AddMore;
	} while (tolower(AddMore) == 'y');
}

void ShowDeleteUsersScreen() {

	cout << "\n----------------------------------------\n";
	cout << "\tDelete User Screen";
	cout << "\n----------------------------------------\n";

	vector <stUsres> vUsers = LoadUsersDataFromFile(UsersFileName);

	string Username = ReadUserName();
	if (Username == "Admin")
	{
		cout << "\nYou cannot Delete This User.";
	}
	else{
	
		DeleteUserByUserName(Username, vUsers);
	}
}

void ShowFindUserScreen() {

	cout << "\n----------------------------------------\n";
	cout << "\tFind User Screen";
	cout << "\n----------------------------------------\n";

	stUsres User;
	vector<stUsres> stUser = LoadUsersDataFromFile(UsersFileName);
	string Username = ReadUserName();

	if (FindUserByUserName(Username, stUser, User))
	{
		PrintUserCard(User);
	}
	else {
		cout << Username << " is not Found";
	}


}


//Manage User End------------

bool CheckAccessPermission(enPermission Permission) {
	
	if (CurrentUser.permissions == -1)
		return true;

	return (CurrentUser.permissions & Permission) != 0;
}

void ShowAccessDeniedMessage() {
	system("cls");
	cout << "\n--------------------------------------------------\n";
	cout << "Access Denied, \n You dont have Permission To Do this,\n Please Contect Your Admin.";
	cout << "\n--------------------------------------------------\n";
}


void PerfromManageUserOption(enManageUsersOptins ManageUsersOptions) {

	switch (ManageUsersOptions) {

	case enManageUsersOptins::ListUser:
	{
		system("cls");
		ShowListUserScreen();
		GoBackToMangeuserMenue();
	}
	case enManageUsersOptins::AddNewUser:
	{
		system("cls");
		ShowAddUsersScreen();
		GoBackToMangeuserMenue();
	}
	case enManageUsersOptins::DeleteUser:
	{
		system("cls");
		ShowDeleteUsersScreen();
		GoBackToMangeuserMenue();
	}
	case enManageUsersOptins::UpdateUser:
	{
		system("cls");
		ShowUpdateUserScreen();
		GoBackToMangeuserMenue();
	}
	case enManageUsersOptins::FindUser:
	{
		system("cls");
		ShowFindUserScreen();
		GoBackToMangeuserMenue();

	}
	case enManageUsersOptins::ManinMenu:
	{
		system("cls");
		ShowMainMenuScreen();
	}

	}
}

void TransactionsMenuOptions(enTransactionsOptions TransactionsOptions) {

	switch (TransactionsOptions)
	{

	case enTransactionsOptions::eDeposit:
	{
		system("cls");
		ShowDepositClientScreen();
		GoBackToTransactionsMenue();

	}
	case enTransactionsOptions::eWithDraw:
	{
		system("cls");
		WithdrawClient();
		GoBackToTransactionsMenue();

	}
	case enTransactionsOptions::eTotalBalance:
	{
		system("cls");
		ShowTotalBalance();
		GoBackToTransactionsMenue();

	}
	case enTransactionsOptions::MainMenu:
	{
		system("cls");
		ShowMainMenuScreen();

	}


	}

}

void PerfromMainMenuOption(enMainMenueOptions MainMenueOptions) {


	switch (MainMenueOptions)
	{
	case enMainMenueOptions::eListClients:
	{
		if (!CheckAccessPermission(enPermission::ShowClient))
		{
			ShowAccessDeniedMessage();
			GoBackToMainMenue();
		}

		system("cls");
		ShowClientDataScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eAddNewClient:
	{
		if (!CheckAccessPermission(enPermission::AddClient))
		{
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenue();
		}

		system("cls");
		ShowAddClientScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eDeleteClient:
	{
		if (!CheckAccessPermission(enPermission::DeleteClient))
		{
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenue();
		}

		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eUpdateClient:
	{
		if (!CheckAccessPermission(enPermission::UpdateClient))
		{
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenue();
		}

		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eFindClient:
	{
		if (!CheckAccessPermission(enPermission::FindClient))
		{
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenue();
		}

		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eTransactions:
	{
		if (!CheckAccessPermission(enPermission::Transaction))
		{
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenue();
		}

		system("cls");
		ShowTransactionsScreen();
		break;
	}
	case enMainMenueOptions::eManageUsers:
	{
		if (!CheckAccessPermission(enPermission::MangeUsers))
		{
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenue();
		}

		system("cls");
		ShowManageUsersScreen();
		break;
	}
	case enMainMenueOptions::eExit:
	{
		system("cls");
		Login();
		exit(0);
		break;
	}

	}
}

void ShowManageUsersScreen() {
	system("cls");
	cout << "=============================================\n";
	cout << "\t\tManage Users Menu Screen\n";
	cout << "=============================================\n";
	cout << "[1] List Users.\n";
	cout << "[2] Add New User.\n";
	cout << "[3] Delete User.\n";
	cout << "[4] Update User.\n";
	cout << "[5] Find User.\n";
	cout << "[6] Main Menu.\n";
	cout << "\n==========================================\n";
	cout << "Choose what do you want to do? [1 to 6]? ";
	PerfromManageUserOption((enManageUsersOptins)ReadMainMenuOptions());
}

void ShowTransactionsScreen() {

	system("cls");
	cout << "==========================================\n";
	cout << "\t\tTransactions Screen\n";
	cout << "==========================================\n";
	cout << "[1] Deposit.\n";
	cout << "[2] Withdraw.\n";
	cout << "[3] Total Balance.\n";
	cout << "[4] Main Menu.\n";
	cout << "\n==========================================\n";
	cout << "Choose what do you want to do? [1 to 4]? ";
	TransactionsMenuOptions((enTransactionsOptions)ReadMainMenuOptions());
}

void ShowMainMenuScreen() {
	system("cls");
	cout << "==========================================\n";
	cout << "\t\tMain Menu Screen\n";
	cout << "==========================================\n";
	cout << "[1] Show Client List.\n";
	cout << "[2] Add New Client.\n";
	cout << "[3] Delete Client.\n";
	cout << "[4] Updata Client Info.\n";
	cout << "[5] Find Client.\n";
	cout << "[6] Transactions.\n";
	cout << "[7] Manage Users.\n";
	cout << "[8] Logout.\n";
	cout << "\n==========================================\n";
	cout << "Choose what do you want to do? [1 to 8]? ";
	PerfromMainMenuOption((enMainMenueOptions)ReadMainMenuOptions());

}

void PrintLoginScreen() {
	cout << "\n-----------------------\n";
	cout << "\tLogin Screen\n";
	cout << "-----------------------\n";
}

void Login() {

	stUsres Users;
	vector<stUsres> stUser = LoadUsersDataFromFile(UsersFileName);
	PrintLoginScreen();
	string Username = ReadUserName();
	string Password = ReadPassword();


	while (!LoginByUserNameAndPassword(Username, Password, stUser, Users)) {
		system("cls");
		PrintLoginScreen();
		cout << "Invalid Username/Password\n";
		Username = ReadUserName();
		Password = ReadPassword();
	}
	CurrentUser = Users;
	ShowMainMenuScreen();
}


int main()
{

	Login();

}

