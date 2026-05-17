#include <iostream>
#include <string>
#include <fstream>
#include <conio.h>
using namespace std;

int    pid[100], pqty[100];
double pprice[100];
string pname[100], pcat[100], pcountry[100];
bool   pactive[100];
int    ptotal = 0;

int    sid[100];
double svalue[100];
string scode[100], spname[100], stype[100], sstatus[100], sdate[100];
bool   sactive[100];
int    stotal = 0;

string hist[10];
int    hcount = 0;

void saveHistory(string msg)
{
    hist[hcount % 10] = msg;
    hcount++;
}

void pause()
{
    cout << "\nPress any key to continue...";
    getch();
}

void saveProducts()
{
    ofstream file("products.txt");
    file << ptotal << endl;
    for (int i = 0; i < ptotal; i++)
    {
        file << pid[i]      << endl;
        file << pname[i]    << endl;
        file << pcat[i]     << endl;
        file << pcountry[i] << endl;
        file << pprice[i]   << endl;
        file << pqty[i]     << endl;
        file << pactive[i]  << endl;
    }
    file.close();
}

void loadProducts()
{
    ifstream file("products.txt");
    if (!file)
    {
        pid[0] = 1; pname[0] = "Basmati Rice"; pcat[0] = "Export";
        pprice[0] = 1.5; pqty[0] = 5000; pcountry[0] = "Pakistan"; pactive[0] = true;

        pid[1] = 2; pname[1] = "Crude Oil"; pcat[1] = "Import";
        pprice[1] = 85.0; pqty[1] = 500; pcountry[1] = "Saudi Arabia"; pactive[1] = true;

        ptotal = 2;
        return;
    }
    file >> ptotal;
    file.ignore();
    for (int i = 0; i < ptotal; i++)
    {
        file >> pid[i];
        file.ignore();
        getline(file, pname[i]);
        getline(file, pcat[i]);
        getline(file, pcountry[i]);
        file >> pprice[i];
        file >> pqty[i];
        file >> pactive[i];
        file.ignore();
    }
    file.close();
}

void saveShipments()
{
    ofstream file("shipments.txt");
    file << stotal << endl;
    for (int i = 0; i < stotal; i++)
    {
        file << sid[i]     << endl;
        file << scode[i]   << endl;
        file << spname[i]  << endl;
        file << stype[i]   << endl;
        file << sstatus[i] << endl;
        file << sdate[i]   << endl;
        file << svalue[i]  << endl;
        file << sactive[i] << endl;
    }
    file.close();
}

void loadShipments()
{
    ifstream file("shipments.txt");
    if (!file)
    {
        sid[0] = 1; scode[0] = "SHP-001"; spname[0] = "Basmati Rice";
        stype[0] = "Export"; sstatus[0] = "Delivered";
        sdate[0] = "10-01-2025"; svalue[0] = 75000.0; sactive[0] = true;
        stotal = 1;
        return;
    }
    file >> stotal;
    file.ignore();
    for (int i = 0; i < stotal; i++)
    {
        file >> sid[i];
        file.ignore();
        getline(file, scode[i]);
        getline(file, spname[i]);
        getline(file, stype[i]);
        getline(file, sstatus[i]);
        getline(file, sdate[i]);
        file >> svalue[i];
        file >> sactive[i];
        file.ignore();
    }
    file.close();
}

void saveHistoryFile()
{
    ofstream file("history.txt");
    int limit = (hcount < 10) ? hcount : 10;
    file << limit << endl;
    for (int i = 0; i < limit; i++)
        file << hist[i] << endl;
    file.close();
}

void loadHistoryFile()
{
    ifstream file("history.txt");
    if (!file)
    {
        hist[0] = "System Started";
        hcount = 1;
        return;
    }
    int limit;
    file >> limit;
    file.ignore();
    for (int i = 0; i < limit; i++)
        getline(file, hist[i]);
    hcount = limit;
    file.close();
}

void addProduct()
{
    system("cls");
    cout << "--- Add Product ---" << endl;

    pid[ptotal] = ptotal + 1;
    pactive[ptotal] = true;

    cout << "Name: ";
    cin.ignore();
    getline(cin, pname[ptotal]);

    cout << "Category (IMPORT/EXPORT): ";
    getline(cin, pcat[ptotal]);

    cout << "Country: ";
    getline(cin, pcountry[ptotal]);

    cout << "Price: ";
    cin >> pprice[ptotal];

    cout << "Quantity: ";
    cin >> pqty[ptotal];

    saveHistory("Added: " + pname[ptotal]);
    ptotal++;

    saveProducts();
    saveHistoryFile();

    cout << "Product added!" << endl;
    pause();
}

