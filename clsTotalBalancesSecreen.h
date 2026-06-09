#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTotalBalancesSecreen : protected clsScreen
{
private:
    static void _PrintClientRecordBalanceLine(clsBankClient Client)
    {
        cout << setw(25) << "" << "| " << left << setw(20) << Client.AccountNumber();
        cout << "| " << left << setw(40) << Client.FullName();
        cout << "| " << left << setw(12) << Client.AccountBalance;
    }

public:

	static void ShowTotalBalancesScreen()
	{
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

		string Title = "\t  Total Balances Screen";
        string SubTitle = "\t   (" + to_string(vClients.size()) + ") Clients(s).";

		_DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << ""
            << "\t\t___________________________________________________________________________\n" << endl;

        cout << setw(25) << "" << "| " << left << setw(20) << "Account Number";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";

        cout << endl << setw(8) << left << ""
            << "\t\t___________________________________________________________________________\n" << endl;

        double TotalBalances = clsBankClient::GetTotalBalances();

        if (vClients.size() == 0)
        {
            cout << "\t\t\tNo Client Avilable In The System!" << endl;
        }
        else
        {
            for (clsBankClient Client : vClients) // for each Client Object in the vector.
            {
                _PrintClientRecordBalanceLine(Client);
                cout << endl;
            }
        }

        cout << setw(8) << left << "" 
            << "\t\t___________________________________________________________________________\n" << endl;
        

        cout << setw(20) << "" << "\t\t\t\t Total Balances : " << TotalBalances << endl;
        cout << setw(15) << "" << "\t\t\t\t\t ( " << clsUtil::NumberToText(TotalBalances) << " )" << endl;

	}
};

