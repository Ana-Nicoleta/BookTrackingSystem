#include "Book.h"

using namespace std;

Book::Book() {
    title="N/A";
    author="N/A";
    genre="N/A";
    description="N/A";
    averageRating=0;
}

Book::Book(string title, string author,string genre, string description, double averageRating) {
    this->title=title;
    this->author=author;
    this->genre=genre;
    this->description=description;
    this->averageRating=averageRating;
}
Book::Book(const Book& obj) {
    this->title=obj.title;
    this->author=obj.author;
    this->genre=obj.genre;
    this->description=obj.description;
    this->averageRating=obj.averageRating;
}

Book::~Book(){};

Book& Book:: operator=(const Book& obj){
    if (&obj==this)
        return *this;
    this->title=obj.title;
    this->author=obj.author;
    this->genre=obj.genre;
    this->description=obj.description;
    this->averageRating=obj.averageRating;
    return *this;
}
istream& operator>>(istream& in, Book& obj) {
    getline(in, obj.title);
    getline(in, obj.author);
    getline(in,obj.genre);
    getline(in, obj.description);
    in>>obj.averageRating;
    in.ignore();
    return in;
}

ostream& operator<<(ostream& out,const Book& obj) {
    out<<obj.title<<"\n";
    out<<obj.author<<"\n";
    out<<obj.genre<<endl;
    out<<obj.description<<"\n";
    out<<obj.averageRating<<"\n";

    return out;
}
void Book::serializare(ostream& out) const {
    out<<title<<"\n";
    out<<author<<"\n";
    out<<genre<<endl;
    out<<description<<"\n";
    out<<averageRating<<"\n";
}
void Book::deserializare(istream& in) {
    getline(in, title);
    getline(in, author);
    getline(in,genre);
    getline(in, description);
    in>>averageRating;
    in.ignore();
}