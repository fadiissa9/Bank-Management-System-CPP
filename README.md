# Bank & User Management System 🏦💼

A robust, enterprise-level **C++** console application that serves as a comprehensive **Bank Management System**. This system features advanced role-based access control, flat-file database handling, secure financial transactions, and an administrative panel for user configuration.

---

## 🚀 Key Features

### 1. 🔑 Role-Based Access Control (RBAC)
- Implements secure permission management using **Bitwise Flag Operations** (`&` and `|`).
- Each system user has specific permissions (e.g., viewing clients, updating data, or accessing the administrative portal).
- Features an **Access Denied Gate** that dynamically restricts unauthorized employees.

### 2. 💳 Client Account Operations
- **Show Client List:** Displays structured and formatted tables of all accounts using `std::setw`.
- **CRUD Operations:** Ability to **Add**, **Update**, **Find**, and safely **Delete** clients (using soft-deletion marking).

### 3. 💸 Financial Transactions Module
- **Deposit:** Add dynamic credit amounts directly to a client's profile.
- **Withdraw:** Process secure withdrawals with active balance-validation checks to prevent overdrafts.
- **Total Balance Sheet:** Aggregates and displays the grand total of all deposits managed within the bank database.

### 4. 👥 Administrative Dashboard (Manage Users)
- A separate secure portal dedicated to managing bank tellers and admins.
- Supports managing user accounts, passwords, and custom dynamic permission assignment.
- Built-in security to prevent the hard-coded `Admin` user from being deleted.

---

## 🏗️ Technical Highlights

- **Data Persistence:** Managed via dynamic reading and writing with text databases (`Clients.txt`, `Users.txt`) utilizing `std::fstream`.
- **Memory Optimization:** Leveraged `std::vector` combined with references (`&`) to prevent unnecessary memory copying during processing.
- **Structured Logic:** Uses strict `Enums` for menu operations, paired with `Structs` to model object entities.

---

## 💻 How to Run and Test

1. **Download the Repository:** Clone or download the source code along with the mock files `Clients.txt` and `Users.txt`.
2. **Environment Setup:** Create a new C++ Console project in **Visual Studio**.
3. **Database Setup:** Place `Clients.txt` and `Users.txt` inside the local output directory where your built binary executes.
4. **Compile & Run:** Run the compiler. Log in using your registered admin credentials to configure permissions.

---

## 📄 Database Schema Architecture Examples

### Clients File (`Clients.txt`)
```text
A101/##/1111/##/Fadi El Isa/##/0555xxxxxx/##/8500
A102/##/2222/##/Alice Smith/##/0544xxxxxx/##/3400
