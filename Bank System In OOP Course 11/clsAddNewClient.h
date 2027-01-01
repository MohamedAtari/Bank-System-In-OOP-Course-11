#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsScreen.h"
#include"clsInputValidate.h"

class clsAddNewClient : protected clsScreen
{

private:

    static void _ReadClientInfo(clsBankClient& Client) {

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

    static void _PrintClientCard(const clsBankClient&Client){

        cout << "\nClient Card :";
        cout << "\n___________________";
        cout << "\nFirst Name: " << Client.FirstName;
        cout << "\nLast Name: " << Client.LastName;
        cout << "\nFull Name: " << Client.FullName();
        cout << "\nEmail: " << Client.Email;
        cout << "\nPhone: " << Client.Phone;
        cout << "\nAccount Number: " << Client.AccountNumber;
        cout << "\nPinCode: " << Client.PinCode;
        cout << "\nAccount Balance: " << Client.AccountBalance;
        cout << "\n___________________\n";

    }

public:

	static void ShowAddNewClient() {

        string AccountNumber;

        _DrawScreenHeader("\tAdd New Client");

        cout << "\nPlease Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\nAccount Number Is Already Used, Try Anthor One: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject();
        NewClient.AccountNumber = AccountNumber;

        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResults = NewClient.Save();

        switch (SaveResults) {

        case clsBankClient::enSaveResults::svSucceeded:

            cout << '\n' << "The operation was completed successfully." << '\n';
            _PrintClientCard(NewClient);
            break;

        case clsBankClient::enSaveResults::svFailedEmptyObject:

            cout << "\nError Account Was Not Save Because It's Empty.\n";
            break;

        case clsBankClient::enSaveResults::svFailedAccountNumberExist:

            cout << "\nError Account Was Not Save Because Account Number Is Used.\n";
            break;

        }

	}

};

