#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsInputValidate.h"
#include "Global.h"
#include "clsUtil.h"


class clsLoginScreen : protected clsScreen
{
private:

	static bool _Login() 
	{
		bool LoginFaild = false;

		string UserName, Password;

		short FaildLoginCount = 0;

		do
		{
			if (LoginFaild)
			{
				FaildLoginCount++;

				cout << "\nInvalid username/password!\n";
				cout << "You Have " << (3 - FaildLoginCount) << " Trial(s) To Login." << endl;

			}

			if (FaildLoginCount == 3)
			{
				cout << "\nYou are blocked After 3 Faild Trials.\n\n";
				return false;
			}

			cout << "\nEnter User Name : ";
			UserName = clsInputValidate::ReadString();

			cout << "\nEnter Password : ";
			Password = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(UserName, Password);

			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);

		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenu();
		return true;
	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t  Login Screen");
		return _Login();
	}

};

