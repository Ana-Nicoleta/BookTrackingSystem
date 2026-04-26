#include <iostream>
#include <fstream>
#include <cctype>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Account.h"
#include "Book.h"
#include "Author.h"
#include "User.h"
#include "Exceptii.h"

using namespace std;
const string fisierBooks="Books.txt";
const string fisierAccounts="Accounts.txt";


Account* createAccount(const string& tip) {
    if (tip=="User") return new User();
    if (tip=="Author") return new Author();
    return nullptr;
}
void saveInFileAccounts(const vector<Account*>& accounts) {
    ofstream fout(fisierAccounts);
    fout<<accounts.size()<<endl;
    for (const auto& a : accounts) {
        fout<<a->getType()<<endl;
        a->serializare(fout);
    }
    fout.close();
    cout<<"Datele au fost salvate in "<<fisierAccounts<<endl;
}
void saveFromFileAccounts(vector<Account*>& accounts) {
    ifstream fin(fisierAccounts);
    if (!fin.is_open()) {
        throw FileException("Accounts.txt could not be opened!");
    }
    for (auto& a : accounts) {
        delete a;
    }
    accounts.clear();
    int n;
    if (!(fin >> n)) {
        return;
    }
    fin.ignore();
    for (int i=0;i<n;i++) {
        string tip;
        getline(fin , tip);
        Account* a = createAccount(tip);
        if (a!=nullptr) {
            a->deserializare(fin);
            accounts.push_back(a);
        }
    }
    fin.close();
    cout<<accounts.size()<<" din "<<n<<endl;
}
void saveInFileBooks(vector <Book*>& books) {
    ofstream fout(fisierBooks);
    fout<<books.size()<<endl;
    for (const auto& a: books) {
        a->serializare(fout);
    }
    fout.close();
    cout<<"Datele au fost salvate in "<<fisierBooks<<endl;
}
void saveFromFileBooks(vector <Book*>& books) {
    ifstream fin(fisierBooks);
    if (!fin.is_open()) {
        throw FileException("Books.txt could not be opened!");
    }
    for (auto& a : books) {
        delete a;
    }
    books.clear();
    int n;
    if (!(fin >> n)) return;
    fin.ignore();
    for (int i=0;i<n;i++) {
        Book* a=new Book();
        a->deserializare(fin);
        books.push_back(a);
    }
    fin.close();
    cout<<books.size()<<" din "<<n<<endl;
}

