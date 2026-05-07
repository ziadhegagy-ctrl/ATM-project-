

#include <iostream>
#include<vector>
#include<iomanip>
#include<string>
#include<fstream>

using namespace std;
const string ClientsFileName = "Clients.txt";

struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;


};


enum enMainMenueScreen {
    eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3, eCheckBalance=4, eLogout=5};

enum enQucikWithdrawManue{Twenty=1,Fifty=2,OneHundred=3,TwoHundred=4,FourHundred=5,sixHundred=6,EightHundred=7,OneThousand=8,eExit=9 };

stClient G_sClient;
vector< stClient> G_vClient;
vector <string> SplitString(string Line, string Delim = "#//#")
{
    string sWord="";
    short Pos = 0;
    vector <string> vWords;

    while ((Pos = Line.find(Delim)) != std::string::npos)
    {
        sWord = Line.substr(0, Pos);

        if (sWord != "")
            vWords.push_back(sWord);

        Line.erase(0, Pos + Delim.length());

    }
    if (Line != "")
        vWords.push_back(Line);

    return vWords;
}

stClient ConverLineToRecord(string Line)
{
    vector <string> vWords = SplitString(Line);

    stClient sClient;
    sClient.AccountNumber = vWords[0];
    sClient.PinCode = vWords[1];
    sClient.Name= vWords[2];
    sClient. Phone = vWords[3];
    sClient.AccountBalance = stod(vWords[4]);
    return sClient;
}

string ConverRecordToLine(stClient sClient, string Delim = "#//#")
{
    return ( sClient.AccountNumber + Delim + sClient.PinCode + Delim + sClient.Name + Delim + sClient.Phone +
        Delim + to_string(sClient.AccountBalance));

}

vector <stClient> LoadDataClientFromFile(string FileName)
{
    vector <stClient> vClients;
    fstream ClientFile;

    ClientFile.open(FileName, ios::in);
    if (ClientFile.is_open())
    {
        string line;
        stClient sClient;

        while (getline(ClientFile, line))
        {
            sClient = ConverLineToRecord(line);

            vClients.push_back(sClient);

        }
        ClientFile.close();


    }
    return vClients;

}

vector <stClient> SaveDataClientToFile(string FileName,vector <stClient> Client)
{
    fstream ClientFile;

    ClientFile.open(FileName, ios::out);
    if (ClientFile.is_open())
    {
        string line;
        for (stClient &C : Client)
        {
            line = ConverRecordToLine(C);
            ClientFile << line << endl;

        }
        ClientFile.close();
    }
    return Client;

}

bool FindClientByAccountNumber(string AccountNumber, vector <stClient> vClients, stClient& Client)
{
   

    for (stClient &C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;

        }


    }
    return false;


}

bool ReadChoiceY_N(string Message)
{
    char c = 'y';
    cout << Message;
    cin >> c;

    if (c == 'y' || c == 'Y')
        return true;
    else
        return false;


}

string ReadClientAccountNumber()
{
    string AccountNumber = "";

    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;

}

double ReadDepositBalance()
{
    double num;
    cout << "\nPlease Enter Positive Deposit Amount: ";
    cin >> num;
    cout << endl;
    return num;

}

long int  ReadWithdrawBalance()
{
    long int num;
    while (true)
    {
        cout << "\nPlease Enter an Amount Multiple Of 5`s : ";
        cin >> num;
        cout << endl;

        if(num%5==0)
            return num;
    }
    
   

}

short ReadOption(string Message)
{
    int num;
    cout << Message;
    cin >> num;
    cout << endl;
    return num;
}

void ATMMainMenueScreen();
//--------------------Login-------------------------------------
bool find(string AccountNumber, string PinCode)
{
   

    bool flag = false;

    G_vClient = LoadDataClientFromFile(ClientsFileName);

    flag = FindClientByAccountNumber(AccountNumber, G_vClient,G_sClient);
    if (flag && PinCode == G_sClient.PinCode)
    {
        
        return true;
    }

    return false;
}

string ReadPinCode()
{
    string Password;
    cout << "Enter PinCode: ";

    getline(cin >> ws, Password);
    return Password;
}

void Login()
{
    string AccountNumber = ReadClientAccountNumber();
    string  PinCode = ReadPinCode();

    while (!find(AccountNumber, PinCode))
    {
        system("cls");
        cout << "\n-----------------------------------\n";
        cout << "\tLogin Screen :-)";
        cout << "\n-----------------------------------\n";

        cout << "\nInvlaid AccountNumber / PinCode .\n";
        AccountNumber = ReadClientAccountNumber();
        PinCode = ReadPinCode();
    }

    ATMMainMenueScreen();

}

void ShowLoginScreen()
{
    system("cls");
    cout << "\n-----------------------------------\n";
    cout << "\tLogin Screen :-)";
    cout << "\n-----------------------------------\n";
    Login();


}
//_____________________________________________________________

