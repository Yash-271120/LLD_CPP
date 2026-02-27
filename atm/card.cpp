#include <bits/stdc++.h>
#include "card.h"

using namespace std;

Card::Card(string cardNumber, int pin, string accountNumber) : cardNumber(cardNumber), pin(pin), accountNumber(accountNumber) {}
string Card::GetCardNumber() const
{
    return cardNumber;
}

string Card::GetAccountNumber() const
{
    return accountNumber;
}

bool Card::verifyPin(int pin) const
{
    return this->pin == pin;
}