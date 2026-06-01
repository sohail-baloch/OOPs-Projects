#include "MobileStore.h"
#include<iomanip>

// ================================================================
//  LOGIN
// ================================================================

Login::Login() {
    username = "admin";
    password = "1234";
    loadCredentials();
}

void Login::loadCredentials() {
    ifstream in(LOGIN_FILE);
    if (in.is_open()) {
        getline(in, username);
        getline(in, password);
        in.close();
    } else {
        saveCredentials();   // create file with defaults on first run
    }
}

void Login::saveCredentials() {
    ofstream out(LOGIN_FILE);
    if (out.is_open()) {
        out << username << "\n" << password << "\n";
        out.close();
    } else {
        cout << "Could not save login credentials." << endl;
    }
}

bool Login::authenticate(const string& u, const string& p) {
    return (u == username && p == password);
}

void Login::doLogin() {
    string u, p;
    int attempts    = 0;
    const int LIMIT = 3;

    do {
        cout << "\n===== LOGIN =====\n";
        cout << "Username: ";  getline(cin, u);
        cout << "Password: ";  getline(cin, p);

        if (!authenticate(u, p)) {
            attempts++;
            int left = LIMIT - attempts;
            if (left > 0)
                cout << "Wrong credentials! " << left << " attempt(s) left.\n";
            else {
                cout << "Too many failed attempts. Exiting.\n";
                exit(1);
            }
        }
    } while (!authenticate(u, p));

    cout << "Login Successful!\n";
}

void Login::changeLogin() {
    string confirm, newUser, newPass;

    cout << "Enter Current Password to confirm: ";
    getline(cin, confirm);
    if (confirm != password) {
        cout << "Incorrect current password. Change aborted.\n";
        return;
    }

    cout << "New Username: "; getline(cin, newUser);
    cout << "New Password: "; getline(cin, newPass);

    if (newUser.empty() || newPass.empty()) {
        cout << "Username/Password cannot be empty.\n";
        return;
    }

    username = newUser;
    password = newPass;
    saveCredentials();
    cout << "Login information changed successfully!\n";
}


// ================================================================
//  MOBILE
// ================================================================

Mobile::Mobile() : price(0) {}

Mobile::Mobile(string imei, string name, string model, int price)
    : imei(imei), name(name), model(model), price(price) {}


// ================================================================
//  INVENTORY
// ================================================================

Inventory::Inventory() : mobileCount(0) {}

void Inventory::addMobileToFile(int index) {
    ofstream out(STOCK_FILE, ios::app);
    if (out.is_open()) {
        out << mobiles[index].name  << ","
            << mobiles[index].model << ","
            << mobiles[index].imei  << ","
            << mobiles[index].price << "\n";
        out.close();
    }
}

void Inventory::saveMobileData() {
    ofstream out(STOCK_FILE);
    if (out.is_open()) {
        out << "Name,Model,IMEI,Price\n";
        for (int i = 0; i < mobileCount; i++) {
            out << mobiles[i].name  << ","
                << mobiles[i].model << ","
                << mobiles[i].imei  << ","
                << mobiles[i].price << "\n";
        }
        out.close();
    }
}

void Inventory::loadMobileData() {
    ifstream in(STOCK_FILE);
    if (!in.is_open()) return;

    string line, header;
    getline(in, header);
    mobileCount = 0;

    while (getline(in, line) && mobileCount < MAX) {
        if (line.empty()) continue;
        stringstream ss(line);
        string p;
        getline(ss, mobiles[mobileCount].name,  ',');
        getline(ss, mobiles[mobileCount].model, ',');
        getline(ss, mobiles[mobileCount].imei,  ',');
        getline(ss, p, ',');
        mobiles[mobileCount].price = stoi(p);
        mobileCount++;
    }
    in.close();
}

