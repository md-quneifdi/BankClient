#pragma once
#include <iostream>
#include <iomanip> 
#include  "clsUser.h"
#include  "clsScreen.h"


class clsLoginRegisterScreen : protected clsScreen
{
private:

	static void _PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord Record)
	{
		cout << setw(25) << "" << "| " << left << setw(25) << Record.DateTime;
		cout << "| " << left << setw(15) << Record.UserName;
		cout << "| " << left << setw(15) << Record.Password;
		cout << "| " << left << setw(10) << Record.Permissions;
	}

public:

	static void ShowLoginRegisterScreen()
	{
        if (!CheckAccessRights(clsUser::enPermissions::pShowLogInRegister))
        {
            return;
            // this will exit the function and it will not open the window
        }

        vector <clsUser::stLoginRegisterRecord> vLoginRegisterRecord = clsUser::GetLoginRegisterList();

        string Title = "\t  Login Register List Screen";
        string SubTitle = "\t   (" + to_string(vLoginRegisterRecord.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << ""
            << "\t\t___________________________________________________________________________\n" << endl;

        cout << setw(25) << "" << "| " << left << setw(25) << "Date/Time";
        cout << "| " << left << setw(15) << "User Name";
        cout << "| " << left << setw(15) << "Password";
        cout << "| " << left << setw(10) << "Permission";

        cout << endl << setw(8) << left << ""
            << "\t\t___________________________________________________________________________\n" << endl;

        if (vLoginRegisterRecord.size() == 0)
        {
            cout << "\t\t\tNo Logins Avilable In The System!" << endl;
        }
        else
        {
            for (clsUser::stLoginRegisterRecord Record : vLoginRegisterRecord) // for each Record Object in the vector.
            {
                _PrintLoginRegisterRecordLine(Record);
                cout << endl;
            }
        }

        cout << setw(8) << left << ""
            << "\t\t___________________________________________________________________________\n" << endl;

	}
};
