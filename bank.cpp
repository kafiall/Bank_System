#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream>
using namespace std;

const string ClientsFileName = "Clients.txt";

enum enMenuChoice { ShowAllClients = 1, AddNewClientOption = 2, DeleteClient = 3, UpdateClient = 4,
                    FindClient = 5, Transactions = 6, Exit = 7 };

struct sClient {
    string AccountNumber;
    string Name;
    string Phone;
    string PinCode;
    double AccountBalance = 0;
    bool MarkForDelete = false;
};

vector<sClient> vClients;

short ReadMenuChoice(short From, short To)
{
    short choice = 1;
    do
    {
        cout << "Choose what do you want [" << From << "-" << To << "] : ";
        cin >> choice;
    } while (choice < From || choice > To);

    return choice;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName);

sClient ReadNewClient()
{
    sClient Client;
    cout << "Enter Account Number: ";
    cin >> Client.AccountNumber;

    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        cout << "\nClient With [" << Client.AccountNumber << "] Already Exists, Please Enter another Account Number: ";
        getline(cin >> ws, Client.AccountNumber);
    }

    cout << "Enter PIN Code: ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name: ";
    getline(cin, Client.Name);

    cout << "Enter Phone: ";
    getline(cin, Client.Phone);

    cout << "Enter Account Balance: ";
    cin >> Client.AccountBalance;

    return Client;
}

string ReadClientAccountNumber()
{
    string AccountNumber = "";

    cout << "Please Enter Account Number: ";
    cin >> AccountNumber;

    return AccountNumber;
}

vector<string> SplitString(string S1, string delim = " ")
{
    vector<string> vString = {};
    short pos = 0;
    string sWord = "";

    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
            vString.push_back(sWord);
        S1.erase(0, pos + delim.length());
    }

    if (S1 != "")
        vString.push_back(S1);

    return vString;
}

sClient ConvertLineToRecord(string Line, string Separator = "#//#")
{
    sClient Client;
    vector<string> vClientData = SplitString(Line, Separator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}

string ConvertRecordToLine(sClient Client, string Separator = "#//#")
{
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Separator;
    stClientRecord += Client.PinCode + Separator;
    stClientRecord += Client.Name + Separator;
    stClientRecord += Client.Phone + Separator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
        }
        MyFile.close();
    }
    return false;
}

void AddDataLineToFile(string FileName, string strDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);
    if (MyFile.is_open())
    {
        MyFile << strDataLine << endl;
        MyFile.close();
    }
}

bool FindClientByAccountNumber(vector<sClient>& vClients, string AccountNumber, sClient& Client);

void AddNewClient()
{
    sClient Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
    vClients.push_back(Client);
}

void ShowScreen(string Option)
{
    system("cls");
    cout << "\n" << string(35, '-') << endl;
    cout << "\t" << Option << " Screen";
    cout << "\n" << string(35, '-') << "\n\n";
}

void AddNewClients()
{
    char AddMore = 'Y';
    do
    {
        ShowScreen("Add New Clients");

        cout << "Adding New Client:\n\n";
        AddNewClient();

        cout << "\nClient Added Successfully, Do You Want to Add More Clients? [Y]es/[N]o : ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}

void LoadClientsDataFromFile(string FileName)
{
    vClients.clear();
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
}

void PrintClientRecord(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(9) << left << Client.PinCode;
    cout << "| " << setw(20) << left << Client.Name;
    cout << "| " << setw(11) << left << Client.Phone;
    cout << "| " << setw(8) << left << Client.AccountBalance << endl;
}

void PrintAllClientsData(vector<sClient>& vClients)
{
    cout << "\t\t\tClient List: (" << vClients.size() << ") Client(s).\n";
    cout << string(78, '_') << "\n\n";

    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(9) << "PIN Code";
    cout << "| " << left << setw(20) << "Client Name";
    cout << "| " << left << setw(11) << "Phone";
    cout << "| " << left << setw(8) << "Balance\n";
    cout << string(78, '_') << "\n\n";

    if (vClients.size() == 0)
        cout << "\t\t\tNo Clients Available In the System!\n";
    else
        for (sClient& Client : vClients)
            PrintClientRecord(Client);

    cout << "\n" << string(78, '_') << "\n\n";
}

void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n\n";
    cout << string(35, '-') << "\n\n";
    cout << "Account Number: " << Client.AccountNumber << endl;
    cout << "PIN Code      : " << Client.PinCode << endl;
    cout << "Name          : " << Client.Name << endl;
    cout << "Phone         : " << Client.Phone << endl;
    cout << "Account Balance : " << Client.AccountBalance << "\n\n";
    cout << string(35, '-') << endl;
}

bool FindClientByAccountNumber(vector<sClient>& vClients, string AccountNumber, sClient& Client)
{
    for (sClient& C : vClients)
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    return false;
}

bool MarkClientForDeleteByAccountNumber(vector<sClient>& vClients, string AccountNumber)
{
    for (sClient& C : vClients)
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    return false;
}

void SaveClientsDataToFile(string FileName, vector<sClient>& vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    if (MyFile.is_open())
    {
        string DataLine;

        for (sClient Client : vClients)
            if (Client.MarkForDelete == false)
            {
                DataLine = ConvertRecordToLine(Client);
                MyFile << DataLine << endl;
            }

        MyFile.close();
    }
}

void DeleteClientByAccountNumber(vector<sClient>& vClients, string AccountNumber)
{
    sClient Client;

    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
    {
        char Answer = 'n';

        PrintClientCard(Client);

        cout << "\nAre you sure to delete this client? [Y]es/[N]o : ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            MarkClientForDeleteByAccountNumber(vClients, AccountNumber);
            SaveClientsDataToFile(ClientsFileName, vClients);

            LoadClientsDataFromFile(ClientsFileName);
            cout << "\nClient Deleted Successfully.\n";
        }
    }
    else
    {
        cout << "\nClient With Account Number (" << AccountNumber << ") is Not Found!\n";
    }
}

