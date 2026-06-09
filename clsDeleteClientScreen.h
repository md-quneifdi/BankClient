#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsDeleteClientScreen : protected clsScreen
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

    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;
            // this will exit the function and it will not open the window
        }

        _DrawScreenHeader("\t Delete Client Screen");

            string AccountNumber = "";

            cout << "\nPlease Enter Client Account Number : ";
            AccountNumber = clsInputValidate::ReadString();

            while (!clsBankClient::IsClientExist(AccountNumber))
            {
                cout << "\nAccount Number Is Not Found, Choose Another One : ";
                AccountNumber = clsInputValidate::ReadString();
            }

            clsBankClient Client1 = clsBankClient::Find(AccountNumber);
            _PrintClient(Client1);

            char Answer = 'n';

            cout << "\nAre you sure you want to delete this client : y/n ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                if (Client1.Delete())
                {
                    cout << "\nClient deleted succesfuly.\n";
                    _PrintClient(Client1);
                }
                else
                {
                    cout << "\nError client was not deleted\n";
                }
            }
     }

};

