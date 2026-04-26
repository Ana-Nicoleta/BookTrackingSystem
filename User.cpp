#include "User.h"
#include "Exceptii.h"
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
    currentBook.serializare(out);
    out<<noBooksRead<<endl;
    for (int i=0;i<noBooksRead;i++) read[i].serializare(out);
    out<<noBooksToRead<<endl;
    for (int i=0;i<noBooksToRead;i++) wantToRead[i].serializare(out);
    out<<goal<<endl;
}
void User::deserializare(istream& in) {
    Account::deserializare(in);
    currentBook.deserializare(in);
    in >> noBooksRead;
    in.ignore();
    read.clear();
    for (int i = 0; i < noBooksRead; i++) {
        Book aux;
        aux.deserializare(in);;
        read.push_back(aux);
    }

    in >> noBooksToRead;
    in.ignore();
    wantToRead.clear();
    for (int i = 0; i < noBooksToRead; i++) {
        Book aux;
        aux.deserializare(in);
        wantToRead.push_back(aux);
    }
    in >> goal;
    in.ignore();

}
void User::createAppAccount(const vector<Account*> accounts,vector<Book*> books) {
    cout<<"Create an account on AmazingReads! You can discover new books, track your reading and write reviews!"<<endl;
    cout<<"Write a valid mail address (gmail,yahoo or outlook): "<<endl;
    string aux;
    getline(cin,aux);
    for (auto& a: accounts) {
        if (a->getEmail() == aux) {
            throw DuplicateAccountException(aux); // Stop everything and report the error
        }
    }
    email=aux;
    cout<<"Write a secure password:"<<endl;
    getline(cin,password);
    cout<<"Now choose your Amazing username:"<<endl;
    getline(cin,username);
    cout<<"Do you want so set a reading goal for this year?"<<endl;
    cout<<"1.YES! 2.No"<<endl;
    cout<<"\u2B50Option:";
    int opt;
    cin>>opt;
    cin.ignore();
    if (opt==1){
            cout<<"What's your goal:"<<endl;
            cin>>goal;
            if (goal < 0) throw InvalidGoalException();
    }
    cout<<"\u2B50Let's get started on this journey!"<<endl;
}
string User::getPassword() const{
    return password;
}
string User::getUsername() const{
    return username;
}
Account* User::login(const vector<Account*> accounts) {
    cout<<"Let's login into your Amazing account!"<<endl;;
    cout<<"Email:";
    string aux;
    getline(cin, aux);
    User* possibleUser=nullptr;
    for (auto& a: accounts) {
        if (a->getEmail()==aux && a->getType()=="User") {
            possibleUser=dynamic_cast<User*>(a);
            break;

        }
    }
    if (possibleUser == nullptr) {
        throw AuthenticationException();
    }
    cout<<"Password:";
    getline(cin, aux);
    if (aux==possibleUser->getPassword()) {
        cout<<"\u2B50LOGIN SUCCESFUL!\nWelcome back "<<possibleUser->getUsername()<<"!"<<endl;
        return possibleUser;
    }
    else {
        throw AuthenticationException();
    }
}
void User::addBookToWTR(const vector<Book*> possibleBooks) {
    if (possibleBooks.size()>0) {
        cout<<"Are any of those books the one you want to read? \n1.Yes 2.No"<<endl;
        int option;
        cout<<"\u2B50";
        cin>>option;
        cin.ignore();
        if (option==1) {
            cout<<"Which book is the one you want to add? from 1 to "<<possibleBooks.size()<<"\n\u2B50";
            cin>>option;
            cin.ignore();
            wantToRead.push_back(*possibleBooks[option-1]);
            noBooksToRead++;
            cout<<"The book has been added to your 'Want to read' collection!"<<endl;
        }
    }
}
void User::addBookToR(const vector<Book*> possibleBooks) {
    if (possibleBooks.size()>0) {
        cout<<"Are any of those books the one that you have already read? \n1.Yes 2.No"<<endl;
        int option;
        cout<<"\u2B50";
        cin>>option;
        cin.ignore();
        if (option==1){
            cout<<"Which book is the one you want to add? from 1 to "<<possibleBooks.size()<<"\n\u2B50";
            cin>>option;
            cin.ignore();
            read.push_back(*possibleBooks[option-1]);
            noBooksRead++;
            if (goal==noBooksRead) cout<<"Congrats!! You achieved your reading goal!"<<endl;
            cout<<"The book has been added to your 'Want to read' collection!"<<endl;
        }
    }
}
void User::updateCurrentBook(const vector<Book*> possibleBooks) {
    if (possibleBooks.size()>0) {
        cout<<"Are any of those books the one you are curently reading? \n1.Yes 2.No"<<endl;
        int option;
        cout<<"\u2B50";
        cin>>option;
        cin.ignore();
        if (option==1) {
            cout<<"Which book is the one you are reading? from 1 to "<<possibleBooks.size()<<"\n\u2B50";
            cin>>option;
            cin.ignore();
            currentBook=*possibleBooks[option-1];
            cout<<"The book is now your current read!"<<endl;
        }

    }
}
void User::viewProfile() {
    cout<<"\u2B50Username:"<<username<<endl;
    cout<<"\u2B50Your reading goal:"<<goal<<endl;
    cout<<"\u2B50The book you are currently reading:"<<endl;
    cout<<currentBook;
    cout<<"\u2B50Your 'Want To Read' collection of "<<noBooksToRead<<" books:"<<endl;
    for (int i=0;i<noBooksToRead;i++) {
        cout<<i+1<<".";
        cout<<wantToRead[i];
        cout<<"-------------------------------------------------------------"<<endl;
    }
    cout<<"\u2B50Your 'Read' collection of "<<noBooksRead<<" books:"<<endl;
    for (int i=0;i<noBooksRead;i++) {
        cout<<i+1<<".";
        cout<<read[i];
        cout<<"-------------------------------------------------------------"<<endl;
    }

}

