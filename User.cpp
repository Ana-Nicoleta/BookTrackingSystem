#include "User.h"
User::User() {
    noBooksRead=0;
    noBooksToRead=0;
    goal=0;
}
User::User(string username,string email,string password, Book currentBook,int noBooksRead, vector <Book> read,int noBooksToRead, vector<Book> wantToRead,int goal):
Account(username,email,password), currentBook(currentBook), noBooksRead(noBooksRead),read(read),noBooksToRead(noBooksToRead),wantToRead(wantToRead),goal(goal){
}
User::User(string username, string email, string password):Account(username,email,password) {
    noBooksRead=0;
    noBooksToRead=0;
    goal=0;
}
User::User(const User& obj):Account(obj),currentBook(obj.currentBook), noBooksRead(obj.noBooksRead),read(obj.read),noBooksToRead(obj.noBooksToRead),wantToRead(obj.wantToRead),goal(obj.goal) {
}
User& User::operator=(const User& obj) {
    if (&obj==this)
        return *this;
    Account::operator=(obj);
    this->currentBook=obj.currentBook;
    this->noBooksRead=obj.noBooksRead;
    this->read=obj.read;
    this->noBooksToRead=obj.noBooksToRead;
    this->wantToRead=obj.wantToRead;
    return *this;
}
User::~User(){};
string User:: getType() const {
    return "User";
}
istream& operator>>(istream& in, User& obj) {
    cout<<"Creeaza-ti un cont de AmazingReads! Vei putea sa-ti urmaresti progresul, sa cauti alte carti si sa iti exprimi opinia sincera despre acestea!"<<endl;
    cout<<"Introduce o adresa de mail valida (gmail,yahoo sau outlook): "<<endl;
    getline(in,obj.email);
    cout<<"Acum alegeti o parola potrivita si sigura:"<<endl;
    getline(in,obj.password);
    cout<<"Acum ca ti ai creeat contul hai sa alegem un username deosebit:"<<endl;
    getline(in,obj.username);
    return in;
}
ostream& operator<<(ostream& out, const User& obj) {
    return out;

}
void User::serializare(ostream& out) const {
    Account::serializare(out);
    out<<currentBook<<endl;
    out<<noBooksRead<<endl;
    for (int i=0;i<noBooksRead;i++) out<<read[i]<<endl;
    out<<noBooksToRead<<endl;
    for (int i=0;i<noBooksToRead;i++) out<<wantToRead[i]<<endl;
    out<<goal<<endl;

}
void User::deserializare(istream& in) {
    Account::deserializare(in);
    in>>currentBook;
    in>>noBooksRead;
    for (int i=0;i<noBooksRead;i++) in>>read[i];
    in>>noBooksToRead;
    for (int i=0;i<noBooksToRead;i++) in>>wantToRead[i];
    in>>goal;

}
