#include <iostream>
#include <string>
using namespace std;

class LibraryBook {
private:
    int bookId;
    string bookTitle;
    string authorName;
    int numberOfCopies;
    float price;

    static int totalRecords;

public:
    // Default constructor
    LibraryBook() {
        bookId = 0;
        bookTitle = "";
        authorName = "";
        numberOfCopies = 0;
        price = 0;
        totalRecords++;
    }

    // Parameterized constructor
    LibraryBook(int id, string title, string author,
                int copies, float p) {
        bookId = id;
        bookTitle = title;
        authorName = author;
        numberOfCopies = copies;
        price = p;
        totalRecords++;
    }

    // Copy constructor
    LibraryBook(const LibraryBook& b) {
        bookId = b.bookId;
        bookTitle = b.bookTitle;
        authorName = b.authorName;
        numberOfCopies = b.numberOfCopies;
        price = b.price;
        totalRecords++;
    }

    // Destructor
    ~LibraryBook() {
        totalRecords--;
    }

    // Input function
    void input() {
        cout << "Enter Book ID: ";
        cin >> bookId;

        cout << "Enter Book Title: ";
        getline(cin >> ws, bookTitle);

        cout << "Enter Author Name: ";
        getline(cin, authorName);

        cout << "Enter Number of Copies: ";
        cin >> numberOfCopies;

        cout << "Enter Price: ";
        cin >> price;
    }

    void display() const;

    // Pointer to price
    const float* getPricePointer() const {
        return &price;
    }

    // Reference to copies
    int& getCopiesReference() {
        return numberOfCopies;
    }

    float getValue() const {
        return numberOfCopies * price;
    }

    // String length
    int getTitleLength() const {
        return bookTitle.length();
    }

    static int getTotalRecords() {
        return totalRecords;
    }
};

// Static data member
int LibraryBook::totalRecords = 0;

// Function defined outside class
void LibraryBook::display() const {
    cout << "\nBook ID: " << bookId;
    cout << "\nBook Title: " << bookTitle;
    cout << "\nAuthor Name: " << authorName;
    cout << "\nNumber of Copies: " << numberOfCopies;
    cout << "\nPrice: " << price << endl;
}

// Calculate total value
float calculateTotalValue(const LibraryBook books[], int n) {
    float total = 0;

    for (int i = 0; i < n; i++) {
        total += books[i].getValue();
    }

    return total;
}

// Update copies using reference
void updateCopies(int& copies, int newCopies) {
    if (newCopies >= 0) {
        copies = newCopies;
    }
}

int main() {
    // Array of objects
    LibraryBook books[3];

    for (int i = 0; i < 3; i++) {
        cout << "\nEnter details of Book " << i + 1 << endl;
        books[i].input();
    }

    cout << "\n--- Book Details ---\n";

    for (int i = 0; i < 3; i++) {
        books[i].display();
    }

    int choice;
    cout << "\nSelect a book (1-3): ";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cout << "Invalid selection.\n";
        return 1;
    }

    int index = choice - 1;

    // Access price using pointer
    const float* pricePtr = books[index].getPricePointer();
    cout << "Selected Book Price: " << *pricePtr << endl;

    // Update copies using reference
    int newCopies;
    cout << "Enter Updated Number of Copies: ";
    cin >> newCopies;

    updateCopies(books[index].getCopiesReference(), newCopies);

    cout << "\n--- Updated Book Details ---\n";
    books[index].display();

    cout << "Book Title Length: "
         << books[index].getTitleLength() << endl;

    // Copy constructor
    LibraryBook copiedBook = books[index];

    cout << "\n--- Copied Book ---\n";
    copiedBook.display();

    cout << "\nTotal Library Value: "
         << calculateTotalValue(books, 3) << endl;

    cout << "Total Book Records (including copy): "
         << LibraryBook::getTotalRecords() << endl;

    return 0;
}