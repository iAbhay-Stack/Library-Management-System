#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Library
{
public:
    int bookId;
    string title;
    string author;
    int issued;

    void addBook()
    {
        ofstream file("library.txt", ios::app);

        cout << "\nEnter Book ID: ";
        cin >> bookId;
        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        issued = 0;

        file << bookId << "|" << title << "|" << author << "|" << issued << endl;

        file.close();

        cout << "\nBook Added Successfully!\n";
    }

    void displayBooks()
    {
        ifstream file("library.txt");
        string line;

        cout << "\n----- Library Records -----\n";

        while (getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }

    void searchByTitle()
    {
        string searchTitle;
        cout << "\nEnter Title to Search: ";
        cin.ignore();
        getline(cin, searchTitle);

        ifstream file("library.txt");
        string line;
        bool found = false;

        while (getline(file, line))
        {
            if (line.find(searchTitle) != string::npos)
            {
                cout << line << endl;
                found = true;
            }
        }

        if (!found)
            cout << "\nBook Not Found!\n";

        file.close();
    }

    void searchByAuthor()
    {
        string searchAuthor;
        cout << "\nEnter Author Name: ";
        cin.ignore();
        getline(cin, searchAuthor);

        ifstream file("library.txt");
        string line;
        bool found = false;

        while (getline(file, line))
        {
            if (line.find(searchAuthor) != string::npos)
            {
                cout << line << endl;
                found = true;
            }
        }

        if (!found)
            cout << "\nBook Not Found!\n";

        file.close();
    }

    void issueBook()
    {
        int searchId;

        cout << "\nEnter Book ID to Issue: ";
        cin >> searchId;

        ifstream file("library.txt");
        ofstream temp("temp.txt");

        string line;
        bool found = false;

        while (getline(file, line))
        {
            int p1 = line.find('|');
            int p2 = line.find('|', p1 + 1);
            int p3 = line.find('|', p2 + 1);

            int id = stoi(line.substr(0, p1));
            string title = line.substr(p1 + 1, p2 - p1 - 1);
            string author = line.substr(p2 + 1, p3 - p2 - 1);
            int issued = stoi(line.substr(p3 + 1));

            if (id == searchId)
            {
                found = true;

                if (issued == 0)
                {
                    issued = 1;
                    cout << "\nBook Issued Successfully!\n";
                }
                else
                {
                    cout << "\nBook Already Issued!\n";
                }

                temp << id << "|" << title << "|" << author << "|" << issued << endl;
            }
            else
            {
                temp << line << endl;
            }
        }

        file.close();
        temp.close();

        remove("library.txt");
        rename("temp.txt", "library.txt");

        if (!found)
            cout << "\nBook Not Found!\n";
    }

    void returnBook()
    {
        int searchId;

        cout << "\nEnter Book ID to Return: ";
        cin >> searchId;

        ifstream file("library.txt");
        ofstream temp("temp.txt");

        string line;
        bool found = false;

        while (getline(file, line))
        {
            int p1 = line.find('|');
            int p2 = line.find('|', p1 + 1);
            int p3 = line.find('|', p2 + 1);

            int id = stoi(line.substr(0, p1));
            string title = line.substr(p1 + 1, p2 - p1 - 1);
            string author = line.substr(p2 + 1, p3 - p2 - 1);
            int issued = stoi(line.substr(p3 + 1));

            if (id == searchId)
            {
                found = true;

                if (issued == 1)
                {
                    issued = 0;
                    cout << "\nBook Returned Successfully!\n";
                }
                else
                {
                    cout << "\nBook Already Available!\n";
                }

                temp << id << "|" << title << "|" << author << "|" << issued << endl;
            }
            else
            {
                temp << line << endl;
            }
        }

        file.close();
        temp.close();

        remove("library.txt");
        rename("temp.txt", "library.txt");

        if (!found)
            cout << "\nBook Not Found!\n";
    }
};

int main()
{
    Library l;
    int choice;

    do
    {
        cout << "\n\n===== LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search by Title";
        cout << "\n4. Search by Author";
        cout << "\n5. Issue Book";
        cout << "\n6. Return Book";
        cout << "\n7. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            l.addBook();
            break;

        case 2:
            l.displayBooks();
            break;

        case 3:
            l.searchByTitle();
            break;

        case 4:
            l.searchByAuthor();
            break;

        case 5:
            l.issueBook();
            break;

        case 6:
            l.returnBook();
            break;

        case 7:
            cout << "\nThank You!";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 7);

    return 0;
}