void Inventory::addMobile() {
    if (mobileCount >= MAX) { cout << "Stock is full!\n"; return; }

    Mobile m;
    cout << "Enter Mobile Name : "; getline(cin, m.name);
    cout << "Enter Mobile Model: "; getline(cin, m.model);

    bool duplicate;
    do {
        duplicate = false;
        cout << "Enter IMEI         : "; getline(cin, m.imei);
        for (int i = 0; i < mobileCount; i++) {
            if (mobiles[i].imei == m.imei) {
                duplicate = true;
                cout << "IMEI already exists! Please re-enter.\n";
                break;
            }
        }
    } while (duplicate);

    cout << "Purchase Price    : "; cin >> m.price; cin.ignore();

    mobiles[mobileCount] = m;
    addMobileToFile(mobileCount);
    mobileCount++;
    cout << "Mobile Added Successfully!\n";
}

void Inventory::updateMobile() {
    string info;
    cout << "Enter IMEI to Update: "; getline(cin, info);

    for (int i = 0; i < mobileCount; i++) {
        if (mobiles[i].imei == info) {
            cout << "New Name : "; getline(cin, mobiles[i].name);
            cout << "New Model: "; getline(cin, mobiles[i].model);
            cout << "New Price: "; cin >> mobiles[i].price; cin.ignore();
            saveMobileData();
            cout << "Updated Successfully!\n";
            return;
        }
    }
    cout << "Mobile not Found!\n";
}

void Inventory::deleteMobile() {
    string info;
    cout << "Enter IMEI to Delete: "; getline(cin, info);

    for (int i = 0; i < mobileCount; i++) {
        if (mobiles[i].imei == info) {
            for (int j = i; j < mobileCount - 1; j++)
                mobiles[j] = mobiles[j + 1];
            mobileCount--;
            saveMobileData();
            cout << "Mobile Deleted Successfully!\n";
            return;
        }
    }
    cout << "Mobile not Found!\n";
}

// FIXED: Yeh function ab strictly (Selling Price - Purchase Price) ka profit margin nikalega aur return karega
int Inventory::sellMobile(const string& searchImei,
                          const string& customerName,
                          const string& phone,
                          const string& cnic) {
    for (int i = 0; i < mobileCount; i++) {
        if (mobiles[i].imei == searchImei) {

            int sellingPrice;
            cout << "Selling Price: "; cin >> sellingPrice; cin.ignore();

            int purchasePrice = mobiles[i].price; // Original mobile cost
            int netProfit = sellingPrice - purchasePrice; // Profit margin calculate ho raha hai

            // ---- Build invoice ----
            string inv =
                "\n---------------------------\n"
                "      MOBILE INVOICE       \n"
                "---------------------------\n"
                "Customer : " + customerName + "\n"
                "Phone    : " + phone        + "\n"
                "CNIC     : " + cnic         + "\n"
                "Mobile   : " + mobiles[i].name + " (" + mobiles[i].model + ")\n"
                "IMEI     : " + mobiles[i].imei + "\n"
                "Cost Price: Rs. " + to_string(purchasePrice) + "\n"
                "Sold Price: Rs. " + to_string(sellingPrice) + "\n"
                "Earned Profit: Rs. " + to_string(netProfit) + "\n"
                "---------------------------\n";

            // Overwrite last invoice file
            ofstream invoiceFile(INVOICE_FILE);
            if (invoiceFile.is_open()) { invoiceFile << inv; invoiceFile.close(); }

            // Append to all-time sales log
            ofstream salesFile(SALES_FILE, ios::app);
            if (salesFile.is_open()) {
                salesFile << customerName      << ","
                          << phone             << ","
                          << cnic              << ","
                          << mobiles[i].name   << ","
                          << mobiles[i].model  << ","
                          << mobiles[i].imei   << ","
                          << sellingPrice      << "\n";
                salesFile.close();
            }

            cout << inv;


            // Remove from stock
            for (int j = i; j < mobileCount - 1; j++)
                mobiles[j] = mobiles[j + 1];
            mobileCount--;
            saveMobileData();

            return netProfit;  
        }
    }
    return -1;   // IMEI not found
}

void Inventory::searchMobile() {
    string info;
    bool found = false;
    cout << "Enter IMEI / Name / Model: "; getline(cin, info);

    for (int i = 0; i < mobileCount; i++) {
        if (mobiles[i].imei == info || mobiles[i].name == info || mobiles[i].model == info) {
            cout << "\nMobile Found:"
                 << "\n  Name : " << mobiles[i].name
                 << "\n  Model: " << mobiles[i].model
                 << "\n  IMEI : " << mobiles[i].imei
                 << "\n  Price: Rs. " << mobiles[i].price << "\n";
            found = true;
        }
    }
    if (!found) cout << "Mobile not Found!\n";
}

