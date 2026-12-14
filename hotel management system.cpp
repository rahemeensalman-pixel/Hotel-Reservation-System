
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int ROOMS = 10;

// Arrays to store room information
int roomNo[ROOMS] = {101, 102, 103, 104, 105, 201, 202, 203, 204, 205};

string roomType[ROOMS] = {
    "Single", "Single", "Single", "Single", "Single",
    "Double", "Double", "Double", "Double", "Double"
};

int price[ROOMS] = {
    3000, 3000, 3000, 3000, 3000,
    5000, 5000, 5000, 5000, 5000
};

// Arrays to store booking information
bool booked[ROOMS];
string guest[ROOMS];
int nights[ROOMS];

// ======================================
// SIGNUP FUNCTION
// ======================================

void signup()
{
    string username, password;

    cout << "\nEnter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);

    file << username << " " << password << endl;

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

// ======================================
// LOGIN FUNCTION
// ======================================

bool login()
{
    string username, password, u, p;

    cout << "\nEnter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    ifstream file("users.txt");

    while (file >> u >> p)
    {
        if (u == username && p == password)
        {
            file.close();

            cout << "\nLogin Successful!\n";

            return true;
        }
    }

    file.close();

    cout << "\nInvalid Username or Password!\n";

    return false;
}

// ======================================
// FILE HANDLING
// ======================================

void saveData()
{
    ofstream file("hotel.txt");

    for (int i = 0; i < ROOMS; i++)
    {
        file << booked[i] << " "
             << nights[i] << " "
             << guest[i] << endl;
    }

    file.close();
}

void loadData()
{
    ifstream file("hotel.txt");

    if (!file)
    {
        for (int i = 0; i < ROOMS; i++)
        {
            booked[i] = false;
            nights[i] = 0;
            guest[i] = "-";
        }

        return;
    }

    for (int i = 0; i < ROOMS; i++)
    {
        file >> booked[i] >> nights[i];
        file.ignore();
        getline(file, guest[i]);
    }

    file.close();
}

// ======================================
// RECURSION FUNCTIONS
// ======================================

// Find room using recursion

int findRoom(int number, int i)
{
    if (i == ROOMS)
        return -1;

    if (roomNo[i] == number)
        return i;

    return findRoom(number, i + 1);
}

// Count free rooms using recursion

int countFree(int i)
{
    if (i == ROOMS)
        return 0;

    if (booked[i] == false)
        return 1 + countFree(i + 1);

    return countFree(i + 1);
}

// ======================================
// CALCULATE BILL
// ======================================

int calculateBill(int roomPrice, int n)
{
    return roomPrice * n;
}

// ======================================
// SHOW ALL ROOMS
// ======================================

void showRooms()
{
    cout << "\nRoom\tType\tPrice\tStatus\n";
    cout << "------------------------------------\n";

    for (int i = 0; i < ROOMS; i++)
    {
        cout << roomNo[i] << "\t"
             << roomType[i] << "\t"
             << price[i] << "\t";

        if (booked[i])
            cout << "Booked (" << guest[i] << ")\n";

        else
            cout << "Free\n";
    }
}

// ======================================
// CHECK AVAILABILITY
// ======================================

void checkAvailability()
{
    cout << "\nFree rooms:\n";

    for (int i = 0; i < ROOMS; i++)
    {
        if (booked[i] == false)
        {
            cout << roomNo[i] << " - "
                 << roomType[i] << " - Rs. "
                 << price[i] << "\n";
        }
    }

    cout << "Total free rooms: "
         << countFree(0) << endl;
}

// ======================================
// COUNT FREE ROOMS BY TYPE
// ======================================

int countFreeType(string type)
{
    int count = 0;

    for (int i = 0; i < ROOMS; i++)
    {
        if (booked[i] == false && roomType[i] == type)
            count++;
    }

    return count;
}

// ======================================
// BOOK ROOM
// ======================================

void bookRoom()
{
    cout << "\n------ ROOM PRICES ------\n";

    cout << "1. Single Room - Rs. 3000 per night  ("
         << countFreeType("Single") << " free)\n";

    cout << "2. Double Room - Rs. 5000 per night  ("
         << countFreeType("Double") << " free)\n";

    cout << "-------------------------\n";

    int typeChoice;

    cout << "Choose room type (1 or 2): ";
    cin >> typeChoice;

    string type;

    if (typeChoice == 1)
        type = "Single";

    else if (typeChoice == 2)
        type = "Double";

    else
    {
        cout << "Invalid choice!\n";
        return;
    }

    int howMany;

    cout << "How many " << type << " rooms do you want to book? ";
    cin >> howMany;

    if (howMany <= 0)
    {
        cout << "Invalid number of rooms!\n";
        return;
    }

    if (howMany > countFreeType(type))
    {
        cout << "Sorry, only "
             << countFreeType(type)
             << " " << type << " room(s) are free.\n";

        return;
    }

    string name;
    int n;

    cout << "Enter guest name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter number of nights: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of nights!\n";
        return;
    }

    // Book the first free rooms of selected type

    int bookedCount = 0;
    int totalBill = 0;

    cout << "\nRooms booked: ";

    for (int i = 0; i < ROOMS && bookedCount < howMany; i++)
    {
        if (booked[i] == false && roomType[i] == type)
        {
            booked[i] = true;
            guest[i] = name;
            nights[i] = n;

            totalBill = totalBill + calculateBill(price[i], n);

            cout << roomNo[i] << " ";

            bookedCount++;
        }
    }

    saveData();

    cout << "\nBooking successful!\n";

    cout << "Guest Name: " << name << endl;

    cout << "Total Bill: Rs. " << totalBill
         << " (" << howMany << " room(s) x "
         << n << " night(s))\n";
}