//_______________Deposit____________
bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <stClient>& vClients)
{

    if (ReadChoiceY_N("\nAre you sure you want perfrom this transaction? y/n ? "))
    {

        for (stClient& C : vClients)
        {
            if (AccountNumber == C.AccountNumber)
            {
                C.AccountBalance += Amount;
                G_sClient.AccountBalance += Amount;
                SaveDataClientToFile(ClientsFileName, vClients);
                
                cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
                return true;
            }
           
        }

    }

    return false;
}

bool ShowDepositBalanceToClientScreen()
{

    cout << "\n-----------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n-----------------------------------\n";

    double Amount= ReadDepositBalance();
    DepositBalanceToClientByAccountNumber(G_sClient.AccountNumber, Amount, G_vClient);
    return true;
}
//____________________________________

//______________Normal Withdraw_________
void NormalWithdrawBalance()
{
    cout << "\n-----------------------------------\n";
    cout << "  Normal Withdraw Screen";
    cout << "\n-----------------------------------\n";

    cout << "Your Balance is : " << G_sClient.AccountBalance << endl;

}

void ReturnSameFunction()
{
    cout << "\nPress Any Key To Continue...";
   
    system("pause>0");
    system("cls");
   
}

bool ShowNormalWithdrawBalanceToClientByAccountNumber()
{
    NormalWithdrawBalance();

    long int Amount = ReadWithdrawBalance();
    while (Amount > G_sClient.AccountBalance)
    {
        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << G_sClient.AccountBalance << endl;
        ReturnSameFunction();
        NormalWithdrawBalance();
        Amount = ReadWithdrawBalance();
    }
    DepositBalanceToClientByAccountNumber(G_sClient.AccountNumber, Amount*-1,G_vClient);
    return true;

}
//____________________________________


//______________Qucik Withdraw_____________________
short PerfromQucikWithdrawManueOption(enQucikWithdrawManue QucikWithdrawManue)
{

    switch (QucikWithdrawManue)
    {
    case enQucikWithdrawManue::Twenty:
    {
        return 20;
       
    }
    case enQucikWithdrawManue::Fifty:

        return 50;

    case enQucikWithdrawManue::OneHundred:

        return 100;

    case enQucikWithdrawManue::TwoHundred:

        return 200;

    case enQucikWithdrawManue::FourHundred:

        return 400;

    case enQucikWithdrawManue::sixHundred:
        return 600;

    case  enQucikWithdrawManue::EightHundred:
        return 800;
    case  enQucikWithdrawManue::OneThousand:
        return 1000;
    case  enQucikWithdrawManue::eExit:
        ATMMainMenueScreen();
        return 0;
    }
}

void QucikWithdrawManue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tQucik Withdraw\n";
    cout << "===========================================\n";
    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "===========================================\n";
    cout << "Your Balance is : " << G_sClient.AccountBalance << endl;

}

bool ShowQucikWithdrawBalanceToClientByAccountNumber()
{
    QucikWithdrawManue();
   
    int Amount= PerfromQucikWithdrawManueOption((enQucikWithdrawManue)ReadOption("Choose What To Withdraw From [1] To [8] : "));

    while (Amount > G_sClient.AccountBalance)
    {
        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << G_sClient.AccountBalance << endl;
        ReturnSameFunction();
        QucikWithdrawManue();
        Amount = PerfromQucikWithdrawManueOption((enQucikWithdrawManue)ReadOption("Choose What To Withdraw From [1] To [8] : "));
    }
    DepositBalanceToClientByAccountNumber(G_sClient.AccountNumber, Amount * -1, G_vClient);
    return true;
    
}
//_________________________________________________

//_____________Main_______________________
void ShowCheckBalanceScreen()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tCheck Balance\n";
    cout << "===========================================\n";
    cout << "Your Balance is : " << G_sClient.AccountBalance << endl;
}

void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ATMMainMenueScreen();

}

void PerfromMainMenueOption(enMainMenueScreen MainMenueScreen)
{

    switch (MainMenueScreen)
    {
    case enMainMenueScreen::eQuickWithdraw:
    {
        system("cls");
        ShowQucikWithdrawBalanceToClientByAccountNumber();
        GoBackToMainMenue();
        break;
    }
    case enMainMenueScreen::eNormalWithdraw:
        system("cls");
        ShowNormalWithdrawBalanceToClientByAccountNumber();
        GoBackToMainMenue();
        break;

    case enMainMenueScreen::eDeposit:
        system("cls");
        ShowDepositBalanceToClientScreen();
        GoBackToMainMenue();
        break;

    case  enMainMenueScreen::eCheckBalance:
        system("cls");
        ShowCheckBalanceScreen();
        GoBackToMainMenue();
        break;

    case  enMainMenueScreen::eLogout:
        system("cls");
        Login();
       
        break;

    }
}

void ATMMainMenueScreen()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t  ATM Main Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===========================================\n";
    PerfromMainMenueOption((enMainMenueScreen)ReadOption("Choose What Do You Want To Do From [1] To [5] : "));

}
//_________________________________________________

int main()
{
    ShowLoginScreen();
}

