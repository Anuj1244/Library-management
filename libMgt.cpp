#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class Book
{
public:
    string name;
    int id;
    int quantity;
    string author;
    Book(string name, int id, int quantity, string author)
    {
        this->name = name;
        this->id = id;
        this->quantity = quantity;
        this->author = author;
    }
};

class User
{
public:
    string name;
    int userId;
    User(string name, int userId)
    {
        this->name = name;
        this->userId = userId;
    }
};

class LibMgt
{
    vector<Book *> book;
    vector<User *> us;
    unordered_map<User *, vector<Book *>> issuedBooks;

public:
    void add(string na, int Id, int qnt, string au)
    {
        book.push_back(new Book(na, Id, qnt, au));
    }

    void remove(string name)
    {
        for (int i = 0; i < book.size(); i++)
        {
            if (name == book[i]->name)
            {
               delete book[i];
                book.erase(book.begin() + i);

            }
        }
    }
    void addUser(string na, int id)
    {
        us.push_back(new User(na, id));
    }

void issueBook(string bookName, string stname)
{
    Book* b = nullptr;
    User* u = nullptr;

    for (auto& bk : book)
        if (bk->name == bookName && bk->quantity > 0)
            b = bk;

    for (auto& usr : us)
        if (usr->name == stname)
            u = usr;

    if (!b || !u) {
        cout << "Invalid book or user\n";
        return;
    }

    b->quantity--;
    issuedBooks[u].push_back(b);
}


    void printDatabse()
    {
        for (int i = 0; i < book.size(); i++)
        {
            cout << book[i]->id << " " << book[i]->name << " " << book[i]->author << " " << book[i]->quantity << endl;
        }
        cout << endl;
    }

    void printuserDatabse(){
        for(int i=0; i < us.size(); i++){
            cout<<"Student name : "<<us[i]->name<<",  Id => "<<us[i]->userId<<endl;
        }
    }
    void printIssuedBooks()
    {
        if (issuedBooks.empty())
        {
            cout << "No books issued.\n";
            return;
        }

        for (const auto &entry : issuedBooks)
        {

            User *user = entry.first;
            const vector<Book *> &books = entry.second;

            cout << "User Details:\n";
            cout << "  Student ID   : " << user->userId << '\n';
            cout << "  Student  Name : " << user->name << '\n';

            if (books.empty())
            {
                cout << "  No books issued to this user.\n";
            }
            else
            {
                cout << "  Issued Books:\n";
                for (const Book *book : books)
                {
                    cout << "    Book ID   : " << book->id<< '\n';
                    cout << "    Book Name : " << book->name << '\n';
                    cout << "    Author   : " << book->author << '\n';
                    cout << "    -----------------------\n";
                }
            }

            cout << "===============================\n";
        }
    }

~LibMgt()
{
    for (Book* b : book)
        delete b;

    for (User* u : us)
        delete u;

    issuedBooks.clear(); 
}
};

int main()
{
    LibMgt l;
    int choice;
    
    do
    {
        cout << "Choice..............." << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Add User" << endl;
        cout << "3. Remove Book" << endl;
        cout << "4. Issue book" << endl;
        cout << "5. Print Book Databse" << endl;
        cout << "6. See Issed books databse" << endl;
        cout<<"7. Print student data"<<endl;
        cout << "8. Exit" << endl;
        cin>>choice;
        if (choice == 1)
        {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
            string bn, au;
            int qn, bid;
            cout << "Enter book name :";
            cin >> bn;
            cout << "\nEnter book id :";
            cin >> bid;
            cout << "\nEnter author name :";
            cin >> au;
            cout << "\nEnter quantity of books :";
            cin >> qn;
            l.add(bn, bid, qn, au);
        }
        else if (choice == 2)
        {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
            string uname;
            int uid;
            cout << "Enter Student name : ";
            cin >> uname;
            cout << "\nEnter student id : ";
            cin >> uid;
            l.addUser(uname, uid);
        }
        else if (choice == 3)
        {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
            string bn;
            cout << "Enter book name :";
            cin >> bn;
            l.remove(bn);
        }
        else if (choice == 4)
        {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
            string bn,sn;
            cout << "Enter book name :";
            cin >> bn;
            cout<<"Enter Student name :";
            cin>>sn;
            l.issueBook(bn,sn);
        }
        else if (choice == 5)
        {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
            l.printDatabse();
        }
        else if (choice == 6)
        {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
            l.printIssuedBooks();
        }
        else if (choice == 6)
        {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
            l.printuserDatabse();
        }
        else
        {
            cout << "you enterd wrond choice please try again!!!!!!!!!" << endl;
        }
    } while (choice != 8);
    return 0;
}