vector<Book*> searchBook(const vector<Book*> books) {
    vector<Book*> foundBooks;
    cout << "What book would you like to search?" << endl;
    cout << "Search: ";
    string searchedBook;
    getline(cin, searchedBook);
    int cnt = 1;
    for (auto& book: books) {
        string realBook=book->getTitle();
        if (searchedBook.size()>realBook.size()) continue;
        for (int i=0;i<=realBook.size()-searchedBook.size();i++) {
            bool match=true;
            for (int j=0;j<searchedBook.size();j++) {
                if (tolower(realBook[i+j])!=tolower(searchedBook[j])) {
                    match=false;
                    break;
                }
            }
            if (match==true) {
                foundBooks.push_back(book);
                break;
            }
        }
    }
    if (foundBooks.empty()) {
        cout << "No books found matching your search." << endl;
    }
    else {
        for (auto& a: foundBooks) {
            cout<<cnt<<".";
            cout<<*a;
            cnt++;
        }
    }
    return foundBooks;
}
void afiseazaMeniuLogin() {
    cout<<"--------------------\u2728Amazing Reads\u2728--------------------"<<endl;
    cout<<"1.Sign up"<<endl;
    cout<<"2.Log in"<<endl;
    cout<<"0.Exit"<<endl;
    cout<<"\u2B50Option:";
}
void MeniuSearch(Account* a,vector<Book*> books) {
    int option=1;
    vector<Book*> auxBooks;
    User* userPtr=dynamic_cast<User*>(a);
    auxBooks=searchBook(books);
    while (option!=0) {
        if (auxBooks.size()==0) break;
        cout<<"--------------------\u2728Amazing Reads\u2728--------------------"<<endl;
        cout<<"Hello "<<a->getUser()<<endl;
        cout<<"1.Update current book"<<endl;
        cout<<"2.Add a book to the 'Want To Read' collection"<<endl;
        cout<<"3.Add a book to the 'Read' collection"<<endl;
        cout<<"4.See their reviews"<<endl;
        cout<<"5.Add a review"<<endl;
        cout<<"0.Back to menu"<<endl;
        cout<<"\u2B50Option:";
        cin>>option;
        cin.ignore();
        switch (option) {
            case 1: {
                userPtr->updateCurrentBook(auxBooks);
                break;
            }
            case 2: {
                userPtr->addBookToWTR(auxBooks);
                break;
            }
            case 3: {
                userPtr->addBookToR(auxBooks);
                break;
            }
            case 4: {
                cout<<"Which book would you like to see the reviews for? Type a number from 1 to "<<auxBooks.size()<<endl;
                int opt;
                cin>>opt;
                cin.ignore();
                if (opt < 1 || opt > auxBooks.size()) {
                    throw SelectionOutOfBoundsException();
                }
                auxBooks[opt-1]->seeReviews();
                break;
            }
            case 5: {
                cout<<"Which book would you like add a review to? Type a number from 1 to "<<auxBooks.size()<<endl;
                int opt;
                cin>>opt;
                cin.ignore();
                if (opt < 1 || opt > auxBooks.size()) {
                    throw SelectionOutOfBoundsException();
                }
                auxBooks[opt-1]->addReview(userPtr);
                break;
            }
            case 0: {
                break;
            }
            default:
                cout << "Invalid Option!" << endl;
                break;

        }
        if (option!=0) {
            cout<<"Would you like to\n1.Search another book \n2.Do another activity on the profile "<<endl;
            cout<<"\u2B500ption:";
            int opt;
            cin>>opt;
            cin.ignore();
            if (opt==1) {
                auxBooks=searchBook(books);
            }
        }

    }
};
void MeniuAuthor(Account* a,vector<Book*> books) {
    int optiune=1;
    Author* authorPtr=dynamic_cast<Author*>(a);
    while (optiune!=0) {
        cout<<"--------------------\u2728Amazing Reads\u2728--------------------"<<endl;
        cout<<"Hello "<<a->getUser()<<endl;
        cout<<"1.Add a new book"<<endl;
        cout<<"2.View profile"<<endl;
        cout<<"0.Exit"<<endl;
        cout<<"\u2B50Option:";
        cin>>optiune;
        cin.ignore();
        switch (optiune) {
            case 1: {
                authorPtr->addNewBook(books);
                break;
            }
            case 2: {
                a->viewProfile();
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid Option!" << endl;
        }
    }

}
void MeniuUser(Account* a,vector<Book*> books) {
    int optiune=1;
    while (optiune!=0) {
        cout<<"--------------------\u2728Amazing Reads\u2728--------------------"<<endl;
        cout<<"Hello "<<a->getUser()<<endl;
        cout<<"1.Search a Book"<<endl;
        cout<<"2.View profile"<<endl;
        cout<<"0.Exit"<<endl;
        cout<<"\u2B50Option:";
        cin>>optiune;
        cin.ignore();
        switch (optiune) {
            case 1: {
                MeniuSearch(a, books);
                break;
            }
            case 2: {
                a->viewProfile();
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid Option!" << endl;
        }
    }
}
int main() {
    vector<Account*> accounts;
    vector<Book*> books;
    Account* currentLogin=nullptr;

    try {
        saveFromFileAccounts(accounts);
    } catch (FileException& e) {
        cout << "There is no data." << endl;
    }
    try {
        saveFromFileBooks(books);
    } catch (FileException& e) {
        cout << "There is no data." << endl;
    }

    int optiune=-1;
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    #endif

    do {
        try {
        while (optiune!=0) {
            if (currentLogin!=nullptr) break;
            afiseazaMeniuLogin();
            cin>>optiune;
            cin.ignore();
            if (optiune==1) {
                cout<<"Create an Amazing account as:\n1.User  2.Author\n\u2B50Option:"<<endl;
                int opt;
                cin>>opt;
                cin.ignore();
                switch (opt) {
                    case 1:{
                        string tip="User";
                        Account* a=createAccount(tip);
                        if (a == nullptr) {
                            throw FileException("Tip de cont necunoscut in fisier: " + tip);
                        }
                        a->createAppAccount(accounts,books);
                        currentLogin=a;
                        accounts.push_back(currentLogin);
                        break;
                    }
                    case 2: {
                        string tip="Author";
                        Account* a=createAccount(tip);
                        if (a == nullptr) {
                            throw FileException("Tip de cont necunoscut in fisier: " + tip);
                        }
                        a->createAppAccount(accounts,books);
                        currentLogin=a;
                        accounts.push_back(currentLogin);
                        break;
                    }
                    default: {
                        cout << "Invalid Option!" << endl;
                    }
                }
            }
                else if (optiune==2){
                    cout<<"Log into your account as\n1.User  2.Author\n\u2B50Option:"<<endl;
                    int opt;
                    cin>>opt;
                    cin.ignore();
                    if (opt == 1) {
                        User user;
                        currentLogin = user.login(accounts);
                    }
                    else if (opt == 2) {
                        Author author;
                        currentLogin = author.login(accounts);
                    }
                    else {
                        cout << "Invalid Option!" << endl;
                    }
                    if (currentLogin == nullptr) {
                        cout << "Login failed" << endl;
                    }
                }
        }
        if (currentLogin!=nullptr) {
            if (currentLogin->getType()=="Author") {
            MeniuAuthor(currentLogin,books);
            optiune=0;
        }
        else if (currentLogin->getType()=="User") {
            MeniuUser(currentLogin,books);
            optiune=0;
            }
        }
        }
        catch (const AuthenticationException& e) {
            cout << "\a" << e.what() << endl; // \a makes a beep sound
        }
        catch (const SelectionOutOfBoundsException& e) {
            cout << "Atentie: " << e.what() << endl;
        }
        catch (const exception& e) {
            cout << "EROARE SISTEM: " << e.what() << endl;
        }
    }while (optiune!=0);

    try {
        saveInFileAccounts(accounts);
        cout << "Saved" << endl;
    } catch (FileException& e) {
        cout << "Couldn't save: " << e.what() << endl;
    }
    try {
        saveInFileBooks(books);
        cout << "Saved" << endl;
    } catch (FileException& e) {
        cout << "Couldn't save: " << e.what() << endl;
    }
    cout<<"Byeee!"<<endl;

    for (auto& a : accounts) {
        delete a;
    }
    accounts.clear();
    return 0;
}
