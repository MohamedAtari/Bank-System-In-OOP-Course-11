#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"

class clsDeleteClient :protected clsScreen
{

private:

	static void _PrintClient(const clsBankClient&Client) {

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

	static void ShowDeleteClient() {

        _DrawScreenHeader("\tDelete Client Screen");

        cout << "\nPlease Enter Account Number Of Client To Delete: ";
        string AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\nAccount Is Not Exist ,Enter Again: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "\nAre You Sure To Delte This Client y/n ? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') {

            if (Client.Delete()) {

                cout << "\nClient Deleted Successfulley :-)\n";
                _PrintClient(Client);

            }
            else {
                cout << "\nError Client Was Not Deleted\n";
            }

        }

	}

};

