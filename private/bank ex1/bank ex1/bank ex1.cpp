

#include <iostream> 
#include <fstream> 
#include <string> 
#include <vector> 
#include <iomanip> 
using namespace std;

const string ClientsFileName = "Clients.txt";
enum eMaMenueSc { SCL = 1, ANC = 2, DCL = 3, UCI = 4, FCL = 5, EXI = 6 };

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};






sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;
    cout << "Enter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;
}



string ReadClientAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;
}




vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
        }
        vString.push_back(sWord);
        S1.erase(0, pos + Delim.length());
    }
    if (S1 != "")
    {
        vString.push_back(S1);
    }
    return vString;
}



sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    sClient Client;
    vector<string> vClientData;
    vClientData = SplitString(Line, Seperator);
    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);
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

bool checkclientexistsorno(string AccountNumber, vector<sClient> vClients) {


    for (sClient C : vClients) {

        if (C.AccountNumber == AccountNumber) {
            return false;

        }


    }
    return true;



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


void AddNewClient(string AccountNumber)
{
    sClient Client;

    Client = ChangeClientRecord(AccountNumber);
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}
void AddClients(vector<sClient> vClients)
{
    string AccountNumber;

    char AddMore = 'Y';

    cout << "Adding New Client:\n\n";
    cout << " \n enter account number ? ";

    do
    {

        getline(cin >> ws, AccountNumber);

        if (checkclientexistsorno(AccountNumber, vClients)) {
            AddNewClient(AccountNumber);

            cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
            cin >> AddMore;
        }
        else
        {
            cout << " client with [" << AccountNumber << "] already exists ,   ";

            cout << " enter another Account number ? ";
        }
    } while (toupper(AddMore) == 'Y');
}


vector<sClient>LoadCleintsDataFromFile(string FileName) {
    vector <sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return vClients;
}

void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "\nAccout Number: " << Client.AccountNumber;
    cout << "\nPin Code     : " << Client.PinCode;
    cout << "\nName         : " << Client.Name;
    cout << "\nPhone        : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
}

bool FindClientByAccountNumber(string  AccountNumber, vector<sClient> vClients, sClient& Client) {


    for (sClient C : vClients) {
        if (C.AccountNumber == AccountNumber) {
            Client = C;
            return true;

        }

    }
    return false;

}


void FindClientShow(vector<sClient>vClients)
{
    string  accountnumber = ReadClientAccountNumber();
    sClient Clients;

    if (FindClientByAccountNumber(accountnumber, vClients, Clients)) {

        PrintClientCard(Clients);

    }
    else {
        cout << "\n\nclient with account number (" << accountnumber << ") not found!";
    }
}
vector<sClient> SaveClientsDataToFile(string FileName, vector<sClient>vClients) {


    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string DataLine;
    if (MyFile.is_open()) {

        for (sClient C : vClients) {

            if (C.MarkForDelete == false) {
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;


            }
        }
        MyFile.close();

    }
    return vClients;

}



bool UpdateClientByAccountNumber(string AccountNumber,
    vector<sClient>& vClients) {

    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
        PrintClientCard(Client);
        cout << "\n\n  Are you sure you want update this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {

            for (sClient& C : vClients) {

                if (C.AccountNumber == AccountNumber) {

                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveClientsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient update Successfully.";
            return true;

        }


    }
    else {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;



    }
}


bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient>& vClients) {

    for (sClient& C : vClients) {


        if (C.AccountNumber == AccountNumber) {


            C.MarkForDelete = true;
            return true;

        }
    }
    return false;

}



bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients) {

    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
        PrintClientCard(Client);

        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {

            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveClientsDataToFile(ClientsFileName, vClients);
            vClients = LoadCleintsDataFromFile(ClientsFileName);
            cout << "\n\nClient Deleted Successfully.";
            return true;

        }


    }
    else {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;



    }
}



void printclientrecord(sClient Client) {

    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;


}

void  printallclientsdata(vector<sClient> vClients) {



    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    for (sClient client : vClients) {

        printclientrecord(client);
        cout << endl;

    }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}

short MainMenueScreen() {
    short choose;

    cout << "\n==============================================================\n";
    cout << "                    Main Menue Screen                         \n";
    cout << "==============================================================\n";
    cout << "\t\t\t[1] Show Client List.\n";
    cout << "\t\t\t[2] Add New  Client .\n";
    cout << "\t\t\t[3] Delete Client .\n";
    cout << "\t\t\t[4] Update Client Info.\n";
    cout << "\t\t\t[5] Find Client.\n";
    cout << "\t\t\t[6] Eixt.\n";
    cout << "==============================================================\n";
    cout << "choose what do you want to do ? [1 to 6]? ";
    cin >> choose;
    return choose;


}

void ShowClientList() {
    vector <sClient>  vClients = LoadCleintsDataFromFile(ClientsFileName);

    printallclientsdata(vClients);

}
void AddNewClients() {
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    AddClients(vClients);


}

void  DeleteClient() {


    vector<sClient>vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);

}

void UpdateClient() {



    vector<sClient>vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void FindClinet() {


    vector<sClient>vClients = LoadCleintsDataFromFile(ClientsFileName);
    FindClientShow(vClients);

}

bool Exit() {
    return false;
}

void processingBank()
{

    bool exit = true;
    short  choose;
    do {
        choose = MainMenueScreen();
        system("cls");

        switch (choose) {
        case eMaMenueSc::SCL:
            ShowClientList();
            break;
        case eMaMenueSc::ANC:
            AddNewClients();
            break;

        case eMaMenueSc::DCL:
            DeleteClient();
            break;

        case eMaMenueSc::UCI:
            UpdateClient();
            break;

        case eMaMenueSc::FCL:
            FindClinet();
            break;

        case eMaMenueSc::EXI:
            exit = Exit();
            break;


        }

    } while (exit);

}









int main() {


    processingBank();

    system("pause>0");
    return 0;




}
