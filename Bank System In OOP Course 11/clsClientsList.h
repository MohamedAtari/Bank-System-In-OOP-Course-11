#pragma once
#include<iostream>
#include<iomanip>
#include<string>
#include"clsBankClient.h"
#include "clsScreen.h"

class clsClientsList : protected clsScreen
{

private:

    static void PrintClientRecordLine(const clsBankClient &Client)
    {

        cout << setw(8) << left << "" << "| " << setw(15) << left << Client.AccountNumber;
        cout << "| " << setw(20) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.Phone;
        cout << "| " << setw(25) << left << Client.Email;
        cout << "| " << setw(10) << left << Client.PinCode;
        cout << "| " << setw(12) << left << Client.AccountBalance << '\n';

    }

	
public:

    static void ShowClientsList() {

        vector<clsBankClient>vClients = clsBankClient::GetClientsList();

        string Title = "\t  Client List Screen";
        string SubTitle = "\t    (" + to_string(vClients.size()) + ") Client(s).";

        _DrawScreenHeader(Title, SubTitle);


        cout << '\n' << setw(8) << left << "" << "____________________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(10) << "Pin Code"; 
        cout << "| " << left << setw(12) << "Balance";
        cout << '\n' << setw(8) << left << "" << "____________________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vClients.empty())
            cout << setw(8) << left << "" <<"\t\t\t\tNo Clients Available In The System !";
        else {

            for (const clsBankClient& Client : vClients) {
                PrintClientRecordLine(Client);
            }

        }
        cout << '\n' << setw(8) << left << "" << "-------------------------------------------------------------------"
            << "----------------------------------\n" << endl;
    }

};

