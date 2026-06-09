#pragma once
#include <iostream>
#include <iomanip> 
#include  "clsUser.h"
#include  "clsScreen.h"
#include  "clsCurrency.h"
#include  "clsInputValidate.h"

class clsUpdateCurrencyRateScreen : protected clsScreen
{
private:

    static float _ReadRate()
    {
        cout << "\nEnter New Rate : ";
        float NewRate = 0;
        NewRate = clsInputValidate::ReadNumber<float>();
        return NewRate;
    }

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

public:
    static void ShowUpdateCurrencyRateScreen()
    {
        _DrawScreenHeader("\t Update Rate Screen");

        cout << "\nPlease Enter Currency Code : ";
        string CurrencyCode = "";
        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency is not found, Choose another one : ";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _PrintCurrency(Currency);

        cout << "\nDo you sure you want to update the rate of this currency y/n? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\nUpdate Currency Rate : ";
            cout << "\n___________________\n";

            Currency.UpdateRate(_ReadRate());

            cout << "\nCurrency Rate Updated Successfully." << endl;
            _PrintCurrency(Currency);

        }
        else
        {
            cout << "\nOperation Was Cancelled" << endl;
        }
    }
};