sClient UpdateClientRecord(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;

    cout << "\n\nEnter PIN Code: ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name: ";
    getline(cin, Client.Name);

    cout << "Enter Phone: ";
    getline(cin, Client.Phone);

    cout << "Enter Account Balance: ";
    cin >> Client.AccountBalance;

    return Client;
}

void UpdateClientByAccountNumber(vector<sClient>& vClients, string AccountNumber)
{
    sClient Client;

    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
    {
        char Answer = 'n';
        PrintClientCard(Client);

        cout << "\nAre you sure to update this client? [Y]es/[N]o : ";
        cin >> Answer;

        if (tolower(Answer) == 'y')
        {
            for (sClient& C: vClients)
                if (C.AccountNumber == AccountNumber)
                {
                    C = UpdateClientRecord(AccountNumber);
                    break;
                }
            SaveClientsDataToFile(ClientsFileName, vClients);
            LoadClientsDataFromFile(ClientsFileName);

            cout << "\nClient Updated Successfully.\n";
        }
    }
    else
    {
        cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
    }
}

void FindClientChoice()
{
    ShowScreen("Find Client");

    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
        PrintClientCard(Client);
    else
        cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
}

void PrintMainMenuScreen()
{
    cout << string(50, '=') << "\n";
    cout << "\t\t Bank Management System\n";
    cout << string(50, '=') << "\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Exit.\n";
    cout << string(50, '=') << "\n";
}

enum enTransactionOptions {eDeposit = 1, eWithdraw = 2, eShowTotalBalances = 3, eMainMenu = 4};

void MakeTransaction(enTransactionOptions TransactionOption, vector<sClient>& vClients)
{
    short TFactor = 1;
    string OptionName = "";
    if (TransactionOption == enTransactionOptions::eDeposit)
    {
        TFactor = 1;
        OptionName = "Deposit";
    }
    else if (TransactionOption == enTransactionOptions::eWithdraw)
    {
        TFactor = -1;
        OptionName = "Withdraw";
    }

    ShowScreen(OptionName);
    string AccountNumber = "";
    sClient Client;
    bool isFound = false;

    do
    {
        AccountNumber = ReadClientAccountNumber();
        isFound = FindClientByAccountNumber(vClients, AccountNumber, Client);
        if (isFound)
        {
            PrintClientCard(Client);
            double TransactionAmount = 0;
            cout << "Please Enter " << OptionName << " Amount: ";
            cin >> TransactionAmount;

            if (TransactionOption == enTransactionOptions::eWithdraw)
                while (TransactionAmount > Client.AccountBalance || TransactionAmount < 0)
                {
                    cout << "Amount Exceeds the Balance, You Can Withdraw Up To: " << Client.AccountBalance << endl;
                    cout << "Please Enter a Valid Amount: ";
                    cin >> TransactionAmount;
                }

            char Answer = 'y';
            cout << "\nAre You Sure You Want To Perform This Transaction ? [Y]es/[N]o: ";
            cin >> Answer;
    
            TransactionAmount *= TFactor;

            if (tolower(Answer) == 'y')
            {
                for (sClient& C : vClients)
                    if (C.AccountNumber == AccountNumber)
                    {
                        C.AccountBalance += TransactionAmount;
                        cout << "\n\nDone Successfully. New Balance is: " << C.AccountBalance << "\n";
                        break;
                    }
                SaveClientsDataToFile(ClientsFileName, vClients);
                LoadClientsDataFromFile(ClientsFileName);
            }
            else
                cout << "\n\nTransaction Has Been Canceled.\n";
        }
        else
            cout << "Client With [" << AccountNumber << "] Account Number does not exists.\n\n";
    } while (!isFound);
}

