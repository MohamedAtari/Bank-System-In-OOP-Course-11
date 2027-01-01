#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include"clsPerson.h"
#include"clsString.h"
using namespace std;

class clsBankClient : public clsPerson
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1,AddNewMode = 2};
	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;

	static clsBankClient _ConvertLineToObjectClient(const string&Line) {

		vector<string>vClientData;
		vClientData = clsString::Split(Line,"#//#");

		return clsBankClient(enMode::UpdateMode,vClientData[0],vClientData[1],vClientData[2],vClientData[3],
			vClientData[4],vClientData[5],stod(vClientData[6]));
	}

	static clsBankClient _GetEmptyClientObject() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector<clsBankClient>_LoadClientsObjectFromFile() {

		vector<clsBankClient>vClients;
		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLineToObjectClient(Line);
				vClients.push_back(Client);

			}
			MyFile.close();
		}
		return vClients;
	}

	static string _ConvertClientObjectToLine(const clsBankClient& Client,const string&Seperator = "#//#") {

		string Line = Client.FirstName + Seperator;
		Line += Client.LastName + Seperator;
		Line += Client.Email + Seperator;
		Line += Client.Phone + Seperator;
		Line += Client.AccountNumber + Seperator;
		Line += Client.PinCode + Seperator;
		Line += to_string(Client.AccountBalance);

		return Line;

	}

	static void _SaveClientsDataToFile(vector <clsBankClient>const &vClients) {

		fstream _MyFile;
		_MyFile.open("Clients.txt",ios::out);

		if (_MyFile.is_open()) {

			for (const clsBankClient& Client : vClients) {
				
				if (!Client.MarkedForDelete) {
					_MyFile << _ConvertClientObjectToLine(Client) << '\n';
				}

			}
			_MyFile.close();
		}

	}

	void _AddNew() {

		_AddNewDataLineToFile(_ConvertClientObjectToLine(*this));

	}

	void _AddNewDataLineToFile(const string&Line) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open()) {
			MyFile << Line << '\n';
		}

		MyFile.close();
	}

	void _Update() {

		vector<clsBankClient>_vClients = _LoadClientsObjectFromFile();

		for (clsBankClient& Client : _vClients) {

			if (Client.AccountNumber == _AccountNumber) {

				Client = *this;
				break;
			}

		}

		_SaveClientsDataToFile(_vClients);
	}

public:

	clsBankClient(enMode Mode, const string& FirstName, const string& LastName, const string& Email, const string& Phone, const string& AccountNumber
		, const string& PinCode, const float AccountBalance) : clsPerson(FirstName, LastName, Email, Phone) {

		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;

	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	void SetMode(enMode Mode) {
		_Mode = Mode;
	}

	enMode GetMode()const {
		return _Mode;
	}

	__declspec(property(get = GetMode, put = SetMode)) enMode Mode;

	void SetAccountNumber(const string& AccountNumber) {
		_AccountNumber = AccountNumber;
	}

	const string& GetAccountNumber()const {
		return _AccountNumber;
	}

	__declspec(property(get = GetAccountNumber, put = SetAccountNumber)) string AccountNumber;

	void SetPinCode(const string& PinCode) {
		_PinCode = PinCode;
	}

	const string& GetPinCode()const {
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetAccountBalance(const float AccountBalance) {
		_AccountBalance = AccountBalance;
	}

	 float GetAccountBalance()const {
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	void SetMarkedForDelete(bool MarkedForDelete) {
		_MarkedForDelete = MarkedForDelete;
	}

	bool GetMarkedForDelete() const{
		return _MarkedForDelete;
	}

	__declspec(property(get = GetMarkedForDelete, put = SetMarkedForDelete)) bool MarkedForDelete;


	static clsBankClient Find(const string&AccountNumber) {

		fstream MyFile;

		MyFile.open("Clients.txt",ios::in);

		if (MyFile.is_open()) {

			string Line;
			
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLineToObjectClient(Line);
				if (Client.AccountNumber == AccountNumber) {
					MyFile.close();
					return Client;
				}
				
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	} 

	static clsBankClient Find(const string& AccountNumber, const string& PinCode) {

		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLineToObjectClient(Line);
				if (Client.AccountNumber == AccountNumber && Client.PinCode == PinCode) {
					MyFile.close();
					return Client;
				}

			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

    bool Delete() {

		vector<clsBankClient>vClients = _LoadClientsObjectFromFile();

		for (clsBankClient& Client : vClients) {
			if (Client.AccountNumber == AccountNumber) {
				Client._MarkedForDelete = true;
				break;
			}
		}

		_SaveClientsDataToFile(vClients);

		*this = _GetEmptyClientObject();
		return true;
	}

	static bool IsClientExist(const string&AccountNumber) {

		clsBankClient Client = Find(AccountNumber);
		return (!(Client.IsEmpty()));

	}

	enum enSaveResults { svFailedEmptyObject = 0, svSucceeded = 1, svFailedAccountNumberExist = 2};

	enSaveResults Save() {

		switch (_Mode) {

		case enMode::EmptyMode:
		{
			return enSaveResults::svFailedEmptyObject;
		}

		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResults::svSucceeded;
		}

		case enMode::AddNewMode:
		{
			if (IsClientExist(_AccountNumber)) {
				return enSaveResults::svFailedAccountNumberExist;
			}
			else {

				_AddNew();

				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}

		}

		}

	}

	static clsBankClient GetAddNewClientObject() {

		return clsBankClient(enMode::AddNewMode, "", "", "", "", "", "", 0);

	} 

	static vector<clsBankClient> GetClientsList() {
		return _LoadClientsObjectFromFile();
	}

	static double GetTotalBalances() {

		vector<clsBankClient>vClients = GetClientsList();
		double TotalBalances = 0;

		for (const clsBankClient& Client : vClients) {

			TotalBalances += Client.AccountBalance;

		}
		return TotalBalances;
	}

};