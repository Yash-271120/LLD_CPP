#include "bankServer.h"

BankError::BankError(string message) : message(message) {};
const char *BankError::what()
{
    return message.c_str();
}

BankServer::BankServer()
{
    // Create some accounts and cards for testing
    Account *account1 = new Account("Alice", "1234567890", 1000);
    Account *account2 = new Account("Bob", "0987654321", 500);

    Card *card1 = new Card("1111222233334444", 1234, "1234567890");
    Card *card2 = new Card("5555666677778888", 5678, "0987654321");

    // Add accounts and cards to the database
    accountDB[account1->GetAccountNumber()] = account1;
    accountDB[account2->GetAccountNumber()] = account2;

    cardDB[card1->GetCardNumber()] = card1;
    cardDB[card2->GetCardNumber()] = card2;
}

void BankServer::WithDrawBalance(string accountNumber, int balance)
{
    if (accountDB.count(accountNumber) == 0)
    {
        throw BankError("Account Not found!");
    }

    Account *accountPtr = accountDB[accountNumber];
    if (accountPtr->GetBalance() < balance)
    {
        throw BankError("Insufficient Balance");
    }

    accountPtr->WithDraw(balance);
    cout << "Balance Withdrawn SuccessFully" << endl;
}

void BankServer::DepositBalance(string accountNumber, int balance)
{
    if (accountDB.count(accountNumber) == 0)
    {
        throw BankError("Account Not found!");
    }

    Account *accountPtr = accountDB[accountNumber];

    accountPtr->Deposit(balance);

    cout << "Balance Deposited SuccessFully" << endl;
}

void BankServer::WithDrawBalanceFromCard(string cardNumber, int pin, int balance)
{
    if (cardDB.count(cardNumber) == 0)
    {
        throw BankError("Card Not found!");
    }

    Card *cardPtr = cardDB[cardNumber];

    bool verified = cardPtr->verifyPin(pin);

    if (!verified)
    {
        throw BankError("Wrong pin");
    }

    string associatedAccountNumber = cardPtr->GetAccountNumber();

    this->WithDrawBalance(associatedAccountNumber, balance);
}

void BankServer::DepositBalanceFromCard(string cardNumber, int pin, int balance)
{
    if (cardDB.count(cardNumber) == 0)
    {
        throw BankError("Card Not found!");
    }

    Card *cardPtr = cardDB[cardNumber];

    bool verified = cardPtr->verifyPin(pin);

    if (!verified)
    {
        throw BankError("Wrong pin");
    }

    string associatedAccountNumber = cardPtr->GetAccountNumber();

    this->DepositBalance(associatedAccountNumber, balance);
}

void BankServer::GetBalanceFromCard(string cardNumber, int pin)
{
    if (cardDB.count(cardNumber) == 0)
    {
        throw BankError("Card Not found!");
    }

    Card *cardPtr = cardDB[cardNumber];

    bool verified = cardPtr->verifyPin(pin);

    if (!verified)
    {
        throw BankError("Wrong pin");
    }

    string associatedAccountNumber = cardPtr->GetAccountNumber();

    int balance = this->GetBalance(associatedAccountNumber);

    cout << "Balance is: " << balance << endl;
}

int BankServer::GetBalance(string accountNumber)
{
    if (accountDB.count(accountNumber) == 0)
    {
        throw BankError("Account Not found!");
    }

    Account *accountPtr = accountDB[accountNumber];

    return accountPtr->GetBalance();
}