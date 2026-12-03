File name: HotelManagementSystem.cpp




Code




#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
using namespace std;


const int ROOM_COUNT = 5;
const int ROOM_RATE = 1500;


int rooms[ROOM_COUNT] = {101, 102, 103, 104, 105};


bool isRoomBooked(int roomNo)
{
    ifstream file("bookings.txt");
    string line;


    while (getline(file, line))
    {
        stringstream ss(line);
        string room;
        getline(ss, room, '|');


        if (stoi(room) == roomNo)
            return true;
    }


    return false;
}


void viewAvailableRooms()
{
    cout << "\n--- AVAILABLE ROOMS ---\n";


    for (int i = 0; i < ROOM_COUNT; i++)
    {
        cout << "Room " << rooms[i] << ": ";


        if (isRoomBooked(rooms[i]))
            cout << "Booked\n";
        else
            cout << "Available\n";
    }
}


void bookRoom()
{
    int roomNo, nights;
    string name, phone;


    viewAvailableRooms();


    cout << "\nEnter room number: ";
    cin >> roomNo;


    bool validRoom = false;


    for (int i = 0; i < ROOM_COUNT; i++)
    {
        if (rooms[i] == roomNo)
            validRoom = true;
    }


    if (!validRoom)
    {
        cout << "Invalid room number!\n";
        return;
    }


    if (isRoomBooked(roomNo))
    {
        cout << "Sorry! Room is already booked.\n";
        return;
    }


    cin.ignore(numeric_limits<streamsize>::max(), '\n');


    cout << "Enter customer name: ";
    getline(cin, name);


    cout << "Enter phone number: ";
    getline(cin, phone);


    cout << "Enter number of nights: ";
    cin >> nights;


    if (nights <= 0)
    {
        cout << "Invalid number of nights!\n";
        return;
    }


    ofstream file("bookings.txt", ios::app);


    file << roomNo << "|" << name << "|"
         << phone << "|" << nights << "\n";


    file.close();


    cout << "\nRoom booked successfully!\n";
}


void viewBookings()
{
    ifstream file("bookings.txt");
    string line;


    cout << "\n--- CUSTOMER BOOKING DETAILS ---\n";


    if (!file || !getline(file, line))
    {
        cout << "No bookings found.\n";
        return;
    }


    do
    {
        stringstream ss(line);
        string room, name, phone, nights;


        getline(ss, room, '|');
        getline(ss, name, '|');
        getline(ss, phone, '|');
        getline(ss, nights, '|');


        cout << "\nRoom Number: " << room;
        cout << "\nCustomer Name: " << name;
        cout << "\nPhone Number: " << phone;
        cout << "\nNumber of Nights: " << nights << "\n";


    } while (getline(file, line));


    file.close();
}


void generateBill()
{
    int roomNo;
    string line;


    cout << "\nEnter room number: ";
    cin >> roomNo;


    ifstream file("bookings.txt");


    while (getline(file, line))
    {
        stringstream ss(line);
        string room, name, phone, nights;


        getline(ss, room, '|');
        getline(ss, name, '|');
        getline(ss, phone, '|');
        getline(ss, nights, '|');


        if (stoi(room) == roomNo)
        {
            int total = stoi(nights) * ROOM_RATE;


            cout << "\n------ HOTEL BILL ------\n";
            cout << "Customer Name: " << name << "\n";
            cout << "Room Number: " << roomNo << "\n";
            cout << "Number of Nights: " << nights << "\n";
            cout << "Rate Per Night: Rs." << ROOM_RATE << "\n";
            cout << "Total Amount: Rs." << total << "\n";
            cout << "------------------------\n";


            return;
        }
    }


    cout << "Booking not found!\n";
}


int main()
{
    int choice;


    do
    {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
        cout << "1. Book a Room\n";
        cout << "2. View Available Rooms\n";
        cout << "3. View Customer Details\n";
        cout << "4. Generate Bill\n";
        cout << "5. Exit\n";


        cout << "\nEnter your choice: ";
        cin >> choice;


        switch (choice)
        {
            case 1:
                bookRoom();
                break;


            case 2:
                viewAvailableRooms();
                break;


            case 3:
                viewBookings();
                break;


            case 4:
                generateBill();
                break;


            case 5:
                cout << "Thank you for using Hotel Management System!\n";
                break;


            default:
                cout << "Invalid choice! Try again.\n";
        }


    } while (choice != 5);


    return 0;
}