void Inventory::viewMobiles() {
    if (mobileCount == 0) { cout << "Inventory is Empty!\n"; return; }

    cout << "\n--- Current Stock (" << mobileCount << " items) ---\n";
    for (int i = 0; i < mobileCount; i++) {
        cout << i + 1
             << ") " << mobiles[i].name
             << " | " << mobiles[i].model
             << " | IMEI: " << mobiles[i].imei
             << " | Rs. " << mobiles[i].price << "\n";
    }
}

void Inventory::viewSoldMobiles() {
    ifstream in(SALES_FILE);
    if (!in.is_open()) {
        cout << "No sales history found (File is empty).\n";
        return;
    }

    string line;
    cout << "\n================= SOLD MOBILES HISTORY =================\n";
    cout << left << setw(15) << "Customer" << setw(13) << "Phone" 
         << setw(15) << "Mobile (Model)" << setw(15) << "IMEI" << "Price Sold\n";
    cout << "------------------------------------------------------------------------\n";

    int count = 0;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string cname, phone, cnic, mname, model, imei, price;

        getline(ss, cname, ',');
        getline(ss, phone, ',');
        getline(ss, cnic, ',');
        getline(ss, mname, ',');
        getline(ss, model, ',');
        getline(ss, imei, ',');
        getline(ss, price, ',');

        cout << left << setw(15) << cname 
             << setw(13) << phone 
             << setw(15) << (mname + " (" + model + ")")
             << setw(15) << imei 
             << "Rs. " << price << "\n";
        count++;
    }
    in.close();
    
    if(count == 0) {
        cout << "No records available.\n";
    }
    cout << "========================================================================\n";
}


// ================================================================
//  SUPPLIER
// ================================================================

Supplier::Supplier() : payable(0), receivable(0) {}


// ================================================================
//  SUPPLIER MANAGER
// ================================================================

SupplierManager::SupplierManager() : supplierCount(0) {}

void SupplierManager::addSupplierToFile(int index) {
    ofstream out(SUPPLIER_FILE, ios::app);
    if (out.is_open()) {
        out << suppliers[index].name       << ","
            << suppliers[index].phone      << ","
            << suppliers[index].cnic       << ","
            << suppliers[index].payable    << ","
            << suppliers[index].receivable << "\n";
        out.close();
    }
}

void SupplierManager::saveSupplierData() {
    ofstream out(SUPPLIER_FILE);
    if (out.is_open()) {
        out << "Name,Phone,CNIC,Payable,Receivable\n";
        for (int i = 0; i < supplierCount; i++) {
            out << suppliers[i].name       << ","
                << suppliers[i].phone      << ","
                << suppliers[i].cnic       << ","
                << suppliers[i].payable    << ","
                << suppliers[i].receivable << "\n";
        }
        out.close();
    }
}

void SupplierManager::loadSupplierData() {
    ifstream in(SUPPLIER_FILE);
    if (!in.is_open()) return;

    string line, header;
    getline(in, header);
    supplierCount = 0;

    while (getline(in, line) && supplierCount < MAX) {
        if (line.empty()) continue;
        stringstream ss(line);
        string p, r;
        getline(ss, suppliers[supplierCount].name,  ',');
        getline(ss, suppliers[supplierCount].phone, ',');
        getline(ss, suppliers[supplierCount].cnic,  ',');
        getline(ss, p, ',');
        getline(ss, r, ',');
        suppliers[supplierCount].payable    = stoi(p);
        suppliers[supplierCount].receivable = stoi(r);
        supplierCount++;
    }
    in.close();
}

void SupplierManager::addSupplier() {
    if (supplierCount >= MAX) { cout << "Supplier list is full!\n"; return; }

    Supplier s;
    cout << "Name      : "; getline(cin, s.name);
    cout << "Phone     : "; getline(cin, s.phone);
    cout << "CNIC      : "; getline(cin, s.cnic);
    cout << "Payable   : "; cin >> s.payable;    cin.ignore();
    cout << "Receivable: "; cin >> s.receivable; cin.ignore();

    suppliers[supplierCount] = s;
    addSupplierToFile(supplierCount);
    supplierCount++;
    cout << "Supplier Added!\n";
}

