#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "\nEnter First Name : ";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter Last Name : ";
        Client.LastName = clsInputValidate::ReadString();
    
        cout << "\nEnter Email : ";
        Client.Email = clsInputValidate::ReadString();
    
        cout << "\nEnter Phone : ";
        Client.Phone = clsInputValidate::ReadString();
    
        cout << "\nEnter PinCode : ";
        Client.PinCode = clsInputValidate::ReadString();
    
        cout << "\nEnter Account Balance : ";
        Client.AccountBalance = clsInputValidate::ReadNumber<float>();

    }

    // No UI Related code inside object.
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

   static void ShowAddNewClientScreen()
    {
       if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
       {
           return;
           // this will exit the function and it will not open the window
       }

        string AccountNumber = "";

        _DrawScreenHeader("\t  Add New Client Screen");

        cout << "\nPlease Enter Account Number : ";
        AccountNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number Is Already Used, Choose Another One : ";
            AccountNumber = clsInputValidate::ReadString();
        }


        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult;

        // Its check the state of the mode to decide what to do next
        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClient::svSucceeded:
        {
            cout << "\Client Added Successfully :-) \n";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClient::svFaildEmptyObject:
        {
            cout << "\nError account was not saved because it's empty :-( \n";
            break;
        }
        case clsBankClient::svFaildAccountNumberExists:
        {
            cout << "\nError account was not saved because Account Number Already Exists :-( \n";
            break;
        }

        }

    }

};

