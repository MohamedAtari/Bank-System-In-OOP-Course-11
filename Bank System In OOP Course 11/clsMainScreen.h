#pragma once

#include<iostream>
#include<iomanip>
#include<limits>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsClientsList.h"
#include"clsAddNewClient.h"
#include"clsDeleteClient.h"
using namespace std;

class clsMainScreen :protected clsScreen
{

private:

	enum enMainMenuOptions {
		eListClients = 1, eAddNewClients = 2, eDeleteClient = 3,
		eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenu = 6
		, eManageUsers = 7, eExit = 8
	};

	static short _ReadMainMenuOption() {

		cout << setw(37) << left <<"" << "Choose What Do You Want To Do ? [1 to 8] ? ";
		short Choice = clsInputValidate::ReadIntNumberBetween(1, 8);
		return Choice;
	}
	
	static void _GoBackToMainMenu() {

		cout << "\n\n" << setw(30) << left << "" << "Press Any Key To Go Back To Main Menu . . .";
 
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cin.get();
		ShowMainMenuScreen();
	}

	static void _ShowAllClientsScreen() {

		clsClientsList::ShowClientsList();

	}

	static void _ShowAddNewClientScreen() {

		//cout << "\nAdd New Client Screen Will Be Here...\n";
		clsAddNewClient::ShowAddNewClient();

	}

	static void _ShowDeleteClientScreen() {
		
		//cout << "\nDelete Client Screen Will Be Here...\n";
		clsDeleteClient::ShowDeleteClient();

	}

	static void _ShowUpdateClientScreen() {
		cout << "\nUpdate Client Screen Will Be Here...\n";
	}

	static void _ShowFindClientScreen() {
		cout << "\nFind Client Screen Will Be Here...\n";
	}

	static void _ShowTransactionsMenu() {
		cout << "\nTransaction Menu Screen Will Be Here...\n";
	}

	static void _ShowManageUsersScreen() {
		cout << "\nManage Users Screen Will Be Here...\n";
	}

	static void _ShowEndScreen() {
		cout << "\nEnd Screen Will Be Here...\n";
	}

	static void _PerformMainMenuScreen(enMainMenuOptions Option) {

		switch (Option) {

		case enMainMenuOptions::eListClients:
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eAddNewClients:
			system("cls");
			_ShowAddNewClientScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eDeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eUpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eShowTransactionsMenu:
			system("cls");
			_ShowTransactionsMenu();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eManageUsers:
			system("cls");
			_ShowManageUsersScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eExit:
			system("cls");
			_ShowEndScreen();

		}

	}

public:

	static void ShowMainMenuScreen() {

		system("cls");
		_DrawScreenHeader("\t\tMain Screen");

		cout << setw(37) << left << "" << "==========================================\n";
		cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
		cout << setw(37) << left << "" << "==========================================\n";
		cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
		cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
		cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
		cout << setw(37) << left << "" << "\t[4] Update Client.\n";
		cout << setw(37) << left << "" << "\t[5] Find Client.\n";
		cout << setw(37) << left << "" << "\t[6] Transactions.\n";
		cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
		cout << setw(37) << left << "" << "\t[8] Logout.\n";
		cout << setw(37) << left << "" << "==========================================\n";

		_PerformMainMenuScreen((enMainMenuOptions)_ReadMainMenuOption());

	}

};

