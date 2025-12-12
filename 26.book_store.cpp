#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

vector<string> splitCSV(const string& line) {
    vector<string> result;
    stringstream ss(line);
    string item;
    
    while (getline(ss, item, ',')) {
        // Αφαίρεση κενών στην αρχή και στο τέλος
        size_t start = item.find_first_not_of(" \t");
        size_t end = item.find_last_not_of(" \t");
        string trimmed;
        if (start != string::npos && end != string::npos)
            trimmed = item.substr(start, end - start + 1);
        else
            trimmed = "";
        result.push_back(trimmed);
    }
    
    return result;
}

class book {
    private:
    int bookId;
    std::string title;
    std::string author;
    int publishedYear;
    bool read;
    double cost;
    int stock;

    //CONSTRUCTOR
    public:
    book(int bookId, std::string title, std::string author, int publishedYear,double cost, int stock){
        this->bookId=bookId;
        this->title=title;
        this-> author=author;
        this->publishedYear = publishedYear;
        this->cost = cost;
        this->stock = stock;
    }

    void printINFO(){
        std::cout<<"-------------------------------------\n";
        std::cout<<"BOOK ID: "<<bookId<<'\n';
        std::cout<<"TITLE: "<<title<<'\n';
        std::cout<<"AUTHOR: "<<author<<'\n';
        std::cout<<"PUBLISHED YEAR: "<<publishedYear<<'\n';
        std::cout<<"COST: "<<cost<<"$\n";
        std::cout<<"STOCK: "<<stock<<'\n';
        std::cout<<"-------------------------------------\n";
    }

    int getId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getYear() const { return publishedYear; }
    double getCost() const { return cost; }
    int getStock() const { return stock; }
    void reduceStock(int qty) { stock -= qty; }

    //INSERT BOOK
    static void insertBook(){
    std::string filename = "book_store.csv";
    std::string newBook;
    std::cout << "ENTER NEW BOOK;[y/n] \n";
    std::cin >> newBook;
    std::cin.ignore(); // Αδειάζει το buffer για να μην παρεμβαίνει στο επόμενο getline

    if (newBook == "y"){
        std::ofstream out(filename, std::ios::app); //ΑΝΟΙΓΕΙ ΤΟ ΑΡΧΕΙΟ ΚΑΙ ΔΕΝ ΚΑΝΕΙ OVERWRITE

        if (!out){
            std::cerr << "ERROR! FILE CAN'T OPEN" << filename;
            return ;
        }

        int bookId,publishedYear,stock;
        std::string title,author;
        double cost;
        std::cout << "ENTER BOOK ID. ENTER O(ZERO) FOR TERMINATION! \n";

        while(true){
            std::cout << "ID: ";
            std::cin >> bookId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (bookId==0){
                break;
            }

            std::cout << "\nTITLE: ";
            std::getline(std::cin, title);

            std::cout << "\nAUTHOR: ";
            std::getline(std::cin, author);

            std::cout <<"\n PUBLISHED YEAR: ";
            std::cin >> publishedYear;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "\n COST: ";
            std::cin >> cost;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "\n STOCK: ";
            std::cin >> stock;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            out << bookId << " , " << title << " , " << author << " , " << publishedYear <<  " , " << cost << " , " << stock << '\n'; //ΓΡΑΦΟΥΜΕ ΤΗΝ ΓΡΑΜΜΗ ΚΑΙ NEW LINE
        }
        out.close();
        std::cout << "THE NEW REGISTRATION IS COMPLETED IN " << filename << '\n';
    }

    }