void SupplierManager::updateSupplier() {
    string cnic;
    cout << "Enter Supplier CNIC: "; getline(cin, cnic);

    for (int i = 0; i < supplierCount; i++) {
        if (suppliers[i].cnic == cnic) {
            cout << "New Name      : "; getline(cin, suppliers[i].name);
            cout << "New Phone     : "; getline(cin, suppliers[i].phone);
            cout << "New Payable   : "; cin >> suppliers[i].payable;    cin.ignore();
            cout << "New Receivable: "; cin >> suppliers[i].receivable; cin.ignore();
            saveSupplierData();
            cout << "Supplier Updated!\n";
            return;
        }
    }
    cout << "Supplier not Found!\n";
}

void SupplierManager::deleteSupplier() {
    string cnic;
    cout << "Enter Supplier CNIC: "; getline(cin, cnic);

    for (int i = 0; i < supplierCount; i++) {
        if (suppliers[i].cnic == cnic) {
            for (int j = i; j < supplierCount - 1; j++)
                suppliers[j] = suppliers[j + 1];
            supplierCount--;
            saveSupplierData();
            cout << "Supplier Deleted!\n";
            return;
        }
    }
    cout << "Supplier not Found!\n";
}

void SupplierManager::viewSuppliers() {
    if (supplierCount == 0) { cout << "No suppliers on record.\n"; return; }

    cout << "\n--- Suppliers ---\n";
    for (int i = 0; i < supplierCount; i++) {
        cout << i + 1
             << ") " << suppliers[i].name
             << " | CNIC: "       << suppliers[i].cnic
             << " | Phone: "      << suppliers[i].phone
             << " | Payable: "    << suppliers[i].payable
             << " | Receivable: " << suppliers[i].receivable << "\n";
    }
}

void SupplierManager::supplierMenu() {
    int choice;
    do {
        cout << "\n--- Supplier Menu ---\n"
             << "1. Add Supplier\n2. Update Supplier\n3. Delete Supplier\n4. View Suppliers\n0. Back\n"
             << "Choice: ";
        cin >> choice; cin.ignore();

        switch (choice) {
            case 1: addSupplier();    break;
            case 2: updateSupplier(); break;
            case 3: deleteSupplier(); break;
            case 4: viewSuppliers();  break;
            case 0: break;
            default: cout << "Invalid Choice!\n";
        }
    } while (choice != 0);
}


// ================================================================
//  FINANCE
// ================================================================

Finance::Finance()
    : totalSales(0), salesCount(0),
      rent(0), electricity(0), otherExp(0) {}

void Finance::loadFinanceData() {
    ifstream in(FINANCE_FILE);
    if (!in.is_open()) return;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string key, val;
        getline(ss, key, '=');
        getline(ss, val, '=');
        if      (key == "totalSales")  totalSales  = stoi(val); // This tracks purely profit margins now
        else if (key == "salesCount")  salesCount  = stoi(val);
        else if (key == "rent")        rent        = stoi(val);
        else if (key == "electricity") electricity = stoi(val);
        else if (key == "otherExp")    otherExp    = stoi(val);
    }
    in.close();
}

void Finance::saveFinanceData() {
    ofstream out(FINANCE_FILE);
    if (out.is_open()) {
        out << "totalSales="  << totalSales  << "\n"
            << "salesCount="  << salesCount  << "\n"
            << "rent="        << rent        << "\n"
            << "electricity=" << electricity << "\n"
            << "otherExp="    << otherExp    << "\n";
        out.close();
    }
}

// This function store the profit gained from each phone
void Finance::addSale(int profitAmount) {
    totalSales += profitAmount; // Accumulating pure profit margins inside totalSales
    salesCount++;
    saveFinanceData(); // Persist instantly
}

void Finance::enterExpenses() {
    cout << "Rent        : "; cin >> rent;
    cout << "Electricity : "; cin >> electricity;
    cout << "Other       : "; cin >> otherExp;
    cin.ignore();
    saveFinanceData();   
    cout << "Expenses saved!\n";
}

