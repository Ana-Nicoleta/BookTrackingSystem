#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Book.h"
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

    string getEmail() const;
    string getUser() const;


    virtual string getType() const = 0;
    virtual void createAppAccount(const vector<Account*> accounts,vector<Book*> books) =0;
    virtual Account* login(const vector<Account*> accounts)=0;
    virtual void viewProfile()=0;
};