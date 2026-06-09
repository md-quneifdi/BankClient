#pragma once
#include <iostream>
#include <iomanip> 
#include  "clsUser.h"
#include  "clsScreen.h"
#include  "clsCurrency.h"
#include  "clsInputValidate.h"


class clsFindCurrencyScreen : protected clsScreen
{
private:

    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\nCurrency Card :";
        cout << "\n___________________";
        cout << "\nCountry     : " << Currency.Country();
        cout << "\nCode        : " << Currency.CurrencyCode();
        cout << "\nName        : " << Currency.CurrencyName();
        cout << "\nRate(1$) =  : " << Currency.Rate();
        cout << "\n___________________\n";
    }

    static void _ShowResults(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\nCurrency Found. " << endl;
            _PrintCurrency(Currency);
        }
        else
        {
            cout << "\nCurrency Was Not Found!" << endl;
        }
    }

public:

    static void ShowFindCurrencyScreen()
    {

        _DrawScreenHeader("\t Find Currency Screen");

        cout << "\nFind by : [1] Code or [2] Country ? ";
        short Answer = 1;

        cin >> Answer;

        if (Answer == 1)
        {
            string CurrencyCode = "";
            cout << "\nPlease Enter Currency Code : ";
            CurrencyCode = clsInputValidate::ReadString();
            clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
            _ShowResults(Currency);
        }
        else
        {
            string Country = "";
            cout << "\nPlease Enter Country Name : ";
            Country = clsInputValidate::ReadString();
            clsCurrency Currency = clsCurrency::FindByCountry(Country);
            _ShowResults(Currency);
        }
    }
};

