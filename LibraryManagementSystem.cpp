
#include <iostream>

#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Maximum size of Queue and Stack
const int MAX = 100;

// Book structure
struct Book
{
    int id;
    string title;
    string author;
    bool available;
    Book* next;
};

// Linked List class
class Library
{
private:
    Book* head;

public:

    Library()
    {
        head = NULL;
    }

    // Add a new book
    void addBook()
    {
        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (id <= 0)
        {
            cout << "Invalid Book ID!\n";
            return;
        }

        if (searchBook(id) != NULL)
        {
            cout << "Book ID already exists!\n";
            return;
        }

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        if (title.empty() || author.empty())
        {
            cout << "Title and author cannot be empty!\n";
            return;
        }

        Book* newBook = new Book;

        newBook->id = id;
        newBook->title = title;
        newBook->author = author;
        newBook->available = true;
        newBook->next = NULL;

        // Insert at end of Linked List
        if (head == NULL)
        {
            head = newBook;
        }
        else
        {
            Book* temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newBook;
        }

        cout << "\nBook added successfully!\n";
    }

    // Search a book by ID
    Book* searchBook(int id)
    {
        Book* temp = head;

        while (temp != NULL)
        {
            if (temp->id == id)
            {
                return temp;
            }

            temp = temp->next;
        }

        return NULL;
    }

    void searchBookMenu()
    {
        int id;

        cout << "\nEnter Book ID to search: ";
        cin >> id;

        Book* temp = searchBook(id);

        if (temp == NULL)
        {
            cout << "Book not found!\n";
        }
        else
        {
            cout << "\nBook Found!\n";
            cout << "Book ID: " << temp->id << endl;
            cout << "Title: " << temp->title << endl;
            cout << "Author: " << temp->author << endl;

            if (temp->available)
                cout << "Status: Available\n";
            else
                cout << "Status: Issued\n";
        }
    }

    // Delete a book
    void deleteBook()
    {
        int id;

        cout << "\nEnter Book ID to delete: ";
        cin >> id;

        Book* temp = head;
        Book* previous = NULL;

        while (temp != NULL && temp->id != id)
        {
            previous = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            cout << "Book not found!\n";
            return;
        }

        if (!temp->available)
        {
            cout << "Cannot delete an issued book!\n";
            return;
        }

        if (previous == NULL)
        {
            head = temp->next;
        }
        else
        {
            previous->next = temp->next;
        }

        delete temp;

        cout << "Book deleted successfully!\n";
    }

    // Display all books (Traversal)
    void displayBooks()
    {
        if (head == NULL)
        {
            cout << "\nNo books available in library!\n";
            return;
        }

        Book* temp = head;

        cout << "\n========== BOOK RECORDS ==========\n";

        while (temp != NULL)
        {
            cout << "\nBook ID: " << temp->id << endl;
            cout << "Title: " << temp->title << endl;
            cout << "Author: " << temp->author << endl;

            if (temp->available)
                cout << "Status: Available\n";
            else
                cout << "Status: Issued\n";

            temp = temp->next;
        }
    }

    // Issue a book
    bool issueBook(int id)
    {
        Book* temp = searchBook(id);

        if (temp == NULL)
        {
            cout << "Book does not exist!\n";
            return false;
        }

        if (!temp->available)
        {
            cout << "Book is already issued!\n";
            return false;
        }

        temp->available = false;

        cout << "Book issued successfully!\n";
        return true;
    }

    // Return a book
    bool returnBook(int id)
    {
        Book* temp = searchBook(id);

        if (temp == NULL)
        {
            cout << "Book does not exist!\n";
            return false;
        }

        if (temp->available)
        {
            cout << "This book is already available!\n";
            return false;
        }

        temp->available = true;

        cout << "Book returned successfully!\n";
        return true;
    }

    // Destructor to free Linked List memory
    ~Library()
    {
        Book* temp = head;

        while (temp != NULL)
        {
            Book* nextBook = temp->next;
            delete temp;
            temp = nextBook;
        }
    }
};

