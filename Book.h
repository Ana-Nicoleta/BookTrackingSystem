#pragma once
#include <string>
#include<vector>
#include <iostream>
using namespace std;

class Book {
    string title;
    string author;
    string genre;
    string description;
    double averageRating;
public:
    Book();
    Book(string title, string author,string genre, string description, double averageRating);
    Book(const Book& obj);
    Book& operator=(const Book& obj);
    ~Book();

    friend istream& operator>>(istream& in, Book& obj);
    friend ostream& operator<<(ostream& out, const Book& obj);

    void serializare(ostream& out) const;
    void deserializare(istream& in);

};