#pragma once
#include<iostream>
#include<string>
#include"clsDate.h"
#include"clsString.h"

class clsInputValidate
{
public:

	static bool IsNumberBetween(short MyNum, short From, short To) {

		return (MyNum >= From && MyNum <= To);

	}

	static bool IsNumberBetween(int MyNum, int From, int To) {

		return (MyNum >= From && MyNum <= To);

	}

	static bool IsNumberBetween(float MyNum, float From, float To) {

		return (MyNum >= From && MyNum <= To);

	}

	static bool IsNumberBetween(double MyNum, double From, double To) {

		return (MyNum >= From && MyNum <= To);

	}

	static bool IsDateBetween(const clsDate& MyDate, const clsDate& StartDate, const clsDate& EndDate) {

		const clsDate* MinDate = &StartDate;
		const clsDate* MaxDate = &EndDate;

		if (clsDate::IsDate1AfterDate2(StartDate, EndDate)) {
			MinDate = &EndDate;
			MaxDate = &StartDate;
		}


		return !(clsDate::IsDate1AfterDate2(MyDate, *MaxDate) || clsDate::IsDate1BeforeDate2(MyDate, *MinDate));
	}

	static string ReadString()
	{
		string String;
		getline(cin >> ws, String);
		return String;
	}

	static int ReadIntNumber(const string& ErrorMessage = "\nInvalid Value, Enter Again :") {

		int Number = 0;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, const string& ErrorMessage = "\nInvalid Value, Enter Again :") {

		int Number = ReadIntNumber();

		while (!(IsNumberBetween(Number, From, To))) {
			cout << ErrorMessage;
			cin >> Number;
		}
		return Number;
	}

	static float ReadFloatNumber(const string& ErrorMessage = "\nInvalid Value, Enter Again :") {
		float Number = 0;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static float ReadFloatNumberBetween(float From,float To, const string& ErrorMessage = "\nInvalid Value, Enter Again :") {

		float Number = ReadFloatNumber();

		while (!(IsNumberBetween(Number, From, To))) {
			cout << ErrorMessage;
			cin >> Number;
		}
		return Number;
	}

	static double ReadDblNumber(const string& ErrorMessage = "\nInvalid Value, Enter Again :") {

		double Number = 0;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, const string& ErrorMessage = "\nInvalid Value, Enter Again :") {

		double Number = ReadDblNumber();

		while (!(IsNumberBetween(Number, From, To))) {
			cout << ErrorMessage;
			cin >> Number;
		}
		return Number;
	}

	static bool IsValidDate(const clsDate& Date) {

		return clsDate::IsValidDate(Date);

	}

	static bool IsValidEmail(const string& Email) {

		short AtCount = 0;
		short AtIndex = -1;
		short LastDotIndex = -1;

		for (short i = 0; i < Email.length();i++) {

			if (Email[i] == ' ')
				return false;

			if (Email[i] == '@') {
				++AtCount;
				AtIndex = i;
			}
			else if (Email[i] == '.') {
				LastDotIndex = i;
			}

		}

		if (AtCount != 1 || AtIndex == 0)
			return false;

		if (LastDotIndex <= AtCount + 1)
			return false;

		if (LastDotIndex >= Email.length() - 2)
			return false;

		return true;
	}

};

