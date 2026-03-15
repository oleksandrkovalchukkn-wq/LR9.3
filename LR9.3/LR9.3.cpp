#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <algorithm>

using namespace std;

struct Price 
{
    string productName;
    string shopName;
    double cost;
};

void clearInputBuffer() 
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidatedInt(const string& prompt) 
{
    int value;
    while (true) 
    {
        cout << prompt;
        if (cin >> value && value >= 0) 
        {
            clearInputBuffer();
            return value;
        }
        cout << "Error! Please enter a valid positive integer.\n";
        clearInputBuffer();
    }
}

double getValidatedDouble(const string& prompt) 
{
    double value;
    while (true) 
    {
        cout << prompt;
        if (cin >> value && value >= 0) 
        {
            clearInputBuffer();
            return value;
        }
        cout << "Error! Please enter a valid positive number (cost).\n";
        clearInputBuffer();
    }
}

Price* allocatePriceArray(int size) 
{
    if (size <= 0) return nullptr;
    return new Price[size];
}

void freePriceArray(Price*& arr) 
{
    if (arr != nullptr) 
    {
        delete[] arr;
        arr = nullptr;
    }
}

void inputPricesFromKeyboard(Price* arr, int size) 
{
    for (int i = 0; i < size; ++i) 
    {
        cout << "\n--- Entering product #" << i + 1 << " ---\n";
        cout << "Product name: ";
        getline(cin, arr[i].productName);
        cout << "Shop name: ";
        getline(cin, arr[i].shopName);
        arr[i].cost = getValidatedDouble("Cost (UAH): ");
    }
}

void printPrices(const Price* arr, int size) 
{
    if (size == 0 || arr == nullptr) 
    {
        cout << "The array is empty.\n";
        return;
    }
    cout << "\n--- List of Products ---\n";
    for (int i = 0; i < size; ++i) 
    {
        cout << "Product: " << arr[i].productName
            << " | Shop: " << arr[i].shopName
            << " | Cost: " << arr[i].cost << " UAH\n";
    }
}

void sortPricesByShopName(Price* arr, int size) 
{
    sort(arr, arr + size, [](const Price& a, const Price& b) 
        {
        return a.shopName < b.shopName;
        });
}

Price* findProductsByName(const Price* arr, int size, const string& targetName, int& foundCount) 
{
    foundCount = 0;
    for (int i = 0; i < size; ++i) 
    {
        if (arr[i].productName == targetName) 
        {
            foundCount++;
        }
    }

    if (foundCount == 0) return nullptr;

    Price* results = allocatePriceArray(foundCount);
    int index = 0;
    for (int i = 0; i < size; ++i) 
    {
        if (arr[i].productName == targetName) 
        {
            results[index++] = arr[i];
        }
    }

    return results;
}

bool savePricesToFile(const Price* arr, int size, const string& filename) 
{
    ofstream outFile(filename);
    if (!outFile.is_open()) return false;

    outFile << size << "\n";
    for (int i = 0; i < size; ++i) 
    {
        outFile << arr[i].productName << "\n";
        outFile << arr[i].shopName << "\n";
        outFile << arr[i].cost << "\n";
    }

    outFile.close();
    return true;
}

Price* loadPricesFromFile(const string& filename, int& newSize) 
{
    ifstream inFile(filename);
    if (!inFile.is_open()) 
    {
        newSize = 0;
        return nullptr;
    }

    inFile >> newSize;
    clearInputBuffer();

    Price* newArr = allocatePriceArray(newSize);
    for (int i = 0; i < newSize; ++i) 
    {
        getline(inFile, newArr[i].productName);
        getline(inFile, newArr[i].shopName);
        inFile >> newArr[i].cost;
        clearInputBuffer();
    }

    inFile.close();
    return newArr;
}

void displayMenu() 
{
    cout << "\n================ MENU ================\n";
    cout << "1. Enter new data from the keyboard\n";
    cout << "2. Save current data to a file\n";
    cout << "3. Load data from a file\n";
    cout << "4. Display all data on the screen\n";
    cout << "5. Sort by shop name\n";
    cout << "6. Find a product by name\n";
    cout << "0. Exit the program\n";
    cout << "======================================\n";
}

inline int AddNumbers(int a, int b) 
{
    return a + b;
}

int main() 
{
    Price* prices = nullptr;
    int size = 0;
    int choice;
    string filename;
    string searchName;

    do 
    {
        displayMenu();
        choice = getValidatedInt("Choose an action: ");

        switch (choice) 
        {
        case 1: 
        {
            int newSize = getValidatedInt("Enter the number of products: ");
            if (newSize > 0) 
            {
                freePriceArray(prices);
                size = newSize;
                prices = allocatePriceArray(size);
                inputPricesFromKeyboard(prices, size);
                cout << "Data entered successfully!\n";
            }
            break;
        }
        case 2: 
        {
            if (prices == nullptr) 
            {
                cout << "No data to save!\n";
                break;
            }
            cout << "Enter filename (e.g., data.txt): ";
            getline(cin, filename);
            if (savePricesToFile(prices, size, filename)) 
            {
                cout << "Data successfully saved to file " << filename << "\n";
            }
            else 
            {
                cout << "Error opening file for writing!\n";
            }
            break;
        }
        case 3: 
        {
            cout << "Enter filename (e.g., data.txt): ";
            getline(cin, filename);
            int newSize;
            Price* loadedData = loadPricesFromFile(filename, newSize);

            if (loadedData != nullptr) 
            {
                freePriceArray(prices);
                prices = loadedData;
                size = newSize;
                cout << "Data loaded successfully!\n";
            }
            else 
            {
                cout << "Error! File not found or is empty.\n";
            }
            break;
        }
        case 4: 
        {
            printPrices(prices, size);
            break;
        }
        case 5: 
        {
            if (prices != nullptr && size > 0) 
            {
                sortPricesByShopName(prices, size);
                cout << "Array sorted by shop name!\n";
            }
            else 
            {
                cout << "Array is empty, nothing to sort.\n";
            }
            break;
        }
        case 6: 
        {
            if (prices == nullptr || size == 0) 
            {
                cout << "Database is empty!\n";
                break;
            }
            cout << "Enter the product name to search: ";
            getline(cin, searchName);

            int foundCount = 0;
            Price* foundItems = findProductsByName(prices, size, searchName, foundCount);

            if (foundCount > 0 && foundItems != nullptr) 
            {
                cout << "\nProducts found: " << foundCount << "\n";
                printPrices(foundItems, foundCount);
                freePriceArray(foundItems);
            }
            else 
            {
                cout << "Product named \"" << searchName << "\" not found.\n";
            }
            break;
        }
        case 0:
            cout << "Exiting program. Goodbye!\n";
            break;
        default:
            cout << "Unknown command. Please try again.\n";
        }
    } while (choice != 0);

    freePriceArray(prices);

    return 0;
}