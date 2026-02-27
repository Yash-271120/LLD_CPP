#include <bits/stdc++.h>
#include "bankServer.h"

using namespace std;

class ATM
{
    BankServer *bankServer;

public:
    ATM(BankServer *bankServer);
    void WithdrawCash(string cardNumber, int pin, int amount);
    void InquireBalance(string cardNumber, int pin);
    void DepositCash(string cardNumber, int pin, int amount);
};