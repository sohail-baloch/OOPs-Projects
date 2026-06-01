#ifndef MOBILESTORE_H
#define MOBILESTORE_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

// ==================== CONSTANTS ====================
const int MAX = 100;
const string STOCK_FILE    = "mobile_stock.txt";
const string SUPPLIER_FILE = "suppliers.txt";
const string REPORT_FILE   = "report.txt";
const string LOGIN_FILE    = "login.txt";
const string SALES_FILE    = "salesFile.txt";
const string INVOICE_FILE  = "last_invoice.txt";
const string FINANCE_FILE  = "finance.txt";   // <-- NEW: persists sales + expenses


// ==================== LOGIN CLASS ====================
class Login {
private:
    string username;
    string password;

public:
    Login();
    void loadCredentials();
    void saveCredentials();
    bool authenticate(const string& u, const string& p);
    void doLogin();
    void changeLogin();
};


// ==================== MOBILE CLASS ====================
class Mobile {
public:
    string imei;
    string name;
    string model;
    int    price;

    Mobile();
    Mobile(string imei, string name, string model, int price);
};


// ==================== INVENTORY CLASS ====================
class Inventory {
private:
    Mobile mobiles[MAX];
    int    mobileCount;

    void saveMobileData();
    void addMobileToFile(int index);

public:
    Inventory();
    void loadMobileData();
    void addMobile();
    void updateMobile();
    void deleteMobile();
    void searchMobile();
    void viewMobiles();
    void viewSoldMobiles();

    // Returns selling price on success, -1 if IMEI not found
    int sellMobile(const string& searchImei,
                   const string& customerName,
                   const string& phone,
                   const string& cnic);
};


// ==================== SUPPLIER CLASS ====================
class Supplier {
public:
    string name;
    string phone;
    string cnic;
    int    payable;
    int    receivable;

    Supplier();
};


// ==================== SUPPLIER MANAGER CLASS ====================
class SupplierManager {
private:
    Supplier suppliers[MAX];
    int      supplierCount;

    void saveSupplierData();
    void addSupplierToFile(int index);

public:
    SupplierManager();
    void loadSupplierData();
    void addSupplier();
    void updateSupplier();
    void deleteSupplier();
    void viewSuppliers();
    void supplierMenu();
};


// ==================== FINANCE CLASS ====================
class Finance {
private:
    int totalSales;   // cumulative — loaded from file and updated every sale
    int salesCount;
    int rent;
    int electricity;
    int otherExp;
    int totalPurchase;

    void saveFinanceData();   // persists all finance fields to FINANCE_FILE

public:
    Finance();
    void loadFinanceData();   // called on startup by Store
    void addSale(int amount); // called by Store after every successful sell
    void enterExpenses();
    void showReport();
};


// ==================== STORE CLASS (Facade) ====================

class Store {
private:
    Login           loginManager;
    Inventory       inventory;
    SupplierManager supplierManager;
    Finance         finance;

    void inventoryMenu();   

public:
    Store();
    void run();
    void mainMenu();
};

#endif 
