#pragma once
#include <iostream>
#include <iomanip> 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransferLogScreen : protected clsScreen
{
private:
	static void _PrintTransferLogRecordLine(clsBankClient::stTransferLogRecord Record)
	{
		cout << setw(8) << "" << "| " << left << setw(23) << Record.DateTime;
		cout << "| " << left << setw(8) << Record.SourceAccountNumber;
		cout << "| " << left << setw(8) << Record.DestinationAccountNumber;
		cout << "| " << left << setw(8) << Record.Amount;
		cout << "| " << left << setw(10) << Record.SrcBalanceAfter;
		cout << "| " << left << setw(10) << Record.DestBalanceAfter;
		cout << "| " << left << setw(8) << Record.UserName;
	}

public:

	static void ShowTransferLogScreen()
	{
        vector <clsBankClient::stTransferLogRecord> vTransferLogRecord = clsBankClient::GetTransferLogList();

        string Title = "\t Transfer Log Screen";
        string SubTitle = "\t   (" + to_string(vTransferLogRecord.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_____________________________________";
            cout << "___________________________________________________\n" << endl;

        cout << setw(8) << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "S.Acct";
        cout << "| " << left << setw(8) << "D.Acct";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "S.Balance";
        cout << "| " << left << setw(10) << "D.Balance";
        cout << "| " << left << setw(8) << "User";

        cout << setw(8) << left << "" << "\n\t_____________________________________";
        cout << "___________________________________________________\n" << endl;

        if (vTransferLogRecord.size() == 0)
        {
            cout << "\t\t\tNo Transfers Avilable In The System!" << endl;
        }
        else
        {
            for (clsBankClient::stTransferLogRecord Record : vTransferLogRecord) // for each Record Object in the vector.
            {
                _PrintTransferLogRecordLine(Record);
                cout << endl;
            }
        }

        cout << setw(8) << left << "" << "\n\t_____________________________________";
        cout << "___________________________________________________\n" << endl;
	}
};

