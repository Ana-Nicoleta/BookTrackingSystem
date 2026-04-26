#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Account.h"
#include "Book.h"
using namespace std;
class User:public Account {
    Book currentBook;
    vector<Book> read;
    int noBooksRead;
    vector<Book> wantToRead;
    int noBooksToRead;
    int goal;
public:
    User();
    User(string username, string email, string password,Book currentBook,int noBooksRead, vector <Book> read,int noBooksToRead, vector<Book> wantToRead,int goal);
    User(string username, string email, string password);
    User(const User& obj);
    User& operator=(const User& obj);
    ~User() override;

    friend istream& operator>>(istream& in, User& obj);
    friend ostream& operator<<(ostream& in, const User& obj);

    void serializare(ostream& out) const;
    void deserializare(istream& in) ;

    string getType() const;
    string getPassword() const;
    string getUsername() const;

    void createAppAccount(const vector<Account*> accounts,vector<Book*> books);
    Account* login(const vector<Account*> accounts);
    void addBookToWTR(const vector<Book*> boopossibleBooks) ;
    void updateCurrentBook(const vector<Book*> possibleBooks);
    void addBookToR(const vector<Book*> possibleBooks);
    void viewProfile();
};