#include <bits/stdc++.h>

using namespace std;

void worker(char symbol)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> delay(0, 2000); // microseconds

    for (int i = 0; i < 50; i++)
    {
        cout << symbol;

        // random tiny sleep → forces scheduler to switch threads
        this_thread::sleep_for(chrono::microseconds(10000));
    }
}

int main()
{
    thread t1(worker, '+');
    thread t2(worker, '-');

    t1.join();
    t2.join();

    cout << "\nDone\n";
}