void showProducts()
{
    system("cls");
    cout << "--- Product List ---" << endl;

    for (int i = 0; i < ptotal; i++)
    {
        if (pactive[i] == true)
            cout << pid[i] << "  " << pname[i] << "  " << pcat[i] << "  $" << pprice[i] << "  Qty: " << pqty[i] << endl;
    }

    pause();
}

void editProduct()
{
    system("cls");
    cout << "--- Update Product ---" << endl;

    int id;
    cout << "Enter ID: ";
    cin >> id;

    int index = -1;
    for (int i = 0; i < ptotal; i++)
    {
        if (pid[i] == id && pactive[i] == true)
            index = i;
    }

    if (index == -1)
    {
        cout << "Not found!" << endl;
    }
    else
    {
        cout << "New Price: ";
        cin >> pprice[index];

        cout << "New Quantity: ";
        cin >> pqty[index];

        saveHistory("Updated ID: " + to_string(id));
        saveProducts();
        saveHistoryFile();
        cout << "Updated!" << endl;
    }

    pause();
}

void removeProduct()
{
    system("cls");
    cout << "--- Delete Product ---" << endl;

    int id;
    cout << "Enter ID: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < ptotal; i++)
    {
        if (pid[i] == id && pactive[i] == true)
        {
            pactive[i] = false;
            saveHistory("Deleted ID: " + to_string(id));
            found = true;
        }
    }

    if (found == false)
        cout << "Not found!" << endl;
    else
    {
        saveProducts();
        saveHistoryFile();
        cout << "Deleted!" << endl;
    }

    pause();
}

void sortProducts()
{
    system("cls");
    cout << "--- Sort by Price ---" << endl;

    for (int i = 0; i < ptotal - 1; i++)
    {
        for (int j = 0; j < ptotal - i - 1; j++)
        {
            if (pprice[j] > pprice[j + 1])
            {
                swap(pid[j],      pid[j + 1]);
                swap(pname[j],    pname[j + 1]);
                swap(pcat[j],     pcat[j + 1]);
                swap(pcountry[j], pcountry[j + 1]);
                swap(pprice[j],   pprice[j + 1]);
                swap(pqty[j],     pqty[j + 1]);
                swap(pactive[j],  pactive[j + 1]);
            }
        }
    }

    saveProducts();
    cout << "Sorted!" << endl;
    pause();
}

void findProduct()
{
    system("cls");
    cout << "--- Search Product ---" << endl;

    string name;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);

    bool found = false;
    for (int i = 0; i < ptotal; i++)
    {
        if (pname[i] == name && pactive[i] == true)
        {
            cout << "ID: " << pid[i] << "  Country: " << pcountry[i] << "  Price: $" << pprice[i] << "  Qty: " << pqty[i] << endl;
            found = true;
        }
    }

    if (found == false)
        cout << "Not found!" << endl;

    pause();
}

void addShipment()
{
    system("cls");
    cout << "--- Create Shipment ---" << endl;

    sid[stotal] = stotal + 1;
    sactive[stotal] = true;
    sstatus[stotal] = "Pending";

    cout << "Code: ";
    cin >> scode[stotal];

    cout << "Product Name: ";
    cin.ignore();
    getline(cin, spname[stotal]);

    cout << "Type (IMPORT/EXPORT): ";
    getline(cin, stype[stotal]);

    cout << "Date: ";
    getline(cin, sdate[stotal]);

    cout << "Value: ";
    cin >> svalue[stotal];

    saveHistory("Shipment: " + scode[stotal]);
    stotal++;

    saveShipments();
    saveHistoryFile();

    cout << "Shipment created!" << endl;
    pause();
}

void showShipments()
{
    system("cls");
    cout << "--- Shipment List ---" << endl;

    for (int i = 0; i < stotal; i++)
    {
        if (sactive[i] == true)
            cout << scode[i] << "  " << spname[i] << "  $" << svalue[i] << "  " << sstatus[i] << endl;
    }

    pause();
}

