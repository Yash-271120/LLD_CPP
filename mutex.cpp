#include<bits/stdc++.h>

using namespace std;

mutex carMutex;

void driveCar(string driverName){
    unique_lock<mutex> carLock(carMutex, defer_lock);
    carLock.lock();
    cout<<driverName<<" is driving the car!!"<<endl;
    this_thread::sleep_for(chrono::seconds(3));
    cout<<driverName<<" is done driving!!"<<endl;
    carLock.unlock();
}

int main(){
    thread worker1(driveCar, "Yash");
    thread worker2(driveCar, "Aditya");

    worker1.join();
    worker2.join();
    return 0;
}