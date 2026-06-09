#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculaterScreen.h"

using namespace std;

class clsCurrencyExchangeMainScreen : protected clsScreen
{

private:

	enum enCurrenciesMainMenueOptions
	{
		eListCurrencies = 1,
		eFindCurenncy = 2,
		eUpdateRate = 3,
		eCurrencyCalculater = 4,
		eMainMenue = 5
	};

	static void _ShowCurrenciesListScreen()
	{
		//cout << "\n Currencies List screen will be here ...." << endl;
		clsCurrenciesListScreen::ShowCurrenciesListScreen();
	}

	static void _ShowFindCurrencyScreen()
	{
		//cout << "\n Find Currency Screen will be here.\n";
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}

	static void _ShowUpdateCurrencyRateScreen()
	{
		//cout << "\n Update Rate Log Screen will be here.\n";
		clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
	}

	static void _ShowCurrencyCalculaterScreen()
	{
		//cout << "\n Currency Calculater screen will be here ...." << endl;
		clsCurrencyCalculaterScreen::ShowCurrencyCalculaterScreen();
	}

	static void _GoBackToCurrencyExchangeMenu()
	{
		cout << "\nPress any key to go back to currency exchange menu ...";
		system("pause>0");
		ShowCurrencyExchangeMainMenue();
	}

	static short _ReadCurrencyExchangeMenuOption()
	{
		short Choise;
		cout << setw(37) << left << "" << "Choose what you want to do ? [ 1 - 5 ] : ";
		Choise = clsInputValidate::ReadNumberBetween<short>(1, 5, "Enter a number between 1 to 5 : ");
		return Choise;
	}

	static void _PerformCurrenciesMainMenueOption(enCurrenciesMainMenueOptions CurrencyExchangeMenuOptions)
	{
		switch (CurrencyExchangeMenuOptions)
		{

			case clsCurrencyExchangeMainScreen::eListCurrencies:
			{
				system("cls");
				_ShowCurrenciesListScreen();
				_GoBackToCurrencyExchangeMenu();
				break;
			}

			case clsCurrencyExchangeMainScreen::eFindCurenncy:
			{
				system("cls");
				_ShowFindCurrencyScreen();
				_GoBackToCurrencyExchangeMenu();
				break;
			}

			case clsCurrencyExchangeMainScreen::eUpdateRate:
			{
				system("cls");
				_ShowUpdateCurrencyRateScreen();
				_GoBackToCurrencyExchangeMenu();
				break;
			}

			case clsCurrencyExchangeMainScreen::eCurrencyCalculater:
			{
				system("cls");
				_ShowCurrencyCalculaterScreen();
				_GoBackToCurrencyExchangeMenu();
				break;
			}

			case clsCurrencyExchangeMainScreen::eMainMenue:
			{
				// do nothing here the main screen will handle it 
			}

		}
	}


public:

	static void ShowCurrencyExchangeMainMenue()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pCurrencyExchange))
		{
			return;
			// this will exit the function and it will not open the window
		}

		system("cls");

		_DrawScreenHeader("\t Currency Exchange Screen");

		cout << setw(37) << left << "" << "==========================================\n" << endl;
		cout << setw(37) << left << "" << "\t\t Currency Exchange Menu \n" << endl;
		cout << setw(37) << left << "" << "==========================================" << endl;
		cout << setw(37) << left << "" << "\t\t [1] List Currencies." << endl;
		cout << setw(37) << left << "" << "\t\t [2] Find Currency." << endl;
		cout << setw(37) << left << "" << "\t\t [3] Update Rate." << endl;
		cout << setw(37) << left << "" << "\t\t [4] Currency Calculater. " << endl;
		cout << setw(37) << left << "" << "\t\t [5] Main Menue. " << endl;
		cout << setw(37) << left << "" << "==========================================\n" << endl;

		_PerformCurrenciesMainMenueOption((enCurrenciesMainMenueOptions)_ReadCurrencyExchangeMenuOption());
	}

};



