#pragma once
#include <string>
#include <vector>
#include <iostream>
using namespace std;

class Account {
protected:
    string email;
    string password;
    string username;
    int id;
    static int noAccounts;
public:
    Account();
    Account(string username,string email,string password);
    Account(const Account& obj);
    Account& operator=(const Account& obj);
    virtual ~Account();

    friend istream& operator>>(istream& in,Account& obj);
    friend ostream& operator<<(ostream& out, const Account& obj);

    virtual void serializare(ostream& out) const;
    virtual void deserializare(istream& in) ;

    virtual string getType() const = 0;
};