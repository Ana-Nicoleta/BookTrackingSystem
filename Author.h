#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Account.h"
using namespace std;

class Book;
class Author : public Account {
    string fullname;
    string bio;
    int noBooks;
    vector<Book> collection;
public:
    Author();
    Author(string fullname,string bio,int noBooks, vector<Book> collection, const string& email,const string& password,const string& username);
    Author(const Author& obj);
    Author& operator=(const Author& obj);
    ~Author() override;

    friend istream& operator>>(istream& in, Author& obj);
    friend ostream& operator<<(ostream& out, const Author& obj);

    void serializare(ostream& out) const override;
    void deserializare(istream& in) override;

    string getfullname() const;
    void setfullname(string fullname);
    string getType() const;
    string getPassword() const;
    string getUsername() const;
    vector<Book> getCollection()const;

    void addNewBook(vector <Book*> books);
    void addBook(vector <Book*> books);
    void createAppAccount(const vector<Account*> accounts,vector <Book*> books);
    Account* login(const vector<Account*> accounts);
    void viewProfile();

};