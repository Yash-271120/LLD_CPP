#include "atm.h"

int main()
{

    // wrong pin
    try
    {
        BankServer *bankServer = new BankServer();
        ATM *atm = new ATM(bankServer);
        atm->WithdrawCash("1111222233334444", 4321, 500);
    }
    catch (BankError &e)
    {
        cout << e.what() << endl;
    }
    catch (...)
    {
        cout << "Some Error Happened" << endl;
    }

    // correct pin but insufficient balance
    try
    {
        BankServer *bankServer = new BankServer();
        ATM *atm = new ATM(bankServer);
        atm->WithdrawCash("1111222233334444", 1234, 1600);
    }
    catch (BankError &e)
    {
        cout << e.what() << endl;
    }
    catch (...)
    {
        cout << "Some Error Happened" << endl;
    }

    // card not found
    try
    {
        BankServer *bankServer = new BankServer();
        ATM *atm = new ATM(bankServer);
        atm->WithdrawCash("0000000000000000", 1234, 500);
    }
    catch (BankError &e)
    {
        cout << e.what() << endl;
    }
    catch (...)
    {
        cout << "Some Error Happened" << endl;
    }

    // positive test
    try
    {
        BankServer *bankServer = new BankServer();
        ATM *atm = new ATM(bankServer);
        atm->InquireBalance("5555666677778888", 5678);
        atm->WithdrawCash("5555666677778888", 5678, 200);
        atm->InquireBalance("5555666677778888", 5678);
    }
    catch (BankError &e)
    {
        cout << e.what() << endl;
    }
    catch (...)
    {
        cout << "Some Error Happened" << endl;
    }
}