void ShowTotalBalances(vector<sClient>& vClients)
{
    cout << "\t\t\tBalancesList: (" << vClients.size() << ") Client(s).\n";
    cout << string(78, '_') << "\n\n";

    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(9) << "PIN Code";
    cout << "| " << left << setw(20) << "Client Name";
    cout << "| " << left << setw(11) << "Phone";
    cout << "| " << left << setw(8) << "Balance\n";
    cout << string(78, '_') << "\n\n";

    double ShowTotalBalances = 0;

    if (vClients.size() == 0)
        cout << "\t\t\tNo Clients Available In the System!\n";
    else
        for (sClient& Client : vClients)
        {
            PrintClientRecord(Client);
            ShowTotalBalances += Client.AccountBalance;
        }

    cout << "\n" << string(78, '_') << "\n\n";

    cout << "\t\t\tTotal Balances = " << ShowTotalBalances << "\n";
}

void TransactionsMenuSelection(enTransactionOptions TransactionOption)
{
    system("cls");
    switch (TransactionOption)
    {
    case enTransactionOptions::eDeposit:
        MakeTransaction(eDeposit, vClients);
        break;
    case enTransactionOptions::eWithdraw:
        MakeTransaction(eWithdraw, vClients);
        break;
    case enTransactionOptions::eShowTotalBalances:
        ShowTotalBalances(vClients);
        break;
    case enTransactionOptions::eMainMenu:
        break;
    }
}

void ShowTransactionMenu()
{
    system("cls");
    cout << string(50, '=') << "\n";
    cout << "\t\tTransaction Menu Screen\n";
    cout << string(50, '=') << "\n";
    cout << "\t[1]Deposit.\n";
    cout << "\t[2]Withdraw.\n";
    cout << "\t[3]Total Balances.\n";
    cout << "\t[4]Main Menu.\n";
    cout << string(50, '=') << "\n";
}

void StartTransactions()
{
    short TMenuChoice = 0;
    while (TMenuChoice != 4)
    {
        LoadClientsDataFromFile(ClientsFileName);
        system("cls");
        ShowTransactionMenu();
        TMenuChoice = ReadMenuChoice(1, 4);
        TransactionsMenuSelection((enTransactionOptions)TMenuChoice);

        if (TMenuChoice == enTransactionOptions::eMainMenu)
            continue;

        cout << "\n\nPress Any Key To Go Back To Trasnactions Menu...";
        system("pause>0");
    }
}

void EndProgramScreen()
{
    cout << "\n" << string(35, '-') << "\n";
    cout << "\tProgram Ends :-)";
    cout << "\n" << string(35, '-') << "\n";
    system("pause>0");
}

void MainMenuSelection(enMenuChoice MenuChoice)
{
    system("cls");
    switch (MenuChoice)
    {
    case enMenuChoice::ShowAllClients:
        PrintAllClientsData(vClients);
        break;
    case enMenuChoice::AddNewClientOption:
        AddNewClients();
        break;
    case enMenuChoice::DeleteClient:
        ShowScreen("Delete Client");
        DeleteClientByAccountNumber(vClients, ReadClientAccountNumber());
        break;
    case enMenuChoice::UpdateClient:
        ShowScreen("Update Client");
        UpdateClientByAccountNumber(vClients, ReadClientAccountNumber());
        break;
    case enMenuChoice::FindClient:
    {
        FindClientChoice();
        break;
    }
    case enMenuChoice::Transactions:
    {
        StartTransactions();
        break;
    }
    case enMenuChoice::Exit:
        EndProgramScreen();
        exit(0);
    }
}

void StartApp()
{
    while (true)
    {
        LoadClientsDataFromFile(ClientsFileName);
        system("cls");
        PrintMainMenuScreen();
        short MenuChoice = ReadMenuChoice(1, 7);
        MainMenuSelection((enMenuChoice)MenuChoice);
        if (MenuChoice == enMenuChoice::Transactions)
            continue;
        cout << "\n\nPress any key to go back to Main Menu...\n";
        system("pause>0");
    }
}

int main()
{
    StartApp();
    system("pause>0");
    return 0;
}