void editShipment()
{
    system("cls");
    cout << "--- Update Shipment Status ---" << endl;

    string code;
    cout << "Enter Code: ";
    cin >> code;

    bool found = false;
    for (int i = 0; i < stotal; i++)
    {
        if (scode[i] == code && sactive[i] == true)
        {
            cout << "Current: " << sstatus[i] << endl;
            cout << "New Status: ";
            cin.ignore();
            getline(cin, sstatus[i]);
            saveHistory("Status updated: " + code);
            found = true;
        }
    }

    if (found == false)
        cout << "Not found!" << endl;
    else
    {
        saveShipments();
        saveHistoryFile();
        cout << "Updated!" << endl;
    }

    pause();
}

void sortShipments()
{
    system("cls");
    cout << "--- Sort Shipments by Value ---" << endl;

    for (int i = 0; i < stotal - 1; i++)
    {
        for (int j = 0; j < stotal - i - 1; j++)
        {
            if (svalue[j] > svalue[j + 1])
            {
                swap(sid[j],     sid[j + 1]);
                swap(scode[j],   scode[j + 1]);
                swap(spname[j],  spname[j + 1]);
                swap(stype[j],   stype[j + 1]);
                swap(sstatus[j], sstatus[j + 1]);
                swap(sdate[j],   sdate[j + 1]);
                swap(svalue[j],  svalue[j + 1]);
                swap(sactive[j], sactive[j + 1]);
            }
        }
    }

    saveShipments();
    cout << "Sorted!" << endl;
    pause();
}

void report()
{
    system("cls");
    cout << "--- Summary ---" << endl;

    double total = 0;
    int count = 0;

    for (int i = 0; i < ptotal; i++)
    {
        if (pactive[i] == true)
        {
            total += pprice[i] * pqty[i];
            count++;
        }
    }

    cout << "Products: " << count << endl;
    cout << "Inventory Value: $" << total << endl;
    cout << "Shipments: " << stotal << endl;

    pause();
}

void showHistory()
{
    system("cls");
    cout << "--- History ---" << endl;

    int limit = (hcount < 10) ? hcount : 10;
    for (int i = 0; i < limit; i++)
        cout << i + 1 << ". " << hist[i] << endl;

    pause();
}

bool adminLogin()
{
    system("cls");
    string user, pass;
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    return (user == "admin" && pass == "admin123");
}

bool traderLogin()
{
    system("cls");
    string user, pass;
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    return (user == "trader" && pass == "trade123");
}

void showMenu(int role)
{
    system("cls");
    if (role == 1)
        cout << "=== ADMIN PANEL ===" << endl;
    else
        cout << "=== TRADER PANEL ===" << endl;

    cout << "1.  Add Product"     << endl;
    cout << "2.  View Products"   << endl;
    cout << "3.  Update Product"  << endl;
    cout << "4.  Delete Product"  << endl;
    cout << "5.  Sort Products"   << endl;
    cout << "6.  Summary"         << endl;
    cout << "8.  Add Shipment"    << endl;
    cout << "9.  View Shipments"  << endl;
    cout << "10. Update Shipment" << endl;
    cout << "11. Sort Shipments"  << endl;
    cout << "12. Search Product"  << endl;
    cout << "13. History"         << endl;
    cout << "0.  Logout"          << endl;
    cout << "Choice: ";
}

void runMenu(int role)
{
    int opt;
    do
    {
        showMenu(role);
        cin >> opt;

        if      (opt == 1)  addProduct();
        else if (opt == 2)  showProducts();
        else if (opt == 3)  editProduct();
        else if (opt == 4)  removeProduct();
        else if (opt == 5)  sortProducts();
        else if (opt == 6)  report();
        else if (opt == 8)  addShipment();
        else if (opt == 9)  showShipments();
        else if (opt == 10) editShipment();
        else if (opt == 11) sortShipments();
        else if (opt == 12) findProduct();
        else if (opt == 13) showHistory();
        else if (opt == 0)  cout << "Logged out!" << endl;
        else                cout << "Invalid option!" << endl;

    } while (opt != 0);
}

int main()
{
    loadProducts();
    loadShipments();
    loadHistoryFile();

    int choice;
    do
    {
        system("cls");
        cout << "=== IMPORT EXPORT SYSTEM ===" << endl;
        cout << "1. Admin Login"  << endl;
        cout << "2. Trader Login" << endl;
        cout << "0. Exit"         << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            if (adminLogin())
                runMenu(1);
            else
            {
                cout << "Wrong username or password!" << endl;
                getch();
            }
        }
        else if (choice == 2)
        {
            if (traderLogin())
                runMenu(2);
            else
            {
                cout << "Wrong username or password!" << endl;
                getch();
            }
        }

    } while (choice != 0);

    cout << "Bye!" << endl;
    return 0;
}
