#include <iostream>
#include<iomanip>
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"clsUtil.h"
#include"clsMainScreen.h"
using namespace std;

void ReadClientInfo(clsBankClient &Client) {

    cout << "\nEnter First Name: ";
    Client.FirstName = clsInputValidate::ReadString();

    cout << "\nEnter Last Name: ";
    Client.LastName = clsInputValidate::ReadString();

    cout << "\nEnter Email: ";
    Client.Email = clsInputValidate::ReadString();

    cout << "\nEnter Phone: ";
    Client.Phone = clsInputValidate::ReadString();

    cout << "\nEnter PinCode: ";
    Client.PinCode = clsInputValidate::ReadString();

    cout << "\nEnter Account Balance: ";
    Client.AccountBalance = clsInputValidate::ReadFloatNumber();

}

void UpdateClient()  {

    cout << "\nPlease Enter Client Account Number :";
    string AccountNumber = clsInputValidate::ReadString();
    while (!(clsBankClient::IsClientExist(AccountNumber))) {
        cout << "\nAccount Number Is Not Found, Choose Anthor One :";
        AccountNumber = clsInputValidate::ReadString();
    }

    clsBankClient Client = clsBankClient::Find(AccountNumber);
    //There Was A Print

    cout << "\nUpdate Client Info:";
    cout << "\n___________________";

    ReadClientInfo(Client);

    clsBankClient::enSaveResults SaveResults = Client.Save();

    //There was a switch case to print the save result

}

int main()
{

    clsMainScreen::ShowMainMenuScreen();

    system("pause>0");
    return 0;
}
