#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUsersListScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUsersScreen : protected clsScreen
{
private:

	enum enManageUsersOptions
	{
		eListUsers = 1,
		eAddNewUser = 2,
		eDeleteUser = 3,
		eUpdateUser = 4,
		eFindUser = 5,
		MainMenu = 6
	};

	static short _ReadManageUsersMenuOption()
	{
		short Choise;
		cout << setw(37) << left << "" << "Choose what you want to do ? [ 1 - 6 ] : ";
		Choise = clsInputValidate::ReadNumberBetween<short>(1, 6, "Enter Another One : ");
		return Choise;
	}

	// Those called stups.

	static void _ShowListUsersScreen()
	{
		//cout << "List Users Will be  here." << endl;
		clsUsersListScreen::ShowUsersListScreen();
	}
	
	static void _ShowAddNewUserScreen()
	{
		//cout << "Add New User Will be  here." << endl;
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}
	
	static void _ShowDeleteUserScreen()
	{
		//cout << "Delete User Will be  here." << endl;
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}
	
	static void _ShowUpdateUserScreen()
	{
		//cout << "Update User Will be  here." << endl;
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}
	
	static void _ShowFindUserScreen()
	{
		//cout << "Fine User Will be  here." << endl;
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _GoBackToTheUsersMenue()
	{
		cout << "\nPress any key to go back to manage users menue ...";
		system("pause>0");
		ShowManageUsersMenue();
	}

	static void _PerformManageUsersOption(enManageUsersOptions ManageUsersOptions)
	{
		switch (ManageUsersOptions)
		{
		case eListUsers:
		{
			system("cls");
			_ShowListUsersScreen();
			_GoBackToTheUsersMenue();
			break;
		}

		case eAddNewUser:
		{
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToTheUsersMenue();
			break;
		}

		case eDeleteUser:
		{
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToTheUsersMenue();
			break;
		}

		case eUpdateUser:
		{
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToTheUsersMenue();
			break;
		}

		case eFindUser:
		{
			system("cls");
			_ShowFindUserScreen();
			_GoBackToTheUsersMenue();
			break;
		}

		case MainMenu:
		{
			// do nothing here the main screen will handled automaticly
		}

		}
	}

public:

	static void ShowManageUsersMenue()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
		{
			return;
			// this will exit the function and it will not open the window
		}

		system("cls");

		_DrawScreenHeader("\t Manage Users Screen ");

		cout << setw(37) << left << "" << "==========================================" << endl;
		cout << setw(37) << left << "" << "\t\t Manage Users Menue" << endl;
		cout << setw(37) << left << "" << "==========================================" << endl;
		cout << setw(37) << left << "" << "\t\t [1] List Users."  << endl;
		cout << setw(37) << left << "" << "\t\t [2] Add New User." << endl;
		cout << setw(37) << left << "" << "\t\t [3] Delete User." << endl;
		cout << setw(37) << left << "" << "\t\t [4] Update User." << endl;
		cout << setw(37) << left << "" << "\t\t [5] Find User." << endl;
		cout << setw(37) << left << "" << "\t\t [6] Main Menu." << endl;
		cout << setw(37) << left << "" << "==========================================\n" << endl;

		_PerformManageUsersOption((enManageUsersOptions)_ReadManageUsersMenuOption());
	}
};

