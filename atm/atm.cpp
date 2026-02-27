#include <bits/stdc++.h>
#include "atm.h"

using namespace std;

ATM::ATM(BankServer *bankServer)
{
    this->bankServer = bankServer;
};

void ATM::WithdrawCash(string cardNumber, int pin, int amount)
{
    this->bankServer->WithDrawBalanceFromCard(cardNumber, pin, amount);
}

void ATM::InquireBalance(string cardNumber, int pin)
{
    this->bankServer->GetBalanceFromCard(cardNumber, pin);
}

void ATM::DepositCash(string cardNumber, int pin, int amount)
{
    this->bankServer->DepositBalanceFromCard(cardNumber, pin, amount);
}
