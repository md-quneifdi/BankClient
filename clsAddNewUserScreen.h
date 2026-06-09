#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
#include "clsUtil.h"

using namespace std;

 class clsAddNewUserScreen : protected clsScreen
 {
   static int _ReadPermissionsToSet()
        {
            int Permissions = 0;
            char Answer = 'n';

            cout << "\nDo you want to give full access: y/n ? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                return -1;
            }

            cout << "\nDo you want to give access to : \n";

            cout << "\nShow Client List : y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pListClients;
            }

            cout << "\nAdd New Client: y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pAddNewClient;
            }

            cout << "\nDelete Client: y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pDeleteClient;
            }

            cout << "\nUpdate Client: y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pUpdateClients;
            }

            cout << "\nFind Client: y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pFindClient;
            }

            cout << "\nShow Transactions: y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pTransactions;
            }

            cout << "\nManage Users : y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pManageUsers;
            }

            cout << "\nShow Login Register ? : y/n? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pShowLogInRegister;
            }

            return Permissions;
        }

   static void _ReadUserInfo(clsUser& User)
        {
            cout << "\nEnter First Name : ";
            User.FirstName = clsInputValidate::ReadString();

            cout << "\nEnter Last Name : ";
            User.LastName = clsInputValidate::ReadString();

            cout << "\nEnter Email : ";
            User.Email = clsInputValidate::ReadString();

            cout << "\nEnter Phone : ";
            User.Phone = clsInputValidate::ReadString();

            cout << "\nEnter Password : ";
            User.Password = clsInputValidate::ReadString();

            cout << "\nEnter User Permissions : ";
            User.Permissions = _ReadPermissionsToSet();

        }

   static void _PrintUser(clsUser User)
        {
            cout << "\nUser Card :";
            cout << "\n___________________";
            cout << "\nFirstName   : " << User.FirstName;
            cout << "\nLastName    : " << User.LastName;
            cout << "\nFull Name   : " << User.FullName();
            cout << "\nEmail       : " << User.Email;
            cout << "\nPhone       : " << User.Phone;
            cout << "\nUser Name   : " << User.UserName;
            cout << "\nPassword    : " << User.Password;
            cout << "\nPermissions : " << User.Permissions;
            cout << "\n___________________\n";
        }

   public:

   static void ShowAddNewUserScreen()
   {
       _DrawScreenHeader("\t  Add New User Screen");

       string UserName = "";

       cout << "\nPlease Enter User Name : ";
       UserName = clsInputValidate::ReadString();

       while (clsUser::IsUserExist(UserName))
       {
           cout << "\nUser Name Is Already Used, Choose Another One : ";
           UserName = clsInputValidate::ReadString();
       }

       clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

       _ReadUserInfo(NewUser);

       clsUser::enSaveResults SaveResult;

       // Its check the state of the mode to decide what to do next
       SaveResult = NewUser.Save();

       switch (SaveResult)
       {
       case clsUser::svSucceeded:
       {
           cout << "\nUser Added Successfully.\n";
           _PrintUser(NewUser);
           break;
       }
       case clsUser::svFaildEmptyObject:
       {
           cout << "\nError User was not saved because it's empty!\n";
           break;
       }
       case clsUser::svFaildUserExists:
       {
           cout << "\nError User was not saved because UserName is Used! \n";
           break;
       }

       }

   }

 };


