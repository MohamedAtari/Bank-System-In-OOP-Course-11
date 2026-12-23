#include <iostream>
#include"clsBankClient.h"
#include"clsInputValidate.h"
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

void UpdateClient() {

    cout << "\nPlease Enter Client Account Number :";
    string AccountNumber = clsInputValidate::ReadString();
    while (!(clsBankClient::IsClientExist(AccountNumber))) {
        cout << "\nAccount Number Is Not Found, Choose Anthor One :";
        AccountNumber = clsInputValidate::ReadString();
    }

    clsBankClient Client = clsBankClient::Find(AccountNumber);
    Client.Print();

    cout << "\nUpdate Client Info:";
    cout << "\n___________________";

    ReadClientInfo(Client);

    clsBankClient::enSaveResults SaveResult = Client.Save();

    switch (SaveResult) {

    case clsBankClient::enSaveResults::svSucceded:

        cout << "\nAccount Updated Successfully :-)\n";
        Client.Print();
        break;

    case clsBankClient::enSaveResults::svFaildObject:

        cout << "\nError Account Was Not Save Because It's Empty";
        break;

    }

}

int main()
{
    

    system("pause>0");
    return 0;
}
