#include <bits/stdc++.h>
#include "account.h"

using namespace std;

Account::Account(string holder, string number, int balance) : _accountHolder(holder), _accountNumber(number), _balance(balance) {}
int Account::GetBalance() const { return _balance; }
string Account::GetAccountNumber() const
{
    return _accountNumber;
}

void Account::WithDraw(int balance)
{
    this->_balance-=balance;
}

void Account::Deposit(int balance)
{
    this->_balance+=balance;
}