    //DISPLAY AVAILABLE BOOKS
    static void displayAvailableBooks(){
        std::string filename = "book_store.csv";
        std::ifstream inputFile(filename);
        if (!inputFile.is_open()) {
            std::cerr << "ERROR! FILE CAN'T BE OPENED ";
            return;
        }

        std::string line;
        vector<std::string> headers;
        if (std::getline(inputFile, line)) {
            headers = splitCSV(line);
        }

        while (std::getline(inputFile, line)) {
            vector<std::string> rowData = splitCSV(line);

            if (!rowData.empty() && rowData.size() >= 6) {
                try {
                    int id = std::stoi(rowData[0]);
                    std::string title = rowData[1];
                    std::string author = rowData[2];
                    int year = std::stoi(rowData[3]);
                    double cost = std::stod(rowData[4]);
                    int stock = std::stoi(rowData[5]);
                    if (stock > 0) {
                        book b(id, title, author, year, cost, stock);
                        b.printINFO();
                    }
                } catch (const std::exception&) {
                    // Skip invalid lines
                }
            }
        }

        inputFile.close();
    }

   
};

int main(){
    int bookId;
    string filename = "book_store.csv";
    string line;
    vector<string> headers;
    int choice;
    vector<book> books;

    bool foundBook = false;

    int bookIndex = -1;

    cout <<"INSERT BOOK (1), SEARCH BOOK (2), DISPLAY AVAILABLE BOOKS (3): ";
    cin >> choice;
    switch(choice){
        case 1: {
            book::insertBook();
            break;
        }

        case 2: {
            // Εισαγωγή ID book
            std::cout << "\nGIVE BOOK ID: ";
            std::cin >> bookId;
            
            // Άνοιγμα αρχείου
            std::ifstream inputFile(filename);
            if (!inputFile.is_open()) {
                std::cerr << "ERROR! FILE CAN'T BE OPENED ";
                return 1;
            }

            // Διάβασμα κεφαλίδας (πρώτη γραμμή)
            if (std::getline(inputFile, line)) {
                headers = splitCSV(line);
            }
            
            // Διάβασμα υπόλοιπων γραμμών
            int lineNum = 0;
            while (getline(inputFile, line)) {
                vector<string> rowData = splitCSV(line);
                
                if (!rowData.empty() && rowData.size() >= 6) {
                    try {
                        int id = stoi(rowData[0]);
                        string title = rowData[1];
                        string author = rowData[2];
                        int year = stoi(rowData[3]);
                        double cost = stod(rowData[4]);
                        int stock = stoi(rowData[5]);
                        book b(id, title, author, year, cost, stock);
                        if (id == bookId) {
                            foundBook = true;
                            bookIndex = lineNum;
                        }
                        books.push_back(b);
                    } catch (const exception&) {
                        // Skip invalid lines
                    }
                }
                lineNum++;
            }

            inputFile.close();

            if (foundBook) {
                books[bookIndex].printINFO();
                char buy;
                cout << "Do you want to buy this book? (y/n): ";
                cin >> buy;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (buy == 'y' || buy == 'Y') {
                    int quantity;
                    cout << "How many? ";
                    cin >> quantity;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    if (quantity > books[bookIndex].getStock()) {
                        cout << "Not enough stock. Available: " << books[bookIndex].getStock() << endl;
                    } else {
                        books[bookIndex].reduceStock(quantity);
                        // rewrite CSV
                        ofstream out(filename);
                        if (!out) {
                            cerr << "Error opening file for update" << endl;
                            return 1;
                        }
                        out << "BOOK ID , TITLE , AUTHOR , PUBLISHED YEAR , COST ($) , STOCK\n";
                        for (const auto& b : books) {
                            out << b.getId() << " , " << b.getTitle() << " , " << b.getAuthor() << " , " << b.getYear() << " , " << b.getCost() << " , " << b.getStock() << '\n';
                        }
                        out.close();
                        cout << "Purchase successful. Stock updated." << endl;
                    }
                }
            } else {
                cout << "Book with ID " << bookId << " not found." << endl;
                return 1;
            }
            break;
        }

        case 3: {
            book::displayAvailableBooks();
            break;
        }

        default: {
            cout << "ERROR! INVALID OPTION";
            return 1;
        }
    }

    return 0;

}