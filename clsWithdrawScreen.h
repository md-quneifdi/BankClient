#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsWithdrawScreen : protected clsScreen
{
private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
    }

public:

    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t   Withdraw Screen");

        string AccountNumber = "";

        cout << "\nPlease Enter Client Account Number : ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount with [ " << AccountNumber << " ] does not exist. " << endl;
            cout << "\nPlease enter account number : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);

        double Amount = 0;
        cout << "\nPlease enter withdraw amount : ";
        Amount = clsInputValidate::ReadNumber<double>();

        char Answer = 'n';

        cout << "\nAre you sure you want to perform this transaction : y/n ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (Client1.Withdraw(Amount))
            {
                cout << "\nAmount withdrew successfully." << endl;
                cout << "\nNew balance is : " << Client1.AccountBalance << endl;
            }
            else
            {
                cout << "\nCan not withdraw, Insuffecient Balance! " << endl;
                cout << "\nAmount to withdraw is : " << Amount << endl;
                cout << "\nYour Balance is : " << Client1.AccountBalance << endl;
            }
        }
        else
        {
            cout << "\nOperation was cancelled!" << endl;
        }
    }
};

