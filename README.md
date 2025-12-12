# 📚 Book Store Management System (C++)

The **Book Store Management System** is a simple C++ application that manages books using a CSV file as storage.  
It supports:

- ➕ Adding new books to the CSV file
- 🔍 Searching for a book by Book ID
- 🛒 Purchasing books (with stock update)
- 📄 Displaying all available books (stock > 0)

The program runs through the terminal and reads/writes data from/to `book_store.csv`.

---

## 🚀 Features

### 1️⃣ Insert Book
Allows the user to insert new book records into `book_store.csv`.

### 2️⃣ Search Book
Searches for a book by its **Book ID**.  
If found, the program displays the book's information and allows the user to purchase it.

### 3️⃣ Display Available Books
Shows all books that have stock greater than zero.

---

## 📂 Project Structure

project/
│── 26.book_store.cpp # Main application source code
│── book_store.csv # CSV file containing book data
│── README.md # Documentation

---

## 🛠️ Compile & Run

### Compile:
```bash
g++ 26.book_store.cpp -o bookstore
Run:
./bookstore
📌 CSV File Format
The program expects the CSV file to follow this structure:
BOOK ID , TITLE , AUTHOR , PUBLISHED YEAR , COST ($) , STOCK
1 , Dune , Frank Herbert , 1965 , 15.5 , 12
🧱 Technologies Used
C++17
File I/O (ifstream / ofstream)
CSV parsing
Vectors & string utilities
🤝 Contributing
Contributions are welcome!
Feel free to open an issue or submit a pull request.
📜 License
This project is available under the MIT License.
