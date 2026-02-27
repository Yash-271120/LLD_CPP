#include <bits/stdc++.h>

using namespace std;

class Card
{
    string cardNumber;
    string accountNumber;
    int pin;

public:
    Card(string cardNumber, int pin, string accountNumber);
    string GetCardNumber() const;
    string GetAccountNumber() const;
    bool verifyPin(int pin) const;
};