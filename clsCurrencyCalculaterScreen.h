#pragma once
#include <iostream>
#include  "clsScreen.h"
#include  "clsCurrency.h"
#include  "clsInputValidate.h"

class clsCurrencyCalculaterScreen : protected clsScreen
{
private:

   static float _ReadAmount()
    {
        float Amount = 0;
        cout << "\nEnter Amount To Exchange : ";
        cin >> Amount;
        return Amount;
    }

    static clsCurrency _GetCurrncy(string Message)
    {
        string CurrencyCode = "";
        cout << Message;
        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency is not found, Choose another one : ";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return Currency;
    }

    static void _PrintCurrencyCard(clsCurrency Currency1, string Title = "Currency Card")
    {
        cout << "\n" << Title << endl;
        cout << "\n___________________";
        cout << "\nCountry     : " << Currency1.Country();
        cout << "\nCode        : " << Currency1.CurrencyCode();
        cout << "\nName        : " << Currency1.CurrencyName();
        cout << "\nRate(1$) =  : " << Currency1.Rate();
        cout << "\n___________________\n";
    }

    static void _PrintCalculationsResults(float Amount, clsCurrency Currency1,
        clsCurrency Currency2)
    {
        _PrintCurrencyCard(Currency1, "Convert From :");

        float AmountInUSD = Currency1.ConvertToUSD(Amount);

        cout << Amount << " " << Currency1.CurrencyCode() << " = " << AmountInUSD << " USD\n";

        if (Currency2.CurrencyCode() == "USD")
        {
            return;
        }

        cout << "\nConverting from USD to :\n";

        _PrintCurrencyCard(Currency2, "To :");

        float AmountInCurrncy2 = Currency1.ConvertToOtherCurrency(Amount, Currency2);

        cout << Amount << " " << Currency1.CurrencyCode() << " = "
            << AmountInCurrncy2 << " " << Currency2.CurrencyCode() << endl;
    }
    
public:

    static void ShowCurrencyCalculaterScreen()
    {
        char Continue = 'y';

        while (Continue == 'y' || Continue == 'Y')
        {
            system("cls");

            _DrawScreenHeader("\t Currency Calculater Screen");

            clsCurrency CurrencyFrom = _GetCurrncy("\nPlease Enter Currency1 Code : ");
            clsCurrency CurrencyTo = _GetCurrncy("\nPlease Enter Currency2 Code : ");

            float Amount = _ReadAmount();

            _PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);

            cout << "\nDo you want to perform another calculation y/n? ";
            cin >> Continue;

        }

    }

};