// Queue for book issue requests
class RequestQueue
{
private:
    int requests[MAX];
    int front;
    int rear;
    int count;

public:

    RequestQueue()
    {
        front = 0;
        rear = -1;
        count = 0;
    }

    // Insert request (Enqueue)
    void enqueue(int id)
    {
        if (count == MAX)
        {
            cout << "Request Queue is full!\n";
            return;
        }

        rear = (rear + 1) % MAX;
        requests[rear] = id;
        count++;

        cout << "Issue request added to Queue!\n";
    }

    // Remove request (Dequeue)
    bool dequeue(int& id)
    {
        if (count == 0)
        {
            cout << "Request Queue is empty!\n";
            return false;
        }

        id = requests[front];
        front = (front + 1) % MAX;
        count--;

        return true;
    }

    // Display Queue
    void displayQueue()
    {
        if (count == 0)
        {
            cout << "\nNo pending requests!\n";
            return;
        }

        cout << "\n========== ISSUE REQUESTS ==========\n";

        for (int i = 0; i < count; i++)
        {
            int index = (front + i) % MAX;
            cout << "Request Book ID: " << requests[index] << endl;
        }
    }

    bool isEmpty()
    {
        return count == 0;
    }
};

// Stack for recently returned books
class ReturnStack
{
private:
    int returnedBooks[MAX];
    int top;

public:

    ReturnStack()
    {
        top = -1;
    }

    // Insert returned book (Push)
    void push(int id)
    {
        if (top == MAX - 1)
        {
            cout << "Return Stack is full!\n";
            return;
        }

        top++;
        returnedBooks[top] = id;
    }

    // Remove returned book (Pop)
    void pop()
    {
        if (top == -1)
        {
            cout << "Return Stack is empty!\n";
            return;
        }

        cout << "Removed Book ID: " << returnedBooks[top] << endl;
        top--;
    }

    // Display Stack
    void displayStack()
    {
        if (top == -1)
        {
            cout << "\nNo returned books available!\n";
            return;
        }

        cout << "\n===== RECENTLY RETURNED BOOKS =====\n";

        for (int i = top; i >= 0; i--)
        {
            cout << "Book ID: " << returnedBooks[i] << endl;
        }
    }
};

// Main Function
int main()
{
    Library library;
    RequestQueue queue;
    ReturnStack stack;

    int choice;
    int id;

    do
    {
        cout << "\n\n";
        cout << "====================================\n";
        cout << "       LIBRARY MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Delete Book\n";
        cout << "5. Add Book Issue Request\n";
        cout << "6. Process Next Issue Request\n";
        cout << "7. Return Book\n";
        cout << "8. Display Issue Requests\n";
        cout << "9. Display Recently Returned Books\n";
        cout << "10. Remove Latest Returned Record\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            library.addBook();
            break;

        case 2:
            library.displayBooks();
            break;

        case 3:
            library.searchBookMenu();
            break;

        case 4:
            library.deleteBook();
            break;

        case 5:
            cout << "Enter Book ID for issue request: ";
            cin >> id;

            if (id > 0)
                queue.enqueue(id);
            else
                cout << "Invalid Book ID!\n";
            break;

        case 6:
        {
            int requestID;

            if (queue.dequeue(requestID))
            {
                cout << "\nProcessing request for Book ID: "
                    << requestID << endl;

                library.issueBook(requestID);
            }
            break;
        }

        case 7:
            cout << "Enter Book ID to return: ";
            cin >> id;

            if (id > 0 && library.returnBook(id))
            {
                stack.push(id);
            }
            else if (id <= 0)
            {
                cout << "Invalid Book ID!\n";
            }
            break;

        case 8:
            queue.displayQueue();
            break;

        case 9:
            stack.displayStack();
            break;

        case 10:
            stack.pop();
            break;

        case 0:
            cout << "\nThank you for using Library Management System!\n";
            break;

        default:
            cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}