// ======================================
// CANCEL ROOM
// ======================================

void cancelRoom()
{
    int number;

    cout << "\nEnter room number to cancel: ";
    cin >> number;

    int i = findRoom(number, 0);

    if (i == -1 || booked[i] == false)
    {
        cout << "This room is not booked.\n";
        return;
    }

    cout << "Booking of " << guest[i] << " cancelled.\n";

    booked[i] = false;
    guest[i] = "-";
    nights[i] = 0;

    saveData();

    cout << "Booking Cancelled Successfully!\n";
}

// ======================================
// SHOW BILL
// ======================================

void showBill()
{
    int number;

    cout << "\nEnter room number: ";
    cin >> number;

    int i = findRoom(number, 0);

    if (i == -1 || booked[i] == false)
    {
        cout << "This room is not booked.\n";
        return;
    }

    cout << "\n------- BILL -------\n";

    cout << "Guest  : " << guest[i] << endl;

    cout << "Room   : " << roomNo[i]
         << " (" << roomType[i] << ")\n";

    cout << "Price  : Rs. " << price[i]
         << " per night\n";

    cout << "Nights : " << nights[i] << endl;

    cout << "Total  : Rs. "
         << calculateBill(price[i], nights[i]) << endl;

    cout << "--------------------\n";
}

// ======================================
// MAIN FUNCTION
// ======================================

int main()
{
    loadData();

    int choice, option;

    bool loggedIn = false;

    // SIGNUP AND LOGIN MENU

    do
    {
        cout << "\n========== HOTEL SYSTEM ==========\n";

        cout << "1. Signup\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";

        cout << "Enter Choice: ";
        cin >> option;

        if (option == 1)
        {
            signup();
        }

        else if (option == 2)
        {
            loggedIn = login();
        }

        else if (option == 3)
        {
            cout << "\nProgram Ended!\n";
            return 0;
        }

        else
        {
            cout << "Invalid Choice!\n";
        }

    } while (loggedIn == false);

    // HOTEL RESERVATION MENU

    do
    {
        cout << "\n===== HOTEL RESERVATION SYSTEM =====\n";

        cout << "------------------------------------\n";

        cout << "1. Show All Rooms\n";
        cout << "2. Check Availability\n";
        cout << "3. Book Room\n";
        cout << "4. Cancel Booking\n";
        cout << "5. Show Bill\n";
        cout << "6. Logout\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                showRooms();
                break;

            case 2:
                checkAvailability();
                break;

            case 3:
                bookRoom();
                break;

            case 4:
                cancelRoom();
                break;

            case 5:
                showBill();
                break;

            case 6:
                cout << "\nLogged Out Successfully!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
