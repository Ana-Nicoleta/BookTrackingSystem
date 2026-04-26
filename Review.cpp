#include "Review.h"
using namespace std;
Review::Review() {
    writer="N/A";
    content="N/A";
    rating=0;
}
Review::Review(string writer, string content, int rating) {
    this->writer=writer;
    this->content=content;
    this->rating=rating;
}
Review::Review(const Review& obj) {
    this->writer=obj.writer;
    this->content=obj.content;
    this->rating=obj.rating;
}
Review::~Review(){};
Review& Review:: operator=(const Review& obj) {
    if (&obj==this)
        return *this;
    this->writer=obj.writer;
    this->content=obj.content;
    this->rating=obj.rating;
    return *this;
}
istream& operator>>(istream& in, Review& obj) {
    getline(in, obj.writer);
    getline(in, obj.content);
    in>>obj.rating;
    in.ignore();
    return in;
}
ostream& operator<<(ostream& out, const Review& obj) {
    out<<obj.writer<<endl;
    out<<obj.content<<endl;
    out<<obj.rating<<endl;
    return out;
}
int Review::getRating() const {
    return rating;
}
void Review::printReview() {
    cout<<"By:"<<writer<<endl;
    cout<<"\u2B50"<<content<<endl;
    cout<<rating<<"/5:";
    for (int i=1;i<=5;i++) {
        if (i<=rating) cout<<"\u2605";
        else cout<<"\u2606";
    }
    cout<<endl;
}