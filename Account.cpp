#include "Account.h"

using namespace std;

int Account::noAccounts = 0;

Account :: Account():id(++noAccounts) {
    username="N/A";
    password="*";
    email="N/A";
}
Account :: Account( string username,string email, string password):id(++noAccounts) {
    this->username=username;
    this->password=password;
    this->email=email;
}
Account::Account(const Account& obj): id(++noAccounts) {
    this->email=obj.email;
    this->username=obj.username;
    this->password=obj.password;
}
Account::~Account(){}
Account& Account:: operator=(const Account& obj) {
    if (&obj == this)
        return *this;
    this->email=obj.email;
    this->password=obj.password;
    this->username=obj.username;
    return *this;
}
istream& operator>>(istream& in, Account& obj) {

    cout<<"Username:";
    getline(in, obj.username);

    cout<<"Email:";
    getline(in, obj.email);

    cout<<"Password:";
    getline(in, obj.password);
    return in;
}

ostream& operator<<(ostream& out, const Account& obj) {
    cout<<"Username: ";
    out<<obj.username<<endl;
    cout<<"Email: ";
    out<<obj.email<<endl;
    cout<<"sigur vrei sa vezi parola?"<<"\n"<<"1. da"<<"\n"<<"2. nu"<<"\n";
    cout<<"Optiunea:";
    int opt;
    cin>>opt;
    switch (opt) {
        case 1:
            out<<obj.password;
            break;
        case 2:
            for (int i=0;i<obj.password.length();i++)
                cout<<"*";
            break;
        default:
            break;
    }
    cout<<endl;
    return out;

}

void Account:: serializare(ostream& out) const {
    out<<username<<endl;
    out<<email<<endl;
    out<<password<<endl;
}
void Account:: deserializare(istream& in)  {
    getline(in,username);
    getline(in, email);
    getline(in, password);
}
string Account::getEmail() const {
    return email;
}
string Account::getUser() const {
    return username;
}