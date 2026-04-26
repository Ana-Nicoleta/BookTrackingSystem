#include "Author.h"
#include "Book.h"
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
    in.ignore();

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
    for (int i=0;i<noBooks;i++) collection[i].serializare(out);
}
void Author::deserializare(istream& in) {
    Account::deserializare(in);
    getline(in, fullname);
    getline(in, bio);
    in>>noBooks;
    in.ignore();
    collection.clear();
    for (int i = 0; i < noBooks; i++) {
        Book aux;
        aux.deserializare(in);
        collection.push_back(aux);
    }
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
vector<Book> Author:: getCollection()const {
    return collection;
}


void Author::addNewBook(vector <Book*> books) {
    Book newBook;
    cout<<"The new book's title:"<<endl;
    string aux;
    getline(cin,aux);
    newBook.setTitle(aux);

    newBook.setAuthor(fullname);

    cout<<"The new book's genre:"<<endl;
    getline(cin,aux);
    newBook.setGenre(aux);

    cout<<"The new book's description:"<<endl;
    getline(cin,aux);
    newBook.setDesc(aux);
    newBook.setAvg(0);

    collection.push_back(newBook);
    books.push_back(&newBook);
    noBooks++;
    cout<<"Congrats! your new book:"<<endl;
    cout<<newBook;
    cout<<"has been added! You've contribuited to this world with "<<noBooks<<" books!"<<endl;
}
void Author::addBook(vector <Book*> books) {
    Book newBook;
    cout<<"The book's title:"<<endl;
    string aux;
    getline(cin,aux);
    newBook.setTitle(aux);

    newBook.setAuthor(fullname);

    cout<<"The book's genre:"<<endl;
    getline(cin,aux);
    newBook.setGenre(aux);

    cout<<"The book's description:"<<endl;
    getline(cin,aux);
    newBook.setDesc(aux);
    newBook.setAvg(0);

    collection.push_back(newBook);
    books.push_back(&newBook);
}
void Author::createAppAccount(const vector<Account*> accounts,vector <Book*> books) {
    cout<<"Create an account on AmazingReads! You can upload your work and get more visibility!"<<endl;
    cout<<"Write a valid mail address (gmail,yahoo or outlook): "<<endl;
    string aux;
    getline(cin,aux);
    bool ok=true;
    for (auto& a: accounts) {
        if (a->getEmail()==aux) {
            cout<<"An account with this email addres already exists! Try loging in"<<endl;
            ok=false;
            break;
        }
    }
    if (ok==true) {
        email=aux;
        cout<<"Write a secure password:"<<endl;
        getline(cin,password);
        cout<<"Now choose your Amazing username:"<<endl;
        getline(cin,username);
        cout<<"------------------------------------------------------"<<endl;
        cout<<"What is your fullname?"<<endl;
        getline(cin,fullname);
        cout<<"Can you write a short biography so the readers can get to know you better?"<<endl;
        getline(cin,bio);
        cout<<"How many books have you written?"<<endl;
        cin>>noBooks;
        cin.ignore();
        if (noBooks>0){
            cout<<"Now let's add the informations about those books! (in this format)"<<endl;
            cout<<"Title\nGenre\nDescription"<<endl;
            cout<<"------------------------------------------------------"<<endl;
            for (int i=0;i<noBooks;i++) {
                addBook(books);
            }
        }

        cout<<"Let's get started on this journey!"<<endl;
    }

}
string Author::getPassword() const{
    return password;
}
string Author::getUsername() const{
    return username;
}
Account* Author::login(const vector<Account*> accounts) {
    cout<<"Let's login into your Amazing account!"<<endl;
    cout<<"Email:";
    string aux;
    getline(cin, aux);
    Author* possibleAuthor=nullptr;
    for (auto& a: accounts) {
        if (a->getEmail()==aux && a->getType()=="Author") {
            possibleAuthor=dynamic_cast<Author*>(a);
            break;

        }
    }
    if (possibleAuthor==nullptr) {
        cout<<"An account with this email adress:"<<aux<<"doesn't exist!\nTry creating a new account!"<<endl;
        return nullptr;
    }
    else {
        cout<<"Password:";
        string aux;
        getline(cin, aux);
        if (aux==possibleAuthor->getPassword()) {
            cout<<"LOGIN SUCCESFUL!\nWelcome back author "<<possibleAuthor->getUsername()<<"!"<<endl;
            return possibleAuthor;
        }
        else {
            cout<<"Wrong password!"<<endl;
            return nullptr;
        }
    }
}
void Author::viewProfile() {
    cout<<"\u2B50Username:"<<username<<endl;
    cout<<"\u2B50Fullname:"<<fullname<<endl;
    cout<<"\u2B50Biography:"<<bio<<endl;
    cout<<"\u2B50Number of books written:"<<noBooks<<endl;
    for (int i=0;i<noBooks;i++) {
        cout<<"\u2B50"<<i+1<<".";
        cout<<collection[i];
        cout<<"-------------------------------------------------------------"<<endl;
    }
}