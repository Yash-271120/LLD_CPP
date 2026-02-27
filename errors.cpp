#include <bits/stdc++.h>

using namespace std;

class MyError : public exception
{
    string name;
    int status_code;
    string message;

public:
    MyError(string name, int status_code) : name(name), status_code(status_code)
    {
        message = "Error Happened with Name: " + name +
                  " and Status Code " + to_string(status_code);
    }
    void PrintError()
    {
        cout << "Error Happened with Name: " << name << " and Status Code" << status_code << endl;
    }

    const char *what() const noexcept
    {
        return message.c_str();
    }
};

class Printer
{
    int _available_paper;

public:
    Printer(int available_paper)
    {
        this->_available_paper = available_paper;
    }

    void Print(string txt)
    {
        int requiredPaper = txt.size() / 10;

        if (requiredPaper > this->_available_paper)
        {
            // errr
            throw MyError("No Paper", 500);
        }

        cout << "Printing......" << endl;
        this->_available_paper -= requiredPaper;
    }
};

int main()
{
    Printer p1(2);

    try
    {
        p1.Print("fsadfgadwsfdasfasdfaS");
        p1.Print("fsadfgadwsfdasfasdf");
        p1.Print("fsadfgadwsfdasfasdf");
        p1.Print("fsadfgadwsfdasfasdf");
        p1.Print("fsadfgadwsfdasfasdf");
    }
    catch (const exception &e)
    {
        cout<<e.what()<<endl;
    }
    catch (...)
    {
        cout << "Exeption Happend!";
    }
}