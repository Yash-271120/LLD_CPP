#include <bits/stdc++.h>

using namespace std;

class Account {
    string _accountHolder;
    int _balance;
    string _accountNumber;

    public:
     Account(string accountHolder, string accountNumber, int balance);
     int GetBalance() const;
     string GetAccountNumber() const;
     void WithDraw(int balance);
     void Deposit(int balance);
};