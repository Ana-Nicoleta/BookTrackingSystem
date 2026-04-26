#pragma once
#include <iostream>
#include <string>
using namespace std;
class Review {
    string writer;
    string content;
    int rating;
public:
    Review();
    Review(string writer, string content, int rating);
    Review(const Review& obj);
    ~Review();
    Review& operator=(const Review& obj);

    friend istream& operator>>(istream& in, Review& obj);
    friend ostream& operator<<(ostream& out, const Review& obj);

    int getRating() const;
    void printReview();

};