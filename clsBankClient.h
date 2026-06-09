#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsUtil.h"
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

class clsBankClient : public clsPerson
{
private:

	enum enMode  {EmptyMode = 0, UpdateMode = 1, AddNewMode = 2};

	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;

	
	static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
	{
		vector <string> vClientData;

		vClientData = clsString::Split(Line, Seperator);

		// its return an object
		return clsBankClient(enMode::UpdateMode,vClientData[0], vClientData[1],
			vClientData[2], vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}

	static vector <clsBankClient> _LoadClientsDataFromFile()
	{
		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in); // read Mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);

				vClients.push_back(Client);
			}

			MyFile.close();
			return vClients;
		}

	}

	static clsBankClient  _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	
	static string _ConvertClientObjectToLine(clsBankClient Client,string Seperator = "#//#")
	{
		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);
		
		return stClientRecord;
	}
	
	static void _SaveCleintsDateToFile(vector <clsBankClient> vClients)
	{

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out); // overwrite Mode

		string DataLine;

		if (MyFile.is_open())
		{
			for (clsBankClient C : vClients)
			{
				if (C.MarkedForDeleted() == false)
				{
					// we only write records that are not marked for delete
					DataLine = _ConvertClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}

			MyFile.close();
		}

	}

	void _Update()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients ) // for each statement
		{
			if (C.AccountNumber() == AccountNumber()) // the second one is belongs to the current object.
			{
				C = *this;
				break;
			}
		}

		_SaveCleintsDateToFile(_vClients);
	}

	 void _AddNew()
	{
		 _AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

	void _AddDataLineToFile(string stDataLine)
	{
		 fstream MyFile;
		 MyFile.open("Clients.txt", ios::out | ios::app); // add line mode 

		 if (MyFile.is_open())
		 {
			 MyFile << stDataLine << endl;

			 MyFile.close();
		 }
	}

	string _PrepareTransferLogRecord(float Amount, clsBankClient DestinationClient,
		string UserName, string Seperator = "#//#")
	{
		string TransferLogRecord = "";

		TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
		TransferLogRecord += AccountNumber() + Seperator;
		TransferLogRecord += DestinationClient.AccountNumber() + Seperator;
		TransferLogRecord += to_string(Amount) + Seperator;
		TransferLogRecord += to_string(AccountBalance) + Seperator;
		TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
		TransferLogRecord += UserName;

		return  TransferLogRecord;
	}

	void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName)
	{
		string stDataLine = _PrepareTransferLogRecord(Amount , DestinationClient, UserName);


		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << stDataLine << endl;

			MyFile.close();
		}
	}


	struct stTransferLogRecord;

	static stTransferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
	{
		stTransferLogRecord TransferLogRecord;

		vector <string> vTransferLogDataLine = clsString::Split(Line, Seperator);

		TransferLogRecord.DateTime = vTransferLogDataLine[0];
		TransferLogRecord.SourceAccountNumber = vTransferLogDataLine[1];
		TransferLogRecord.DestinationAccountNumber = vTransferLogDataLine[2];
		TransferLogRecord.Amount = stof(vTransferLogDataLine[3]);
		TransferLogRecord.SrcBalanceAfter = stof(vTransferLogDataLine[4]);
		TransferLogRecord.DestBalanceAfter = stof(vTransferLogDataLine[5]);
		TransferLogRecord.UserName = vTransferLogDataLine[6];

		return TransferLogRecord;
	}

public:

	struct stTransferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float SrcBalanceAfter;
		float DestBalanceAfter;
		string UserName;
	};

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string AccountNumber, string PinCode, float Balance)
		: clsPerson( FirstName,  LastName,  Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = Balance;
	}

	bool IsEmpty()
	{
		return ( _Mode == enMode::EmptyMode );
	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetPinCode( string PinCode)
	{
		_PinCode = PinCode;
	}
	
	string GetPinCode()
	{
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;
	
	void SetAccountBalance( float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}
	
	float GetAccountBalance()
	{
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	bool MarkedForDeleted()
	{
		return _MarkedForDelete;
	}

	static clsBankClient Find(string AccountNumber)
	{

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in); // read mode.

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.AccountNumber() == AccountNumber)
				{
					MyFile.close();
					return  Client;
				}
			}

			MyFile.close();
		}

		return _GetEmptyClientObject();
	}
	
	static clsBankClient Find(string AccountNumber, string PinCode)
	{

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in); // read mode.

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
				{
					MyFile.close();
					return  Client;
				}
			}

			MyFile.close();
		}

		return _GetEmptyClientObject();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 3  };

	enSaveResults Save()
	{
		switch (_Mode)
		{
			case clsBankClient::EmptyMode:
			{
				if (IsEmpty())
				{
					return enSaveResults::svFaildEmptyObject;
				}
			}

			case clsBankClient::UpdateMode:
			{
				_Update();
				return enSaveResults::svSucceeded;
			}

			case clsBankClient::AddNewMode:
			{
				// This will add new record to file or database
				if (clsBankClient::IsClientExist(_AccountNumber))
				{
					return enSaveResults::svFaildAccountNumberExists;
				}
				else
				{
					_AddNew();

					// We need to set the mode to update mode after add new ( to preventing duplication )
					_Mode = enMode::UpdateMode;
					return enSaveResults::svSucceeded;
				}
			}
		}
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for(clsBankClient& C : _vClients)
		{
			if (C.AccountNumber() == AccountNumber())
			{
				C._MarkedForDelete = true;
				break;
			}
		}

		_SaveCleintsDateToFile(_vClients);

		*this = _GetEmptyClientObject();

		return true;

	}

	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}

	static double GetTotalBalances()
	{

		vector <clsBankClient> vClients =  GetClientsList();

		double TotalBalances = 0;

		if (vClients.size() != 0)
		{
			for (clsBankClient C : vClients) 
			{
				TotalBalances += C.AccountBalance;
			}
		}

		return TotalBalances;
	}

	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{
		// to protect the object from inside by validation.
		if (Amount > _AccountBalance )
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
			return true;
		}
	}

	bool Transfer(float Amount, clsBankClient& DestinationClient, string UserName)
	{
		if (Amount > AccountBalance )
		{
			return false;
		}

		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_RegisterTransferLog(Amount, DestinationClient, UserName);
		return true;
	}

	static vector <stTransferLogRecord> GetTransferLogList()
	{
		vector <stTransferLogRecord> vTransferLogRecord;

		fstream MyFile;

		MyFile.open("TransferLog.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;

			stTransferLogRecord TransferRecord;

			while (getline(MyFile, Line))
			{
				TransferRecord = _ConvertTransferLogLineToRecord(Line);

				vTransferLogRecord.push_back(TransferRecord);
			}

			MyFile.close();
		}

		return vTransferLogRecord;
	}

};

