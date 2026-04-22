#include <iostream>
#include <string>
using namespace std;

// maximum books allowed
int MAX = 100;

// function prototype

bool login();
void showMenu();
void addBook(string title[], string authors[100], int ids[], int &count);
void viewBook(string title[], string authors[100], int ids[], int &count);
void searchBook(string title[], string authors[100], int ids[], int &count);
void deleteBook(string title[], string authors[100], int ids[], int &count);
void issueBook(string title[], int ids[], int &count, int issueBookids[], int issuedMemberids[], string memberName[], int &issuedCount);
void returnBook(int issuedBookids[], int issuedMember[], string memberName[], int &issuedCount);

// main function
int main()
{
    // book arrays
    string title[MAX];
    string authors[MAX];
    int ids[MAX];
    int count = 0;

    // issued book array
    int issuedBookIds[MAX];
    int issuedMemberids[MAX];
    string memberName[MAX];
    int issuedCount = 0;

    int choice;

    // check login first
    if (!login())
    {
        return 0;
    }
    while (true)
    {
        showMenu();
        cin >> choice;

        if (choice == 1)
        {
            addBook(title, authors, ids, count);
        }
        else if (choice == 2)
        {
            viewBook(title, authors, ids, count);
        }
        else if (choice == 3)
        {
            searchBook(title, authors, ids, count);
        }
        else if (choice == 4)
        {
              deleteBook(title, authors, ids, count);
        }
        else if (choice == 5)
        {
            issueBook(title, ids, count, issuedBookIds, issuedMemberids, memberName, issuedCount);
        }
        else if (choice == 6)
        {
            returnBook(issuedBookIds, issuedMemberids, memberName, issuedCount);
        }
        else if (choice == 7)
        {
            viewIssuedBooks(issuedBookIds, issuedMemberids, memberName, issuedCount);
        }
        else if (choice == 8)
        {
            cout << "\nGoodBye!\n";
            break;
        }
        else
        {
            cout << "\ninvalid choice ! \n";
        }
        }   
         return 0;
    
    // login -checks username and password
    //  return true if correct and false 3 wrong attemps
    {
        bool login()
        {
            string username, password;

            cout << "=======================================\n";
            cout << "LIBRARY MANAGEMENT SYSTEM  \n ";
            cout << "========================================\n";

            for (int i = 1; i <= 3; i++)
            {
                cout << "\n Attempt " << i << "of 3\n";
                cout << "Username : ";
                cin >> username;
                cout << "Password: ";
                cin >> password;
                if (username == "admin" && password == "1234")
                {
                    cout << "\nlogin successful! \n";
                    return true;
                }
                else
                {
                    cout << "wrong username and password! \n";
                }
               
            } 
            cout << "\nToo many attempts. Exiting.\n";
                return false;
            // show menu -display all option
             void showMenu()
            {
                cout << "\n ===========================================\n";
                cout << "MAIN MENU ";
                cout << "\n ===========================================\n";
                cout << "1. addbook \n";
                cout << "2. view all books\n";
                cout << "3. search book \n";
                cout << "4. deletd book \n";
                cout << "5.issue book \n";
                cout << "6.return book\n";
                cout << "7.view issued book\n";
                cout << "8. exit \n";
                cout << "-------------------------------------------\n";
                cout << "enter choice ";
            }
            // add book
            void addBook(string title[], string authors[], int ids[], int &count)
            {
                // check if library is full
                if (count >= MAX)
                {
                    cout << " LIbrary is full!\n";
                    return;
                } 
                cout << "\n--- add book ---\n";
                    cout << "enter book id ";
                    cin >> ids[count];
                    // check if id alread exist
                    for (int i = 0; i < count; i++)
                    {
                        if (ids[i] == ids[count])
                        {
                            cout << "this id alread exists!\n";
                            return;
                        }
                    }
                    cout << "enter book title ";
                    cin.ignore();
                    getline(cin, title[count]);
                    cout << "enter author name ";
                    getline(cin, authors[count]);
                    // increase count after adding
                    count++;

                    cout << "book added successfully!\n";
                }
                // view all books
                void viewBook(string title[], string authors[], int ids[], int &count)
                {
                    if (count == 0)
                    {
                        cout << "\n no bookin library!\n";
                        return;
                    }
                    cout << "\n ---all books---\n";
                    cout << "total books :" << count << "\n\n";
                    for (int i = 0; i < count; i++)
                    {
                        cout << "book " << i + 1 << "\n";
                        cout << "title :" << title[i] << "\n";
                        cout << " author :" << authors[i] << "\n";
                        cout << "-----------------------------------------\n";
                    }
                }
                // search book
                void searchBook(string title[], string authors[], int ids[], int &count)
                {
                    if (count == 0)
                    {
                        cout << "\n no book to search !\n";
                        return;
                    }
                    int searchid;
                    cout << "\n ---search book---\n";
                    cout << "enter book id ";
                    cin >> searchid;

                    for (int i = 0; i < count; i++)
                    {
                        if (ids[i] == searchid)
                        {
                            cout << "\n book found! \n ";
                            cout << "id" << ids[i] << "\n";
                            cout << "authro : " << authors[i] << "\n";
                            cout << "title " << title[i] << "\n";
                            return;
                        }
                    }
                    cout << "Book not found!\n";
                }
                // delete book
                void deleteBook(string title[], string authors[], int ids[], int &count)
                {
                    if (count == 0)
                    {
                        cout << "\n no book to delete\n";
                        return;
                    }
                    int deleted;
                    cout << "\n ---delete book ---\n ";
                    cout << "enter book id to delete ";
                    cin >> deleted;
                    for (int i = 0; i < count; i++)
                    {
                        if (ids[i] == deleted)
                        {
                            // Shift all books after this one to the left
                            for (int j = i; j < count - 1; j++)
                            {
                                ids[j] = ids[j + 1];
                        
                                title[j] = title[j + 1];
                                authors[j] = authors[j + 1];
                            }
                            count--;
                            cout << "book deleted \n";
                            return;
                        }
                    }
                    cout << "book noy found";

                    // issued book
                    void issueBook(int ids[], string titles[], int &count,
                                   int issuedBookIds[], int issuedMemberIds[],
                                   string memberNames[], int &issuedCount)
                    {
                        if (count == 0)
                        {
                            cout << "\nNo books available!\n";
                            return;
                        }

                        int bookId, memberId;
                        string memberName;

                        cout << "\n--- Issue Book ---\n";
                        cout << "Enter Book ID to issue: ";
                        cin >> bookId;

                        // Check if book exists
                        bool found = false;
                        for (int i = 0; i < count; i++)
                        {
                            if (ids[i] == bookId)
                            {
                                found = true;
                                cout << "Book: " << titles[i] << "\n";
                                break;
                            }
                        }
                        if (!found)
                        {
                            cout << "book not found !\n";
                            return;
                        }
                        //  Check if book is already issued
                        for (int i = 0; i < issuedCount; i++)
                        {
                            if (issuedBookIds[i] == bookid)
                            {
                                cout << "This book is already issued!\n";
                                return;
                            }
                        }

                        // Get member info
                        cout << "Enter Member ID: ";
                        cin >> memberId;
                        cout << "Enter Member Name: ";
                        cin.ignore();
                        getline(cin, memberName);

                        // Save issued record
                        issuedBookIds[issuedCount] = bookId;
                        issuedMemberIds[issuedCount] = memberId;
                        memberNames[issuedCount] = memberName;
                        issuedCount++;

                        cout << "Book issued to " << memberName << " successfully!\n";
                    }
                    // return book
                    void returnBook(int issuedBookIds[], int issuedMemberIds[], string memberNames[], int &issuedCount)
                    
                    {
                        if (issuedCount == 0)
                        {
                            cout << "\n no book are issued\n";
                            return;
                        }
                        int bookid;
                        cout << "\n ---return book ---\n";
                        cout << " enter book id to return ";
                        cin >> bookid;
                        for (int i = 0; i < issuedCount; i++)
                        {
                            if (issuedBookIds[i] == bookId)
                            {
                                cout << "Book returned from " << memberName[i] << "\n";
                                // remove  record by shifting left
                                for (int j = i; j < issuedCount - 1; j++)
                                {
                                    issuedBookIds[j] = issuedBookIds[j + 1];
                                    issuedMemberIds[j] = issuedMemberIds[j + 1];
                                    memberNames[j] = memberNames[j + 1];
                                }

                                issuedCount--;
                                return;
                            }
                        }

                        cout << "No record found for this Book ID!\n";
                    }
                    // view issued books

                    void viewIssuedBooks(int issuedBookIds[], int issuedMemberIds[],
                                         string memberNames[], int issuedCount);
                    {
                        if (issuedCount == 0)
                        {
                            cout << "\nNo books are currently issued!\n";
                            return;
                        }

                        cout << "\n--- Issued Books ---\n";
                        cout << "Total Issued: " << issuedCount << "\n\n";

                        for (int i = 0; i < issuedCount; i++)
                        {
                            cout << "Record " << i + 1 << "\n";
                            cout << "  Book ID    : " << issuedBookIds[i] << "\n";
                            cout << "  Member ID  : " << issuedMemberIds[i] << "\n";
                            cout << "  Member Name: " << memberNames[i] << "\n";
                            cout << "------------------------\n";
                        }
                    }
                }
            }
        }
    }
}