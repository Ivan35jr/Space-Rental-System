// SpaceRental.h

#ifndef SPACERENTAL_H
#define SPACERENTAL_H

#include <iostream>
#include <string>
#include <time.h>
#include <sstream>
#include <fstream>
using namespace std;

class DynamicArray;
class SpaceRental {
private:
    string name;
    string password;
    string date;
    int ID;
    int type;
    float rentalFee;
    int quantity;
    int month;
    bool editStatus, lowerMonth;
    string endDate;
    SpaceRental* head;
    SpaceRental* next;
    DynamicArray* da;

public:
    SpaceRental() : ID(0), type(0), rentalFee(0.0f), quantity(0), month(0),
                     editStatus(false), lowerMonth(false),
                     head(nullptr), next(nullptr), da(nullptr) {
    }

    void setDynamicArray(DynamicArray& array) {
        da = &array;
    }
    DynamicArray& getDynamicArray() {
        return *da;
    }
    string getName() {
        return name;
    }

    string getPassword() {
        return password;
    }

    int getID() {
        return ID;
    }

    int getType() {
        return type;
    }

    float getRentalFee() {
        return rentalFee;
    }
    int getMonth() {
        return month;
    }
    int getQuantity() {
        return quantity;
    }

    string getEndDate() {
        return endDate;
    }

    string getDate() {
        return date;
    }
    bool getStatus() {
        return editStatus;
    }
    bool getLowerMonthStatus() {
        return lowerMonth;
    }


    void setDate(string& d) {
        date = d;
    }
    void setName(string& n) {
        name = n;
    }

    void setPassword(string& pw) {
        password = pw;
    }
    void setQuantity(int qty) {
        quantity = qty;
    }
    void setMonth(int mth) {
        month = mth;
    }
    void setID(int id) {
        ID = id;
    }

    void setType(int t) {
        type = t;
    }

    void setStatus(bool s) {
        editStatus = s;
    }
    void setLowerMonthStatus(bool s) {
        lowerMonth = s;
    }

    void setRentalFee(float fee) {
        rentalFee = fee;
    }

    void setEndDate(string& date) {
        endDate = date;
    }

    void Login();
    void Register();
    void staff(string&, int);
    bool searchUser(int, string&, string&);
    bool searchRegisteredUser(int, string&, string&);
    void readData();
    void viewBookingInformation(string&, int);
    void booking(string&, int);
    void viewCustInfo(string&, int);
    void editBooking(string&, int);
    void cancelBooking(string&, int);

    static bool isStringValid(string& input) {
        if (input.empty()) {
            return false;
        }
        for (char a : input) {
            if (!isalpha(a)) {
                return false;
            }
        }
        return true;
    }

    static bool isIntegerValid(string& input) {
        if (input.empty()) {
            return false;
        }
        bool isInputValid = true;
        for (char c : input) {
            if (!isdigit(c)) {
                isInputValid = false;
                break;
            }
        }
        return isInputValid;
    }

    static bool isCharacterValid(char input) {
        return isalnum(input);
    }
    static bool isValidDate(string& date) {
        // Check if the date has the correct format (YYYY-MM-DD)
        if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
            return false;
        }

        // Extract the year, month, and day from the input date string
        int year, month, day;
        try {
            year = stoi(date.substr(0, 4));
            month = stoi(date.substr(5, 2));
            day = stoi(date.substr(8, 2));
        }
        catch (const invalid_argument&) {
            return false;  // Failed to convert string to integer
        }
        catch (const out_of_range&) {
            return false;  // Integer conversion out of range
        }

        // Validate the year, month, and day ranges
        if (year < 1 || month < 1 || month > 12 || day < 1) {
            return false;  // Invalid year, month, or day
        }

        // Validate the day of the month based on the month and year
        int daysInMonth = 31;  // Assume 31 days by default

        if (month == 4 || month == 6 || month == 9 || month == 11) {
            daysInMonth = 30;
        }
        else if (month == 2) {
            bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            daysInMonth = (isLeapYear) ? 29 : 28;
        }

        if (day > daysInMonth) {
            return false;  // Invalid day (greater than the maximum for the month)
        }

        return true;
    }
    static bool isLeapYear(int y) {
        return y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
    }
    static int daysMonth(int m, int y) {
        if (m == 4 || m == 6 || m == 9 || m == 11)
            return 30;
        else if (m == 2)
            return isLeapYear(y) ? 29 : 28;
        else
            return 31;
    }
    static void revoffsetDays(int offset, int y, int* d, int* m)
    {
        int month[13] = { 0, 31, 28, 31, 30, 31, 30,
                          31, 31, 30, 31, 30, 31 };

        if (isLeapYear(y))
            month[2] = 29;

        int i;
        for (i = 1; i <= 12; i++)
        {
            if (offset <= month[i])
                break;
            offset = offset - month[i];
        }

        *d = offset;
        *m = i;
    }
    static string calcEndDate(int d, int m, int y, int no_d) {
        int offset = d;
        do {
            if (m - 1 == 4 || m - 1 == 6 || m - 1 == 9 || m - 1 == 11) { offset += 30; }
            else if (m - 1 == 2) { isLeapYear(y) ? (offset += 29) : (offset += 28); }
            else if (m - 1 == 1 || m - 1 == 3 || m - 1 == 5 || m - 1 == 7 || m - 1 == 8 || m - 1 == 10) { offset += 31; }
            m--;
        } while (m != 0);

        int remainDays = isLeapYear(y) ? (366 - offset) : (365 - offset);

        int y2, m2, d2, offset2;
        if (no_d <= remainDays)
        {
            y2 = y;
            offset2 = offset + no_d;
        }
        else
        {
            no_d -= remainDays;
            y2 = y + 1;
            int y2days = isLeapYear(y2) ? 366 : 365;
            while (no_d >= y2days)
            {
                no_d -= y2days;
                y2++;
                y2days = isLeapYear(y2) ? 366 : 365;
            }
            offset2 = no_d;
        }
        revoffsetDays(offset2, y2, &d2, &m2);

        string year, month, day, endDate;
        year = to_string(y2);
        month = (m2 < 10) ? "0" + to_string(m2) : to_string(m2);
        day = (d2 < 10) ? "0" + to_string(d2) : to_string(d2);
        endDate = year + "-" + month + "-" + day;
        return endDate;
    }
};
class DynamicArray {
private:
    SpaceRental* spacerentals = nullptr;
    int size;
    int capacity;

public:
    DynamicArray() {
        capacity = 1;
        size = 0;
        spacerentals = new SpaceRental[capacity];
    };

    DynamicArray(int capacity) {
        this->capacity = capacity;
        size = 0;
        spacerentals = new SpaceRental[capacity];
    };


    void push_back(const SpaceRental& value) {
        if (size == capacity) {
            growArray();
        }
        spacerentals[size] = value;
        size++;
    }

    void growArray() {
        SpaceRental* temp = new SpaceRental[capacity * 2];
        capacity = capacity * 2;

        for (int i = 0; i < size; i++) {
            temp[i] = spacerentals[i];
        }

        delete[] spacerentals;
        spacerentals = temp;
    }

};

#endif  // SPACERENTAL_H

#pragma once