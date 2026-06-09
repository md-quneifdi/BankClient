#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesSecreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"

class clsTransactionsScreen : protected clsScreen
{

private:
	enum enTransactionsMenuOptions
	{
		eDeposit = 1,
		eWithdraw = 2,
		eTotalBalances = 3,
		eTransfer = 4,
		eTransferLog = 5,
		eShowMainMenu = 6
	};

	static void _ShowDepositScreen()
	{
		//cout << "\n Deposit screen will be here ...." << endl;
		clsDepositScreen::ShowDepositScreen();
	}

	static void _ShowWithdrawScreen()
	{
		//cout << "\n Withdraw screen will be here ...." << endl;
		clsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalancesScreen()
	{
		//cout << "\n Total Balances screen will be here ...." << endl;
		clsTotalBalancesSecreen::ShowTotalBalancesScreen();
	}

	static void _ShowTransferScreen()
	{
		//cout << "\n Transfer Screen will be here.\n";
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLogScreen()
	{
		//cout << "\n Transfer Log Screen will be here.\n";
		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _GoBackToTransactionsMenu()
	{
		cout << "\nPress any key to go back to transactions menu ...";
		system("pause>0");
		ShowTransactionsMenue();
	}

	static short _ReadTransacionsMenuOption()
	{
		short Choise;
		cout << setw(37) << left << "" << "Choose what you want to do ? [ 1 - 6 ] : ";
		Choise = clsInputValidate::ReadNumberBetween<short>(1, 6, "Enter a number between 1 to 6 : ");
		return Choise;
	}

	static void _PerformTransactionsMenuOption(enTransactionsMenuOptions TransactionsMenuOptions)
	{
		switch (TransactionsMenuOptions)
		{
		case eDeposit:
		{
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionsMenu();
			break;
		}

		case eWithdraw:
		{
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionsMenu();
			break;
		}

		case eTotalBalances:
		{
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionsMenu();
			break;
		}

		case eTransfer:
		{
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionsMenu();
			break;
		}

		case eTransferLog:
		{
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionsMenu();
			break;
		}

		case eShowMainMenu:
		{
			// do nothing here the main screen will be called.
		}

		}
	}
	

public:
	
	static void ShowTransactionsMenue()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pTransactions))
		{
			return;
			// this will exit the function and it will not open the window
		}

		system("cls");

		_DrawScreenHeader("\t Transactions Screen");

		cout << setw(37) << left << "" << "==========================================\n" << endl;
		cout << setw(37) << left << "" << "\t\t Transactions Menu Screen \n" << endl;
		cout << setw(37) << left << "" << "==========================================" << endl;
		cout << setw(37) << left << "" << "\t\t [1] Deposit. " << endl;
		cout << setw(37) << left << "" << "\t\t [2] Withdraw. " << endl;
		cout << setw(37) << left << "" << "\t\t [3] Total Balances. " << endl;
		cout << setw(37) << left << "" << "\t\t [4] Transfer. " << endl;
		cout << setw(37) << left << "" << "\t\t [5] Transfer Log. " << endl;
		cout << setw(37) << left << "" << "\t\t [6] Main Menu. " << endl;
		cout << setw(37) << left << "" <<"==========================================\n" << endl;

		_PerformTransactionsMenuOption((enTransactionsMenuOptions)_ReadTransacionsMenuOption());
	}

};