// Finance Report
void Finance::showReport() {
    int totalExp = rent + electricity + otherExp;
    int net      = totalSales - totalExp; 

    cout << "\n===== FINANCIAL PROFIT / LOSS REPORT =====\n"
         << "Total Mobiles Sold    : " << salesCount << " item(s)\n"
         << "Total Mobiles Profit  : Rs. " << totalSales << " (Sales minus Purchases)\n"
         << "-----------------------------------------\n"
         << "Rent Expense          : Rs. " << rent         << "\n"
         << "Electricity Expense   : Rs. " << electricity  << "\n"
         << "Other Shop Expenses   : Rs. " << otherExp     << "\n"
         << "Total Shop Expenses   : Rs. " << totalExp     << "\n"
         << "-----------------------------------------\n"
         << (net >= 0 ? "Net Shop PROFIT       : Rs. "
                      : "Net Shop LOSS         : Rs. ") << net << "\n"
         << "=========================================\n";

    ofstream out(REPORT_FILE, ios::app);
    if (out.is_open()) {
        out << "\n===== REPORT SNAPSHOT =====\n"
            << "Mobiles Profit : Rs. " << totalSales  << " (" << salesCount << " items)\n"
            << "Shop Expenses  : Rs. " << totalExp    << "\n"
            << "Net Takeaway   : Rs. " << net         << "\n"
            << "===========================\n";
        out.close();
    }
}


// ================================================================
//  STORE  (Facade)
// ================================================================

Store::Store() {}

void Store::run() {
    inventory.loadMobileData();
    supplierManager.loadSupplierData();
    finance.loadFinanceData();     
    loginManager.doLogin();
    mainMenu();
}

void Store::inventoryMenu() {
    int choice;
    do {
        cout << "\n--- Inventory Menu ---\n"
             << "1. Add Mobile\n2. Update Mobile\n3. Delete Mobile\n"
             << "4. Sell Mobile\n5. Search Mobile\n6. View Current Stock\n"
             << "7. View Sold Mobiles History\n0. Back\n"
             << "Choice: ";
        cin >> choice; cin.ignore();

        switch (choice) {
            case 1: inventory.addMobile();    break;
            case 2: inventory.updateMobile(); break;
            case 3: inventory.deleteMobile(); break;

            case 4: {
                string imei, cname, phone, cnic;
                cout << "Enter IMEI to Sell  : "; getline(cin, imei);
                cout << "Customer Name       : "; getline(cin, cname);
                cout << "Phone Number        : "; getline(cin, phone);
                cout << "CNIC                : "; getline(cin, cnic);

                int resultProfit = inventory.sellMobile(imei, cname, phone, cnic);

                if (resultProfit == -1) {
                    cout << "Mobile not Found! Sale cancelled.\n";
                } else {
                    finance.addSale(resultProfit); // Send exact dynamic profit to finance logic
                    cout << "Sale recorded! Pure Profit Margin added: Rs. " << resultProfit << "\n";
                }
                break;
            }

            case 5: inventory.searchMobile(); break;
            case 6: inventory.viewMobiles();  break;
            case 7: inventory.viewSoldMobiles(); break; 
            case 0: break;
            default: cout << "Invalid Choice!\n";
        }
    } while (choice != 0);
}

void Store::mainMenu() {
    int choice;
    do {
        cout << "\n===== MAIN MENU =====\n"
             << "1. Inventory Management\n"
             << "2. Supplier Management\n"
             << "3. Change Login Info\n"
             << "4. Enter Expenses\n"
             << "5. Profit / Loss Report\n"
             << "0. Exit\n"
             << "Enter Choice: ";
        cin >> choice; cin.ignore();

        switch (choice) {
            case 1: inventoryMenu();               break;
            case 2: supplierManager.supplierMenu();break;
            case 3: loginManager.changeLogin();    break;
            case 4: finance.enterExpenses();       break;
            case 5: finance.showReport();          break;
            case 0: cout << "Program Closed. Goodbye!\n"; break;
            default: cout << "Invalid Choice!\n";
        }
    } while (choice != 0);
}