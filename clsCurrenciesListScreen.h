
#pragma once
#include <iostream>
#include <iomanip> 
#include  "clsUser.h"
#include  "clsScreen.h"
#include  "clsCurrency.h"


class clsCurrenciesListScreen : protected clsScreen
{
private:

    static void _PrintCurrencyRecordLine(clsCurrency Currency)
    {
        cout << setw(18) << "" << "| " << left << setw(30) << Currency.Country();
        cout << "| " << left << setw(8) << Currency.CurrencyCode();
        cout << "| " << left << setw(40) << Currency.CurrencyName();
        cout << "| " << left << setw(10) << Currency.Rate();
    }

public:

    static void ShowCurrenciesListScreen()
    {
        vector <clsCurrency> vCurrencys = clsCurrency::GetCurrenciesList();

        string Title = "\t  Currencies List Screen";
        string SubTitle = "\t   (" + to_string(vCurrencys.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\t______________________________________________";
        cout << "___________________________________________________\n" << endl; 

        cout << setw(18) << "" << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(8) << "Code";
        cout << "| " << left << setw(40) << "Currency Name";
        cout << "| " << left << setw(10) << "Rate(1$)";

        cout <<  endl << setw(8) << left << "" << "\t______________________________________________";
        cout << "___________________________________________________\n" << endl;

        if (vCurrencys.size() == 0)
        {
            cout << "\t\t\tNo Currencies Avilable In The System!" << endl;
        }
        else
        {
            for (clsCurrency Currency : vCurrencys)
            {
                _PrintCurrencyRecordLine(Currency);
                cout << endl;
            }
        }

        cout << setw(8) << left << "" << "\t______________________________________________";
        cout << "___________________________________________________\n" << endl;
    }
};

