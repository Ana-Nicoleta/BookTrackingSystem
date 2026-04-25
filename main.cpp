#include <iostream>
#include <fstream>
#include "Account.h"
#include "Book.h"
#include "Author.h"
#include "User.h"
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
    cout<<"datele au fost salvate in"<<fisierAccounts<<endl;
}
void saveFromFileAccounts(vector<Account*>& accounts) {
    ifstream fin(fisierAccounts);
    for (auto& a : accounts) {
        delete a;
    }
    accounts.clear();
    int n;
    fin>>n;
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
    cout<<accounts.size()<<"din"<<n<<endl;
}
void saveInFileBooks(vector <Book*>& books) {
    ofstream fout(fisierBooks);
    fout<<books.size()<<endl;
    for (const auto& a: books) {
        a->serializare(fout);
    }
    fout.close();
    cout<<"datele au fost salvate in"<<fisierBooks<<endl;
}
void saveFromFileBooks(vector <Book*>& books) {
    ifstream fin(fisierBooks);
    for (auto& a : books) {
        delete a;
    }
    books.clear();
    int n;
    fin>>n;
    fin.ignore();
    for (int i=0;i<n;i++) {
        Book* a=new Book();
        a->deserializare(fin);
        books.push_back(a);
    }
    fin.close();
    cout<<books.size()<<"din"<<n<<endl;
}
int main() {
    vector<Account*> accounts;
    vector<Book*> books;
    int optiune;
    while (true){
        cout<<"creeaza carte"<<endl;
        cout<<"optiune";
        cin>>optiune;
        cin.ignore();
        switch (optiune) {
            case 1:
                {
                Book* a=new Book();
                cin>>*a;
                books.push_back(a);
                break;
        }
            case 2: {
                for (int i=0;i<books.size();i++) {
                    cout<<*books[i]<<endl;
                }
                break;
            }
            case 6: {
                saveInFileBooks(books);
                break;
            }
            case 7: {
                saveFromFileBooks(books);
                break;
            }
            default:
                break;

        }
    }

}