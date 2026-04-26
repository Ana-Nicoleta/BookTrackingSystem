#include "Book.h"
#include "User.h"
#include "Exceptii.h"

using namespace std;

Book::Book() {
    title="N/A";
    author="N/A";
    genre="N/A";
    description="N/A";
    averageRating=0;
    noReviews=0;
}

Book::Book(string title, string author,string genre, string description, double averageRating,int noReviews, vector<Review> reviews) {
    this->title=title;
    this->author=author;
    this->genre=genre;
    this->description=description;
    this->averageRating=averageRating;
    this->noReviews=noReviews;
    this->reviews=reviews;
}
Book::Book(const Book& obj) {
    this->title=obj.title;
    this->author=obj.author;
    this->genre=obj.genre;
    this->description=obj.description;
    this->averageRating=obj.averageRating;
    this->noReviews=obj.noReviews;
    this->reviews=obj.reviews;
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
    this->noReviews=obj.noReviews;
    this->reviews=obj.reviews;
    return *this;
}
istream& operator>>(istream& in, Book& obj) {
    getline(in, obj.title);
    getline(in, obj.author);
    getline(in,obj.genre);
    getline(in, obj.description);
    in>>obj.averageRating;
    in.ignore();
    in >> obj.noReviews;
    in.ignore();
    obj.reviews.clear();
    for (int i=0; i<obj.noReviews; i++) {
        Review aux;
        in >> aux;
        obj.reviews.push_back(aux);
    }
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
    out<<noReviews<<endl;
    for (int i=0;i<noReviews;i++) out<<reviews[i];
}
void Book::deserializare(istream& in) {
    getline(in, title);
    getline(in, author);
    getline(in,genre);
    getline(in, description);
    in>>averageRating;
    in.ignore();
    in>>noReviews;
    in.ignore();
    reviews.clear();
    for (int i=0;i<noReviews;i++) {
        Review aux;
        in>>aux;
        reviews.push_back(aux);
    }
}

void Book::setTitle(string title) {
    this->title=title;
};
void Book::setAuthor(string fullname) {
    this->author=fullname;
};
void Book::setGenre(string genre) {
    this->genre=genre;
};
void Book::setDesc(string desc) {
    this->description=desc;
};
void Book::setAvg(double avg) {
    this->averageRating=avg;
};
string Book:: getTitle() const {
    return title;
};
void Book::printBook() {
    cout<<"\u2B50Title:"<<title<<endl;
    cout<<"\u2B50Author:"<<author<<endl;
    cout<<"\u2B50Genre:"<<genre<<endl;
    cout<<"\u2B50Description:"<<description<<endl;
    cout<<"\u2B50Average Rating:"<<averageRating<<"/5"<<endl;
    cout<<"Do you want to also see the reviews?\n 1.Yes  2.No"<<endl;
    cout<<"\u2B50Option:";
    int opt;
    cin>>opt;
    cin.ignore();
    if (opt==1) {
        cout<<"=======Reviews:"<<noReviews<<"======="<<endl;
        for (int i=0;i<noReviews;i++) cout<<reviews[i];
    }
};

double Book::calculateAverage() {
    double suma=0;
    for (int i=0;i<noReviews;i++) {
        suma = suma + reviews[i].getRating();
    }
    averageRating=suma/noReviews;
    return averageRating;
}
void Book::seeReviews() {
    cout<<"== The Reviews for "<<title<<"=="<<endl;
    for (int i=0;i<noReviews;i++) {
        reviews[i].printReview();
        cout<<"--------------------------------------------------------------"<<endl;
    }
}
void Book::addReview(User* user) {
    cout<<"What's your opinion about this book?"<<endl<<"\u2B50";
    string desc;
    getline(cin,desc);
    cout<<"What grade, from 1 to 5, would you give this book?"<<endl<<"\u2B50";
    int gr;
    cin>>gr;
    cin.ignore();
    if (gr < 1 || gr > 5) {
        throw InvalidRatingException();
    }
    Review newR(user->getUsername(),desc,gr);
    noReviews++;
    reviews.push_back(newR);
    cout<<"\u2B50Thank you for sharing your thoughts with the community!"<<endl;
}