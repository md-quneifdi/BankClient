#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeMainScreen.h"
#include "Global.h"

using namespace std;

class clsMainScreen : protected clsScreen
{
private:

	enum enMainMenuOptions
	{
		eShowClientList = 1,
		eAddClient = 2,
		eDeleteClient = 3,
		eUpdateClient = 4,
		eFindClient = 5,
		eTransactions = 6,
		eManageUsers = 7,
		eLoginRegister = 8,
		eCurrencyExchange = 9,
		eExit = 10
	};

	static short _ReadMainMenuOption()
	{
		short Choise;
		cout << setw(37) << left << "" << "Choose what you want to do ? [ 1 - 10 ] : ";
		Choise = clsInputValidate::ReadNumberBetween<short>(1, 10, "Enter a number from 1 - 10 : ");
		return Choise;
	}

	static void _ShowAllClientsScreen()
	{
		//cout << "\t\n showing clients list will be here" << endl;
		clsClientListScreen::ShowClientsList();
	}

	static void _ShowAddNewClientsScreen()
	{
		//cout << "\t\n Add new client screen will be here" << endl;
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}

	static void _ShowDeleteClientScreen()
	{
		//cout << "\t\n Delete client screen will be here " << endl;
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}

	static void _ShowUpdateClientScreen()
	{
		//cout << "\t\n Update client screen will be here" << endl;
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _ShowFindClientScreen()
	{
		//cout << "\t\n Find client screen will be here" << endl;
		clsFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionsMenuScreen()
	{
		//cout << "\t\n Transactions client screen will be here" << endl;
		clsTransactionsScreen::ShowTransactionsMenue();
	}

	static void _ShowManageUsersMenu()
	{
		//cout << "\t\n Manage Users client screen will be here" << endl;
		clsManageUsersScreen::ShowManageUsersMenue();
	}

	static void _ShowLoginRegisterScreen()
	{
		//cout << "\t\n Login register screen will be here" << endl;
		clsLoginRegisterScreen::ShowLoginRegisterScreen();
	}

	static void _ShowCurrencyExchangeScreen()
	{
		//cout << "\t\n Currency Exchange screen will be here" << endl;
		clsCurrencyExchangeMainScreen::ShowCurrencyExchangeMainMenue();
	}

	static void _GoBackToTheMainMenu()
	{
		cout << "\n\t\t\t\t Press any key to go back to main menu ...";
		system("pause>0");
		ShowMainMenu();
	}

	static void _Logout()
	{
		CurrentUser = clsUser::Find("","");

		//Then will go back to main function.
	}

	static void _PerformMainMenuOption(enMainMenuOptions MainMenuOptions)
	{

		switch (MainMenuOptions)
		{
		case enMainMenuOptions::eShowClientList:
		{
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eAddClient:
		{
			system("cls");
			_ShowAddNewClientsScreen();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eDeleteClient:
		{
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eUpdateClient:
		{
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eFindClient:
		{
			system("cls");
			_ShowFindClientScreen();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eTransactions:
		{
			system("cls");
			_ShowTransactionsMenuScreen();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eManageUsers:
		{
			system("cls");
			_ShowManageUsersMenu();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eLoginRegister:
		{
			system("cls");
			_ShowLoginRegisterScreen();
			_GoBackToTheMainMenu();
			break;
		}
		
		case enMainMenuOptions::eCurrencyExchange:
		{
			system("cls");
			_ShowCurrencyExchangeScreen();
			_GoBackToTheMainMenu();
			break;
		}

		case enMainMenuOptions::eExit:
		{
			system("cls");
			_Logout();
			break;
		}
		 
		default:
		{
			cout << "Invalid Option" << endl;
			break;
		}
		}
	}

public:

	static void ShowMainMenu()
	{
		system("cls");
		_DrawScreenHeader("\t   Main Screen ");

		cout << setw(37) << left  << "" << "==========================================" << endl;
		cout <<  setw(37) << left << "" << "\t\t Main Menu Screen " << endl;
		cout <<  setw(37) << left << "" << "==========================================" << endl;
		cout <<  setw(37) << left << "" << "\t\t [1] Show Client List. " << endl;
		cout <<  setw(37) << left << "" << "\t\t [2] Add A New Client. " << endl;
		cout <<  setw(37) << left << "" << "\t\t [3] Delete A Client. " << endl;
		cout <<  setw(37) << left << "" << "\t\t [4] Update A Client Info. " << endl;
		cout <<  setw(37) << left << "" << "\t\t [5] Find A Clinet." << endl;
		cout <<  setw(37) << left << "" << "\t\t [6] Transactions." << endl;
		cout <<  setw(37) << left << "" << "\t\t [7] Manage Users." << endl;
		cout <<  setw(37) << left << "" << "\t\t [8] LoginRegister." << endl;
		cout <<  setw(37) << left << "" << "\t\t [9] Currency Exchange." << endl;
		cout <<  setw(37) << left << "" << "\t\t [10] Logout." << endl;
		cout <<  setw(37) << left << "" << "==========================================\n" << endl;

		_PerformMainMenuOption((enMainMenuOptions)_ReadMainMenuOption());
	}
};

