#include "Author.h"
using namespace std;

Author::Author() {
    fullname="N/A";
    bio="N/A";
    noBooks=0;
}
Author::Author(string fullname, string bio, int noBooks, vector<Book> collection,
    const string& email,const string& password,const string& username)
    :Account( username,email, password),
    fullname(fullname),bio(bio),noBooks(noBooks),collection(collection) {}
Author::Author(const Author& obj): Account(obj) {
    this->fullname=obj.fullname;
    this->bio=obj.bio;
    this->noBooks=obj.noBooks;
    this->collection=obj.collection;
}
Author& Author::operator=(const Author& obj) {
    if (&obj==this) return *this;
    this->fullname=obj.fullname;
    this->bio=obj.bio;
    this->noBooks=obj.noBooks;
    this->collection=obj.collection;
    Account::operator=(obj);
    return *this;
}
Author::~Author(){}
istream& operator>>(istream& in, Author& obj) {
    in >> static_cast<Account&>(obj);
    getline(in, obj.fullname);
    getline(in, obj.bio);
    in>>obj.noBooks;

    for (int i=0;i<obj.noBooks;i++) {
        Book a;
        cin>>a;
        obj.collection.push_back(a);
    }
    return in;
}
ostream& operator<<(ostream& out, const Author& obj) {

    cout<<"Numele autoarei:";
    out<<obj.fullname<<"\n";

    cout<<"Biografie:";
    out<<obj.bio<<"\n";

    cout<<"Cartile din colectie:"<<"\n";
    int cnt=1;
    for ( Book carte: obj.collection) {
        cout<<cnt<<"."<<carte<<"\n";
        cnt++;
    }

    return out;

}
void Author:: serializare(ostream& out)const {
    Account::serializare(out);
    out<<fullname<<endl;
    out<<bio<<endl;
    out<<noBooks<<endl;
    for (int i=0;i<noBooks;i++) out<<collection[i]<<endl;
}
void Author::deserializare(istream& in) {
    Account::deserializare(in);
    getline(in, fullname);
    getline(in, bio);
    in>>noBooks;
    for (int i=0;i<noBooks;i++) in>>collection[i];
}
string Author::getfullname() const {
    return fullname;
}
void Author::setfullname(string fullname) {
    this->fullname=fullname;
}
string Author::getType() const {
    return "Author";
}