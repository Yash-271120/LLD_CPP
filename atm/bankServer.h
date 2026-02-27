#include <bits/stdc++.h>
#include "account.h"
#include "card.h"

using namespace std;

class BankError : public exception
{
    string message;
public:
    BankError(string message);
    const char *what();
};

class BankServer
{
    map<string, Card *> cardDB;
    map<string, Account *> accountDB;

    
    void WithDrawBalance(string accountNumber, int balance);
    void DepositBalance(string accountNumber, int balance);
    int GetBalance(string accountNumber);

public:
    BankServer();
    void WithDrawBalanceFromCard(string cardNumber, int pin, int balance);
    void DepositBalanceFromCard(string cardNumber, int pin, int balance);
    void GetBalanceFromCard(string cardNumber, int pin);
};