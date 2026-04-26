#pragma once
#include <string>
#include<vector>
#include <iostream>
#include "Review.h"
using namespace std;
class User;

class Book {
    string title;
    string author;
    string genre;
    string description;
    double averageRating;
    int noReviews;
    vector<Review> reviews;

    double calculateAverage();
public:
    Book();
    Book(string title, string author,string genre, string description, double averageRating,int noReviews , vector<Review> reviews);
    Book(const Book& obj);
    Book& operator=(const Book& obj);
    ~Book();

    friend istream& operator>>(istream& in, Book& obj);
    friend ostream& operator<<(ostream& out, const Book& obj);

    void serializare(ostream& out) const;
    void deserializare(istream& in);

    void setTitle(string tile);
    void setAuthor(string fullname);
    void setGenre(string genre);
    void setDesc(string desc);
    void setAvg(double avg);

    string getTitle()const;
    void printBook();

    void seeReviews();
    void addReview(User* user);
};