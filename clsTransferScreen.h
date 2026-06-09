#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransferScreen : protected clsScreen
{
private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
    }

    static string _ReadAccountNumber(string Message)
    {
        string AccountNumber = "";

        cout << Message;
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount with [ " << AccountNumber << " ] does not exist. " << endl;
            cout << "\nPlease enter account number : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        return AccountNumber;
    }

    static float _ReadAmount(clsBankClient SourceClient)
    {
        float Amount;

        cout << "\nEnter Transfer Amount : ";

        Amount = clsInputValidate::ReadNumber<float>();

        while (Amount > SourceClient.AccountBalance)
        {
            cout << "\nAmount Exceeds the available balance ,Enter another one : ";
            Amount = clsInputValidate::ReadNumber<float>();
        }

        return Amount;
    }

public:

	static void ShowTransferScreen()
	{
		_DrawScreenHeader("\t Transfer Screen");

        string Message = "";

        Message = "\nPlease Enter Account Number To Transfer From : ";
        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber(Message));
        _PrintClient(SourceClient);

        Message = "\nPlease Enter Account Number To Transfer To : ";
        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber(Message));
        _PrintClient(DestinationClient);

        float Amount = _ReadAmount(SourceClient);

        char Answer = 'n';

        cout << "\nAre you sure you want to perform this transaction : y/n ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.UserName))
                cout << "\nTransfer done successfully.\n";
            else
                cout << "\nTransfer Faild!\n";
        }
        else
        {
            cout << "\nOperation was cancelled!" << endl;
        }

        _PrintClient(SourceClient);
        _PrintClient(DestinationClient);

	}
};

