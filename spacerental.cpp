#include <iostream>
#include <algorithm>
#include <limits>
#include <fstream>
#include <sstream>
#include <string>
#include "spacerental.h"
using namespace std;

// Main Menu
// Main Menu
void SpaceRental::staff(string& name, int id) {

    string ch;
    char option;

    while (true) {
        bool flag = false;
        do {
            system("cls");
            ch = "";
            option = '0';
            cout << "\n------------------------SPACE RENTAL MANAGEMENT SYSTEM------------------------\n\n";
            cout << "\tWelcome, " << name << " - " << id << endl;
            cout << "\t1. Rent a Space\n\t2. View Booking Information\n\t3. View Account Information\n\t4. Edit Booking\n\t5. Cancel Booking\n\t6. Exit\n\tChoice: ";
            cin >> ch;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (ch == "1" || ch == "2" || ch == "3" || ch == "4" || ch == "5" || ch == "6") {
                flag = true;
                option = ch[0];
            }
            else {
                cout << "Invalid input. Please enter a number between 1 and 6." << endl;
            }
        } while (!flag);

        switch (option) {
        case '1':
            booking(name, id);
            break;
        case '2':
            viewBookingInformation(name, id);
            break;
        case '3':
            viewCustInfo(name, id);
            break;
        case '4':
            editBooking(name, id);
            break;
        case '5':
            cancelBooking(name, id);
            break;
        case '6':
            cout << "\tReturning to main menu...\n\n";
            system("pause");
            return;  // exits staff(), goes back to main()'s loop
        default:
            break;
        }
        // After any sub-function returns, the while(true) loop brings us back to the menu
    }
}

// Function to view booking information of staff
void SpaceRental::viewBookingInformation(string& name, int id) {
    bool found = false;
    ifstream r("spacerental.txt");
    if (!r) {
        cout << "File Unable to Open." << endl;
        return;
    }
    string line;
    SpaceRental sr;
    while (getline(r, line)) {
        int i = 1;
        stringstream ss(line);
        string fileIdStr, fileTypeStr, fileQtyStr, fileDate, fileRentalFeef, fileEndDate, fileMthStr;

        DynamicArray da(i);
        sr.setDynamicArray(da);
        if (getline(ss, fileIdStr, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFeef, ',') && getline(ss, fileEndDate, ',')) {
            int fileId = stoi(fileIdStr);
            int fileType = stoi(fileTypeStr);
            int fileQty = stoi(fileQtyStr);
            int fileMth = stoi(fileMthStr);
            float fileRentalFee = stof(fileRentalFeef);
            sr.setID(fileId);
            sr.setName(name);
            sr.setDate(fileDate);
            sr.setEndDate(fileEndDate);
            sr.setMonth(fileMth);
            sr.setQuantity(fileQty);
            sr.setRentalFee(fileRentalFee);
            sr.setType(fileType);
            sr.getDynamicArray().push_back(sr);
            // Display booking info
            if (sr.getID() == id) {
                cout << "\nBooking Information for User ID: " << sr.getID() << endl;
                cout << "----------------------------------" << endl;
                cout << "Type: " << (sr.getType() == 1 ? "Mini Spaces" : "Big Spaces") << endl;
                cout << "Quantity: " << sr.getQuantity() << endl;
                cout << "Date: " << sr.getDate() << endl;
                cout << "Month Rent: " << sr.getMonth() << endl;
                cout << "Total Rental Fee: RM" << sr.getRentalFee() << endl;
                cout << "Your rental ends on: " << sr.getEndDate() << endl;
                cout << "----------------------------------" << endl;
                found = true;
                break;
            }
        }
        i++;
    }

    if (!found) {
        cout << "\nNo booking records found." << endl;
    }
    system("pause");
    return;
    r.close();
}

// View personal account information of staff
void SpaceRental::viewCustInfo(string& name, int id) {
    ifstream r("spacerentaluser.txt");
    if (!r) {
        cout << "File Unable to Open." << endl;
        return;
    }
    SpaceRental sr;
    string line;
    while (getline(r, line)) {
        int i = 1;
        stringstream ss(line);
        string fileIdStr, fileName, filePw;
        DynamicArray da(i);
        sr.setDynamicArray(da);
        if (getline(ss, fileIdStr, ',') && getline(ss, fileName, ',') && getline(ss, filePw, ',')) {
            int fileId = stoi(fileIdStr);
            sr.setID(fileId);
            sr.setName(fileName);
            sr.setPassword(filePw);
            sr.getDynamicArray().push_back(sr);
            // Display account info
            if (sr.getID() == id) {
                cout << "\nCustomer Information for User ID: " << sr.getID() << endl;
                cout << "----------------------------------" << endl;
                cout << "Name: " << sr.getName() << endl;
                cout << "Password: " << sr.getPassword() << endl;
                cout << "----------------------------------" << endl;
            }
        }
    }
    system("pause");
    return
    r.close();
}

// Function to read entered data by staff
void SpaceRental::readData() {
    ifstream r;
    r.open("spacerental.txt");
    if (!r) {
        cout << "File Unable to Open." << endl;
    }
    string line;
    while (getline(r, line)) {
        stringstream ss(line);
        string fileId, fileTypeStr, fileQtyStr, fileDate, fileRentalFee, fileEndDate, fileMthStr;

        // Read data
        if (getline(ss, fileId, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && getline(ss, fileEndDate, ',')) {

            SpaceRental* newNode = new SpaceRental;
            newNode->ID = stoi(fileId);
            newNode->type = stoi(fileTypeStr);
            newNode->quantity = stoi(fileQtyStr);
            newNode->month = stoi(fileMthStr);
            newNode->date = fileDate;
            newNode->rentalFee = stof(fileRentalFee);
            newNode->endDate = fileEndDate;
            newNode->next = nullptr;

            if (head == nullptr) {
                head = newNode;
            }
            else {
                SpaceRental* current = head;
                while (current->next != nullptr) {
                    current = current->next;
                }
                current->next = newNode;
            }
        }
    }
    r.close();
}

// Function to modify/edit booking information of staff
void SpaceRental::editBooking(string& name, int id) {
    SpaceRental sr;
    bool flag = false, full = false, miniFull = false, bigFull = false, proceed = false;
    int mini = 10, big = 10, type, qty, month, year1, month1, day1, result1, year2, month2, day2, result2;
    float rentalFee;
    string choice;
    bool status = false;
    
    ifstream r;
    r.open("spacerental.txt");
    if (!r) {
        cout << "File Unable to Open." << endl;
        system("pause");
        return;
    }

    bool bookingFound = false;
    string line;
    while (getline(r, line)) {
        stringstream ss(line);
        string fileIdStr, fileTypeStr, fileQtyStr, fileDate, fileRentalFee, fileEndDate, fileMthStr;

        if (getline(ss, fileIdStr, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && 
            getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && 
            getline(ss, fileEndDate, ',')) {
            
            int fileId = stoi(fileIdStr);
            if (fileId == id) {
                type = stoi(fileTypeStr);
                qty = stoi(fileQtyStr);
                endDate = fileDate;
                month = stoi(fileMthStr);
                sr.setType(type);
                sr.setID(fileId);
                rentalFee = stof(fileRentalFee);

                result1 = 0;
                year1 = stoi(fileDate.substr(0, 4));
                month1 = stoi(fileDate.substr(5, 2));
                day1 = stoi(fileDate.substr(8, 2));
                for (int yy = 2000; yy < year1; yy++)
                    result1 += isLeapYear(yy) ? 366 : 365;
                for (int mm = 1; mm < month1; mm++)
                    result1 += daysMonth(mm, year1);
                result1 += day1 - 1;

                bookingFound = true;
            }
            else {
                if (stoi(fileTypeStr) == 1) {
                    mini -= stoi(fileQtyStr);
                }
                else {
                    big -= stoi(fileQtyStr);
                }
                if (mini == 0 && big == 0) {
                    full = true;
                }
                else if (mini == 0) {
                    miniFull = true;
                }
                else if (big == 0) {
                    bigFull = true;
                }
            }
        }
    }
    r.close();
    
    if (!bookingFound) {
        cout << "\nYour booking was not found." << endl;
        system("pause");
        return;
    }
    
    cout << "\nBooking found!" << endl;
    
    // Check if spaces are FULL
    if (full) {
        cout << "We are Sorry. All the spaces are currently rented. Please visit us back later." << endl;
        system("pause");
        return;
    }
    
    // If the user's specific space type is full
    if ((type == 1 && miniFull) || (type == 2 && bigFull)) {
        cout << "Sorry, the space type you rented is currently fully booked." << endl;
        system("pause");
        return;
    }
    
    while (!proceed) {
        cout << "\nAre you sure that you want to edit your booking information? (yes/no): ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        transform(choice.begin(), choice.end(), choice.begin(), ::tolower);

        if (choice == "yes") {
            proceed = true;
            status = true;
        }
        else if (choice == "no") {
            return;
        }
        else {
            cout << "Invalid input. Please enter a valid option." << endl;
        }
    }
    
    setStatus(status);
    viewBookingInformation(name, id);
    
    // Get new quantity
    int newQty;
    string qtys, newDate;
    
    if (type == 1) { 
        cout << "\n\nMini Spaces - Available Units: " << mini << endl; 
    }
    else if (type == 2) { 
        cout << "\n\nBig Spaces - Available Units: " << big << endl; 
    }
    
    do {
        cout << "Enter Quantity: ";
        getline(cin, qtys);

        if (isIntegerValid(qtys)) {
            newQty = stoi(qtys);
            if ((type == 1 && newQty <= mini) || (type == 2 && newQty <= big)) {
                flag = true;
                sr.setQuantity(newQty);
            }
            else {
                cout << "Insufficient quantity. Please enter a valid quantity." << endl;
            }
        }
        else {
            cout << "Invalid input. Please enter an integer value." << endl;
        }
    } while (!flag);
    
    // Get new date
    flag = false;
    do {
        cout << "Enter Today's Date (YYYY-MM-DD): ";
        cin >> newDate;
        cin.ignore();

        if (!isValidDate(newDate) || newDate.compare(endDate) < 0) {
            cout << "Invalid date format or date is before the current end date." << endl;
            flag = false;
        }
        else if (newDate.compare(endDate) == 0 || newDate.compare(endDate) > 0) {
            flag = true;
            sr.setDate(newDate);
            result2 = 0;
            year2 = stoi(newDate.substr(0, 4));
            month2 = stoi(newDate.substr(5, 2));
            day2 = stoi(newDate.substr(8, 2));
            for (int yy = 2000; yy < year2; yy++)
                result2 += isLeapYear(yy) ? 366 : 365;
            for (int mm = 1; mm < month2; mm++)
                result2 += daysMonth(mm, year2);
            result2 += day2 - 1;
        }
    } while (!flag);

    int numDays = abs(result2 - result1);
    
    // Calculate rental fee
    if (numDays % 30 == 0) {
        if (type == 1) {
            rentalFee += (50 * qty) * (numDays / 30);
            sr.setRentalFee(rentalFee);
        }
        else if (type == 2) {
            rentalFee += (100 * qty) * (numDays / 30);
            sr.setRentalFee(rentalFee);
        }
        lowerMonth = false;
        setLowerMonthStatus(lowerMonth);
    }
    else if (numDays < 30) {
        if (type == 1) {
            rentalFee += (50 * qty);
            sr.setRentalFee(rentalFee);
        }
        else if (type == 2) {
            rentalFee += (100 * qty);
            sr.setRentalFee(rentalFee);
        }
        lowerMonth = true;
        setLowerMonthStatus(lowerMonth);
    }
    else if (numDays % 30 != 0) {
        if (type == 1) {
            rentalFee += (50 * qty) * ((numDays / 30) + 1);
            sr.setRentalFee(rentalFee);
        }
        else if (type == 2) {
            rentalFee += (100 * qty) * ((numDays / 30) + 1);
            sr.setRentalFee(rentalFee);
        }
        lowerMonth = false;
        setLowerMonthStatus(lowerMonth);
    }

    cout << "You had rent for " << numDays << " days. Your updated rental fee will be RM" << rentalFee << endl;

    // Get new rental months
    string mth, endDate;
    int no_days, rentMth;
    flag = false;
    do {
        cout << "Enter Month to Rent: ";
        getline(cin, mth);

        if (!isIntegerValid(mth)) {
            cout << "Invalid input. Please enter an integer value. " << endl;
            flag = false;
        }
        else if (stoi(mth) > 12) {
            cout << "Your rental months has exceeded 12 months, please enter again." << endl;
            flag = false;
        }
        else {
            rentMth = stoi(mth);
            sr.setMonth(rentMth);
            no_days = rentMth * 30;
            endDate = calcEndDate(day2, month2, year2, no_days);
            sr.setEndDate(endDate);
            flag = true;
            cout << "Your extended rental ends on: " << endDate << endl;
        }
    } while (!flag);

    // Read all data into linked list
    readData();

    // Update the booking in linked list
    SpaceRental* current = head;
    bool updated = false;
    while (current != nullptr) {
        if (current->ID == id) {
            current->type = sr.getType();
            current->quantity = sr.getQuantity();
            current->month = sr.getMonth();
            current->date = sr.getDate();
            current->rentalFee = sr.getRentalFee();
            current->endDate = sr.getEndDate();
            updated = true;
            break;
        }
        current = current->next;
    }

    if (!updated) {
        cout << "Error: Could not update booking." << endl;
        system("pause");
        return;
    }

    // Write all data back to file
    ofstream w;
    w.open("spacerental.txt", ios::out);
    if (!w) {
        cout << "Unable to open file for writing!" << endl;
        system("pause");
        return;
    }
    
    current = head;
    while (current != nullptr) {
        w << current->ID << "," << current->type << "," << current->quantity << "," 
          << current->month << "," << current->date << "," << current->rentalFee << "," 
          << current->endDate << "\n";
        current = current->next;
    }
    w.close();

    // Clean up linked list
    current = head;
    while (current != nullptr) {
        SpaceRental* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;

    cout << "Booking updated successfully." << endl;
    system("pause");
    return;
}

// Function to cancel booking of staff
void SpaceRental::cancelBooking(string& name, int id) {
    int year1, month1, day1, result1 = 0, year2, month2, day2, result2 = 0, roomType, qty, mth;
    float rentalFee;
    bool proceed = false, found = false, lowerMonth = false;
    string endDate, choice, startDate;
    ifstream r;
    r.open("spacerental.txt", ios::in);
    if (!r) {
        cout << "File Unable to Open." << endl;
        return;
    }
    string line;
    while (getline(r, line)) {
        stringstream ss(line);
        string fileIdStr, fileTypeStr, fileQtyStr, fileDate, fileRentalFee, fileEndDate, fileMthStr;

        if (getline(ss, fileIdStr, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && getline(ss, fileEndDate, ',')) {
            int fileId = stoi(fileIdStr);

            if (fileId == id) {
                rentalFee = stof(fileRentalFee);
                roomType = stoi(fileTypeStr);
                endDate = fileEndDate;
                mth = stoi(fileMthStr);
                qty = stoi(fileQtyStr);
                startDate = fileDate;
                year1 = stoi(fileDate.substr(0, 4));
                month1 = stoi(fileDate.substr(5, 2));
                day1 = stoi(fileDate.substr(8, 2));
                for (int yy = 1971; yy < year1; yy++)
                    result1 += isLeapYear(yy) ? 366 : 365;
                for (int mm = 1; mm < month1; mm++)
                    result1 += daysMonth(mm, year1);
                result1 += day1 - 1;
                found = true;
                break;
            }
        }
    }
    r.close();

    if (!found) {
        cout << "\nYour booking was not found" << endl;
        system("pause");
        return;
    }

    string date;
    bool flag = false;

    // Prompt user for confirmation
    while (!proceed) {
        cout << "\nAre you sure that you want to cancel your booking? (yes/no): ";
        cin >> choice;

        transform(choice.begin(), choice.end(), choice.begin(), ::tolower);

        if (choice == "yes") {
            proceed = true;
        }
        else if (choice == "no") {
            r.close();
            return;
            proceed = false;
        }
        else {
            cout << "Invalid input. Please enter a valid option." << endl;
        }
    }

    // Ask user for cancellation date.
    do {
        cout << "\nEnter Cancellation Date (YYYY-MM-DD): ";
        cin >> date;

        if (!isValidDate(date) && date.compare(startDate) != 0 || date.compare(startDate) < 0) {
            cout << "Invalid date format or date input. Please enter the date in the format 'YYYY-MM-DD'." << endl;
            flag = false;
        }
        else if (date.compare(startDate) == 0 || date.compare(startDate) > 0) {
            year2 = stoi(date.substr(0, 4));
            month2 = stoi(date.substr(5, 2));
            day2 = stoi(date.substr(8, 2));
            for (int yy = 1971; yy < year2; yy++)
                result2 += isLeapYear(yy) ? 366 : 365;
            for (int mm = 1; mm < month2; mm++)
                result2 += daysMonth(mm, year2);
            result2 += day2 - 1;
            flag = true;
        }
    } while (!flag);


    float originalFee = rentalFee;


    // Calculations for the rental days including the total rental fees
    int numDays = abs(result2 - result1);
    float newFee;
    cout << "Your number of rental days: " << numDays << endl;
    if (date.compare(endDate) > 0) {
        int endyr, endmth, endday, endResult = 0;
        endyr = stoi(endDate.substr(0, 4));
        endmth = stoi(endDate.substr(5, 2));
        endday = stoi(endDate.substr(8, 2));
        for (int yy = 1971; yy < endyr; yy++)
            endResult += isLeapYear(yy) ? 366 : 365;
        for (int mm = 1; mm < endmth; mm++)
            endResult += daysMonth(mm, endyr);
        endResult += endday - 1;
        int diffInDays = abs(result2 - endResult);
        int exceedMth;
        if (diffInDays % 30 == 0) {
            exceedMth = diffInDays / 30;
        }
        else if (diffInDays % 30 != 0) {
            exceedMth = (diffInDays / 30) + 1;
        }
        cout << "You had exceeded your rental durations for " << diffInDays << " days (" << exceedMth << " months), penalty will be charge accordingly to your total rental fees." << endl;
        if (numDays % 30 == 0) {
            if (roomType == 1) {
                newFee = (50 * (numDays / 30)) * qty + (25 * exceedMth);
                rentalFee += newFee - 100;
                cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
            }
            else if (roomType == 2) {
                newFee = (100 * (numDays / 30)) * qty + (50 * exceedMth);
                rentalFee += newFee - 100;
                cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
            }
            lowerMonth = false;
            setLowerMonthStatus(lowerMonth);
        }
        else if (numDays % 30 != 0) {
            if (roomType == 1) {
                newFee = (50 * ((numDays / 30) + 1)) * qty + (25 * exceedMth);
                rentalFee += newFee - 100;
                cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
            }
            else if (roomType == 2) {
                newFee = (100 * ((numDays / 30) + 1)) * qty + (50 * exceedMth);
                rentalFee += newFee - 100;
                cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
            }
            lowerMonth = false;
            setLowerMonthStatus(lowerMonth);
        }
    }
    else if (date.compare(endDate) < 0 || date.compare(endDate) == 0) {
        if (numDays < 30) {
            if (roomType == 1) {
                newFee = 50 * qty;
                rentalFee += newFee;
                cout << "Your rental is less than a month, deposit will not be refund.\nYour rental fees is RM " << rentalFee << ".\nThank you!" << endl;
                lowerMonth = true;
            }
            else if (roomType == 2) {
                newFee = 100 * qty;
                rentalFee += newFee;
                cout << "Your rental is less than a month, deposit will not be refund.\nYour rental fees is RM " << rentalFee << ".\nThank you!" << endl;
                lowerMonth = true;
            }
            setLowerMonthStatus(lowerMonth);
        }
        else if (numDays > 360) {
            cout << "You had rent more than 12 months, penalty of RM300 will be charged into your total rental fees." << endl;
            if (numDays % 30 == 0) {
                if (roomType == 1) {
                    newFee = (50 * (numDays / 30)) * qty + 300;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;
                }
                else if (roomType == 2) {
                    newFee = (100 * (numDays / 30)) * qty + 300;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;
                }
                lowerMonth = false;
                setLowerMonthStatus(lowerMonth);
            }
            else if (numDays % 30 != 0) {
                if (roomType == 1) {
                    newFee = (50 * ((numDays / 30) + 1)) * qty + 300;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;
                }
                else if (roomType == 2) {
                    newFee = (100 * ((numDays / 30) + 1)) * qty + 300;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;

                }
                lowerMonth = false;
                setLowerMonthStatus(lowerMonth);
            }
        }
        else {
            cout << "Your deposit will be deducted from your total rental fees." << endl;
            if (numDays % 30 == 0) {
                if (roomType == 1) {
                    newFee = (50 * (numDays / 30)) * qty;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
                }
                else if (roomType == 2) {
                    newFee = (100 * (numDays / 30)) * qty;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
                }
                lowerMonth = false;
                setLowerMonthStatus(lowerMonth);
            }
            else if (numDays % 30 != 0) {
                if (roomType == 1) {
                    newFee = (50 * ((numDays / 30) + 1)) * qty;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
                }
                else if (roomType == 2) {
                    newFee = (100 * ((numDays / 30) + 1)) * qty;
                    rentalFee += newFee - 100;
                    cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
                }
                lowerMonth = false;
                setLowerMonthStatus(lowerMonth);
            }
        }
    }

    stringstream s1, s2, s3;
    s1 << originalFee;
    s2 << newFee;
    s3 << rentalFee;
    string result = "\nFee Receipt\n------------------------\n";
    if (getStatus() && getLowerMonthStatus()) {

        result += "Original Fees - RM " + s1.str() + "\n(Added)Deposit - RM 100\n";
    }
    else if (getStatus()) {
        result += "Original Fees - RM " + s1.str() + "\n(Deducted)Deposit - RM 100\n";
    }
    else if (getLowerMonthStatus()) {
        result += "(Added)Deposit - RM 100\n";
    }
    result += "Calculated Fees - RM " + s2.str() + "\n";
    result += "------------------------\n";
    result += "Total: RM " + s3.str() + "\n\n";
    cout << result;

    readData();

    //Delete the booking data
    SpaceRental* curr = head;
    SpaceRental* prev = nullptr;

    while (curr != nullptr) {
        if (curr->ID == id) {
            break;
        }
        prev = curr;
        curr = curr->next;
    }
    if (curr != nullptr) {
        if (prev == nullptr) {
            head = curr->next;
        }
        else {
            prev->next = curr->next;
        }
        delete curr;
    }

    ofstream w;
    w.open("spacerental.txt", ios::out);
    SpaceRental* writeNode = head;
    while (writeNode != nullptr) {
        w << writeNode->ID << "," << writeNode->type << "," << writeNode->quantity << "," << writeNode->month << "," << writeNode->date << "," << writeNode->rentalFee << "," << writeNode->endDate << "\n";
        writeNode = writeNode->next;
    }
    w.close();

    // Clean up remaining linked list nodes
    SpaceRental* nextNode;
    curr = head;
    while (curr != nullptr) {
        nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;

    system("pause");
    return;
}

// Function to add a new booking for staff
void SpaceRental::booking(string& name, int id) {
    SpaceRental sr;
    bool flag = false, full = false, miniFull = false, bigFull = false, booking = false;
    int type, quantity, rentMth;
    string endDate;
    float rentalFee;
    int mini = 10, big = 10;
    ifstream r;
    r.open("spacerental.txt", ios::in);
    if (!r) {
        cout << "File Unable to Open." << endl;
        return;
    }
    else {
        string line;
        while (getline(r, line)) {
            stringstream ss(line);
            string fileIdStr, bookedType, bookedQty, fileDate, fileRentalFee, fileEndDate, bookedMth;
            if (getline(ss, fileIdStr, ',') && getline(ss, bookedType, ',') && getline(ss, bookedQty, ',') && getline(ss, bookedMth, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && getline(ss, fileEndDate, ',')) {
                int fileId = stoi(fileIdStr);
                if (fileId == id) {
                    cout << "\nYou had rent a space already! " << endl;
                    booking = true;
                    system("pause");
                    return;
                }
                else {
                    if (stoi(bookedType) == 1) {
                        mini -= stoi(bookedQty);
                    }
                    else {
                        big -= stoi(bookedQty);
                    }
                    if (mini == 0 && big == 0) {
                        full = true;
                    }
                    else if (mini == 0) {
                        miniFull = true;
                    }
                    else if (big == 0) {
                        bigFull = true;
                    }
                }
            }
        }
        r.close();
        if (!full && !booking) {
            string choice;
            char option;
            bool flag = false;
            string qty, date;
            // Ask user for options
            cout << "\nRules and regulations: " << endl;
            cout << "1. Monthly rentals are counted as 30 days. If total monthly rentals are above 30 days such as 32, it would be considered an additional month to be charged." << endl;
            cout << "2. Every staff is required to pay a deposit of RM100. If your rental duration is less than a month, the deposit will not be refunded. " << endl;
            cout << "3. No staff is allowed to rent for more than 12 months. Penalty of RM300 will be charge upon those who break the rules." << endl;
            cout << "4. Anyone who had exceeded their rental duration will be charged extra RM25 for mini space and RM50 for big space for every month exceeded." << endl;
            cout << "\nIMPORTANT!!! \nIf staff want to change space type, staff are required to cancel their current booking and rent a new space again!\n" << endl;
            cout << "Type of Spaces - (Price/Mth):\n";
            cout << "\t1. Mini Spaces - RM 50 (Available Units: " << mini << " )\n\t2. Big Spaces - RM 100 (Available Units: " << big << " )\n";

            do {
                cout << "\nChoice: ";
                cin >> choice;
                cin.ignore();
                if (choice == "1" || choice == "2") {
                    option = choice[0];
                    type = option - '0';
                    if (type == 1 && !miniFull || (type == 2 && !bigFull)) {
                        flag = true;
                        sr.setType(type);
                        break;
                    }
                    else if (type == 1 && miniFull) {
                        cout << "Mini Spaces are currently unavailable. Please come back later." << endl;
                        type = 0;
                        break;
                    }
                    else if (type == 2 && bigFull) {
                        cout << "Big Spaces are currently unavailable. Please come back later." << endl;
                        type = 0;
                        break;
                    }
                }
                else {
                    cout << "Invalid input. Please enter either '1' or '2'." << endl;
                }
            } while (!flag);
            flag = false;
            if (type != 0) {
                do {
                    // Enter quantity
                    cout << "Quantity: ";
                    getline(cin, qty);

                    if (isIntegerValid(qty)) {
                        quantity = stoi(qty);
                        if ((type == 1 && quantity <= mini) || (type == 2 && quantity <= big)) {
                            if (type == 1) {
                                mini -= quantity;
                            }
                            else {
                                big -= quantity;
                            }
                            flag = true;
                            sr.setQuantity(quantity);
                        }
                        else {
                            cout << "Insufficient quantity. Please enter a valid quantity." << endl;
                        }
                    }
                    else {
                        cout << "Invalid input. Please enter an integer value." << endl;
                    }
                } while (!flag);
            }

            flag = false;

            if (type != 0) {
                do {
                    // Enter rental date
                    cout << "Enter Rental Date (YYYY-MM-DD): ";
                    cin >> date;
                    cin.ignore();

                    if (!isValidDate(date)) {
                        cout << "Invalid date format. Please enter the date in the format 'YYYY-MM-DD'." << endl;
                        flag = false;
                    }
                    else {
                        flag = true;
                        sr.setDate(date);
                    }
                } while (!flag);

                string month;
                int yr, mth, day, no_days;
                flag = false;
                do {
                    // Enter months to rent
                    cout << "How many months do you want to rent?: ";
                    getline(cin, month);

                    if (!isIntegerValid(month)) {
                        cout << "Invalid input. Please enter an integer value. " << endl;
                        flag = false;
                    }
                    else if (stoi(month) > 12) {
                        cout << "You can't rent more than 12 months. Please enter again. " << endl;
                        flag = false;
                    }
                    else {
                        rentMth = stoi(month);
                        sr.setMonth(rentMth);
                        no_days = rentMth * 30;
                        yr = stoi(date.substr(0, 4));
                        mth = stoi(date.substr(5, 2));
                        day = stoi(date.substr(8, 2));
                        endDate = calcEndDate(day, mth, yr, no_days);
                        sr.setEndDate(endDate);
                        flag = true;
                        cout << "Your rental ends on: " << endDate << endl;
                    }
                } while (!flag);

                if (type == 1) {
                    rentalFee = 100;
                    sr.setRentalFee(rentalFee);
                }
                else if (type == 2) {
                    rentalFee = 100;
                    sr.setRentalFee(rentalFee);
                }
                cout << "Your deposit will be RM" << rentalFee << endl;

                // SpaceRental* newNode = new SpaceRental;
                // newNode->ID = id;
                // newNode->type = sr.getType();
                // newNode->quantity = sr.getQuantity();
                // newNode->month = sr.getMonth();
                // newNode->date = sr.getDate();
                // newNode->rentalFee = sr.getRentalFee();
                // newNode->endDate = sr.getEndDate();
                // newNode->next = nullptr;

                // if (head == nullptr) {
                //     head = newNode;
                // }
                // else {
                //     SpaceRental* current = head;
                //     while (current->next != nullptr) {
                //         current = current->next;
                //     }
                //     current->next = newNode;
                // }
                // ofstream w;
                // w.open("spacerental.txt", ios::out | ios::app);
                // // Write staff booking to the file
                // SpaceRental* current = head;
                // while (current != nullptr) {
                //     w << current->ID << "," << current->type << "," << current->quantity << "," << current->month << "," << current->date << "," << current->rentalFee << "," << current->endDate << "\n";
                //     current = current->next;
                // }
                // cout << "Successfully Rented.\n";
                // w.close();

                // SpaceRental* nextNode;
                // while (current != nullptr) {
                //     nextNode = current->next;
                //     delete current;
                //     current = nextNode;
                // }
                // head = nullptr;

                // system("pause");
                // staff(name, id);
                // Write directly to file
                ofstream w;
                w.open("spacerental.txt", ios::out | ios::app);
                if (!w) {
                    cout << "Unable to open file for writing!" << endl;
                    return;
                }
                
                w << id << "," << sr.getType() << "," << sr.getQuantity() << "," 
                << sr.getMonth() << "," << sr.getDate() << "," << sr.getRentalFee() 
                << "," << sr.getEndDate() << "\n";
                w.close();
                
                cout << "Successfully Rented.\n";
                system("pause");
                return;
            }
        }
        else if (full) {
            cout << "We are Sorry. All the spaces are currently rented. Please visit us back later." << endl;
            system("pause");
            return;
        }
        system("pause");
    }
}

// Function to search user based on id and password for login process.
bool SpaceRental::searchUser(int id, string& pw, string& name) {
    ifstream r;
    r.open("spacerentaluser.txt", ios::in);
    if (!r) {
        cout << "File Unable to Open." << endl;
        return false;
    }
    else {
        string line;
        while (getline(r, line)) {
            stringstream ss(line);
            string fileIdStr, filePw, fileNameStr;

            if (getline(ss, fileIdStr, ',') && getline(ss, fileNameStr, ',') && getline(ss, filePw)) {
                int fileId = stoi(fileIdStr);

                if (fileId == id && filePw == pw) {
                    name = fileNameStr;
                    r.close();
                    return true;
                }
            }
        }
    }
    r.close();
    return false;
}

// Function to search user based on id for registration process.
bool SpaceRental::searchRegisteredUser(int id, string& pw, string& name) {
    ifstream r;
    r.open("spacerentaluser.txt", ios::in);
    if (!r) {
        cout << "File Unable to Open." << endl;
        return false;
    }
    else {
        string line;
        while (getline(r, line)) {
            stringstream ss(line);
            string fileIdStr, filePw, fileNameStr;

            if (getline(ss, fileIdStr, ',') && getline(ss, fileNameStr, ',') && getline(ss, filePw)) {
                int fileId = stoi(fileIdStr);

                if (fileId == id) {
                    r.close();
                    return true;
                }
            }
        }
    }
    r.close();
    return false;
}

// Main Function
int main() {
    SpaceRental sr;
    string choice;
    bool flag = false;
    // do {
    //     system("cls");
    //     cout << "\tSPACE RENTAL MANAGEMENT SYSTEM" << endl;
    //     cout << "\t\t1. Register" << endl;
    //     cout << "\t\t2. Login" << endl;
    //     cout << "\t\t3. Exit" << endl;
    //     cout << "\t\tChoice: ";
    //     cin >> choice;

    //     if (choice == "1" || choice == "2" || choice == "3") {
    //         flag = true;
    //         break;
    //     }
    //     else {
    //         cout << "Invalid input. Please enter either '1', '2', or '3'." << endl;
    //     }
    // } while (!flag);

    // char option = choice[0];
    // switch (option) {
    // case '1':
    //     sr.Register();
    //     break;
    // case '2':
    //     sr.Login();
    //     break;
    // case '3':
    // default:
    //     cout << "Exited.\n\n";
    //     break;
    // }
    // return 0;

    while (true) {  // Add infinite loop
        do {
            system("cls");
            cout << "\tSPACE RENTAL MANAGEMENT SYSTEM" << endl;
            cout << "\t\t1. Register" << endl;
            cout << "\t\t2. Login" << endl;
            cout << "\t\t3. Exit" << endl;
            cout << "\t\tChoice: ";
            cin >> choice;

            if (choice == "1" || choice == "2" || choice == "3") {
                flag = true;
                break;
            }
            else {
                cout << "Invalid input. Please enter either '1', '2', or '3'." << endl;
            }
        } while (!flag);

        char option = choice[0];
        switch (option) {
        case '1':
            sr.Register();
            break;
        case '2':
            sr.Login();
            break;
        case '3':
            cout << "Exited.\n\n";
            return 0;  // Exit program
        default:
            break;
        }
        flag = false;  // Reset flag for next iteration
    }
    return 0;
}


// Function to register new staff account
void SpaceRental::Register() {
    SpaceRental sr;
    int id;
    string password, name;
    // Get staff ID
    cout << "\nEnter staff ID: ";
    cin >> id;
    sr.setID(id);
    // Validate staff ID
    while (cin.fail()) {
        cout << "Invalid input. Please enter a valid staff ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin >> id;
        sr.setID(id);
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Name: ";
    getline(cin, name);
    sr.setName(name);

    // Get staff password
    cout << "Enter password: ";
    getline(cin, password);
    sr.setPassword(password);

    if (searchRegisteredUser(id, password, name)) {
        cout << "ID has already been used" << endl;
        system("pause");
        return;
    }

    ofstream file;
    file.open("spacerentaluser.txt", ios::app);
    if (!file) {
        cout << "Unable to open file." << endl;
        return;
    }

    // Write staff information directly
    file << id << "," << name << "," << password << "\n";
    file.close();

    cout << "Registration successful!" << endl;
    system("pause");
    return; 
}

// Function to login to an registered staff account.
void SpaceRental::Login() {
    int id;
    string pw, name;

    // Clear the input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Get staff ID
    cout << "\nEnter staff ID: ";
    cin >> id;

    // Validate staff ID
    while (cin.fail()) {
        cout << "Invalid input. Please enter a valid staff ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin >> id;
    }

    // Get staff password
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter password: ";
    getline(cin, pw);

    // Check if the staff exists in the file
    if (searchUser(id, pw, name)) {
        cout << "Login successful!" << endl;
        staff(name, id); // Call the staff function with the logged-in staff ID
    }
    else {
        cout << "Wrong username or password.\n";
        system("pause");
        return;
    }
}

// #include <iostream>
// #include <algorithm>
// #include <limits>
// #include <fstream>
// #include <sstream>
// #include <string>
// #include "spacerental.h"
// using namespace std;

// // Main Menu
// // Main Menu
// void SpaceRental::staff(string& name, int id) {

//     string ch;
//     char option;
//     bool flag = false;
//     do {

//         system("cls");
//         ch = "";
//         option = '0';
//         cout << "\n------------------------SPACE RENTAL MANAGEMENT SYSTEM------------------------\n\n";
//         cout << "\tWelcome, " << name << " - " << id << endl;
//         cout << "\t1. Rent a Space\n\t2. View Booking Information\n\t3. View Account Information\n\t4. Edit Booking\n\t5. Cancel Booking\n\t6. Exit\n\tChoice: ";
//         cin >> ch;
//         cin.ignore(numeric_limits<streamsize>::max(), '\n');
//         if (ch == "1" || ch == "2" || ch == "3" || ch == "4" || ch == "5" || ch == "6") {
//             flag = true;
//             option = ch[0];
//         }
//         else {
//             cout << "Invalid input. Please enter either '1' or '2'." << endl;
//         }
//     } while (!flag);
    
//     switch (option) {
//     case '1':
//         booking(name, id);
//         break;
//     case '2':
//         viewBookingInformation(name, id);
//         break;  // Removed staff(name, id) - will loop back naturally
//     case '3':
//         viewCustInfo(name, id);
//         break;  // Removed staff(name, id) - will loop back naturally
//     case '4':
//         editBooking(name, id);
//         break;  // Removed staff(name, id) - editBooking will handle return
//     case '5':
//         cancelBooking(name, id);
//         break;  // Removed staff(name, id) - cancelBooking will handle return
//     case '6':
//         cout << "\tReturning to main menu...\n\n";
//         return;
//     default:
//         break;
//     }
// }

// // Function to view booking information of staff
// void SpaceRental::viewBookingInformation(string& name, int id) {
//     bool found = false;
//     ifstream r("spacerental.txt");
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//         return;
//     }
//     string line;
//     SpaceRental sr;
//     while (getline(r, line)) {
//         int i = 1;
//         stringstream ss(line);
//         string fileIdStr, fileTypeStr, fileQtyStr, fileDate, fileRentalFeef, fileEndDate, fileMthStr;

//         DynamicArray da(i);
//         sr.setDynamicArray(da);
//         if (getline(ss, fileIdStr, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFeef, ',') && getline(ss, fileEndDate, ',')) {
//             int fileId = stoi(fileIdStr);
//             int fileType = stoi(fileTypeStr);
//             int fileQty = stoi(fileQtyStr);
//             int fileMth = stoi(fileMthStr);
//             float fileRentalFee = stof(fileRentalFeef);
//             sr.setID(fileId);
//             sr.setName(name);
//             sr.setDate(fileDate);
//             sr.setEndDate(fileEndDate);
//             sr.setMonth(fileMth);
//             sr.setQuantity(fileQty);
//             sr.setRentalFee(fileRentalFee);
//             sr.setType(fileType);
//             sr.getDynamicArray().push_back(sr);
//             // Display booking info
//             if (sr.getID() == id) {
//                 cout << "\nBooking Information for User ID: " << sr.getID() << endl;
//                 cout << "----------------------------------" << endl;
//                 cout << "Type: " << (sr.getType() == 1 ? "Mini Spaces" : "Big Spaces") << endl;
//                 cout << "Quantity: " << sr.getQuantity() << endl;
//                 cout << "Date: " << sr.getDate() << endl;
//                 cout << "Month Rent: " << sr.getMonth() << endl;
//                 cout << "Total Rental Fee: RM" << sr.getRentalFee() << endl;
//                 cout << "Your rental ends on: " << sr.getEndDate() << endl;
//                 cout << "----------------------------------" << endl;
//                 found = true;
//                 break;
//             }
//         }
//         i++;
//     }

//     if (!found) {
//         cout << "\nNo booking records found." << endl;
//     }
//     system("pause");
//     return;
//     r.close();
// }

// // View personal account information of staff
// void SpaceRental::viewCustInfo(string& name, int id) {
//     ifstream r("spacerentaluser.txt");
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//         return;
//     }
//     SpaceRental sr;
//     string line;
//     while (getline(r, line)) {
//         int i = 1;
//         stringstream ss(line);
//         string fileIdStr, fileName, filePw;
//         DynamicArray da(i);
//         sr.setDynamicArray(da);
//         if (getline(ss, fileIdStr, ',') && getline(ss, fileName, ',') && getline(ss, filePw, ',')) {
//             int fileId = stoi(fileIdStr);
//             sr.setID(fileId);
//             sr.setName(fileName);
//             sr.setPassword(filePw);
//             sr.getDynamicArray().push_back(sr);
//             // Display account info
//             if (sr.getID() == id) {
//                 cout << "\nCustomer Information for User ID: " << sr.getID() << endl;
//                 cout << "----------------------------------" << endl;
//                 cout << "Name: " << sr.getName() << endl;
//                 cout << "Password: " << sr.getPassword() << endl;
//                 cout << "----------------------------------" << endl;
//             }
//         }
//     }
//     system("pause");
//     return
//     r.close();
// }

// // Function to read entered data by staff
// void SpaceRental::readData() {
//     ifstream r;
//     r.open("spacerental.txt");
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//     }
//     string line;
//     while (getline(r, line)) {
//         stringstream ss(line);
//         string fileId, fileTypeStr, fileQtyStr, fileDate, fileRentalFee, fileEndDate, fileMthStr;

//         // Read data
//         if (getline(ss, fileId, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && getline(ss, fileEndDate, ',')) {

//             SpaceRental* newNode = new SpaceRental;
//             newNode->ID = stoi(fileId);
//             newNode->type = stoi(fileTypeStr);
//             newNode->quantity = stoi(fileQtyStr);
//             newNode->month = stoi(fileMthStr);
//             newNode->date = fileDate;
//             newNode->rentalFee = stof(fileRentalFee);
//             newNode->endDate = fileEndDate;
//             newNode->next = nullptr;

//             if (head == nullptr) {
//                 head = newNode;
//             }
//             else {
//                 SpaceRental* current = head;
//                 while (current->next != nullptr) {
//                     current = current->next;
//                 }
//                 current->next = newNode;
//             }
//         }
//     }
//     r.close();
// }

// // Function to modify/edit booking information of staff
// void SpaceRental::editBooking(string& name, int id) {
//     SpaceRental sr;
//     bool flag = false, full = false, miniFull = false, bigFull = false, proceed = false;
//     int mini = 10, big = 10, type, qty, month, year1, month1, day1, result1, year2, month2, day2, result2;
//     float rentalFee;
//     string choice;
//     bool status = false;
    
//     ifstream r;
//     r.open("spacerental.txt");
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//         system("pause");
//         staff(name, id);  // Add this
//         return;
//     }

//     bool bookingFound = false;
//     string line;
//     while (getline(r, line)) {
//         stringstream ss(line);
//         string fileIdStr, fileTypeStr, fileQtyStr, fileDate, fileRentalFee, fileEndDate, fileMthStr;

//         if (getline(ss, fileIdStr, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && 
//             getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && 
//             getline(ss, fileEndDate, ',')) {
            
//             int fileId = stoi(fileIdStr);
//             if (fileId == id) {
//                 type = stoi(fileTypeStr);
//                 qty = stoi(fileQtyStr);
//                 endDate = fileDate;
//                 month = stoi(fileMthStr);
//                 sr.setType(type);
//                 sr.setID(fileId);
//                 rentalFee = stof(fileRentalFee);

//                 result1 = 0;
//                 year1 = stoi(fileDate.substr(0, 4));
//                 month1 = stoi(fileDate.substr(5, 2));
//                 day1 = stoi(fileDate.substr(8, 2));
//                 for (int yy = 2000; yy < year1; yy++)
//                     result1 += isLeapYear(yy) ? 366 : 365;
//                 for (int mm = 1; mm < month1; mm++)
//                     result1 += daysMonth(mm, year1);
//                 result1 += day1 - 1;

//                 bookingFound = true;
//             }
//             else {
//                 if (stoi(fileTypeStr) == 1) {
//                     mini -= stoi(fileQtyStr);
//                 }
//                 else {
//                     big -= stoi(fileQtyStr);
//                 }
//                 if (mini == 0 && big == 0) {
//                     full = true;
//                 }
//                 else if (mini == 0) {
//                     miniFull = true;
//                 }
//                 else if (big == 0) {
//                     bigFull = true;
//                 }
//             }
//         }
//     }
//     r.close();
    
//     if (!bookingFound) {
//         cout << "\nYour booking was not found." << endl;
//         system("pause");
//         staff(name, id);
//         return;
//     }
    
//     cout << "\nBooking found!" << endl;
    
//     // Check if spaces are FULL
//     if (full) {
//         cout << "We are Sorry. All the spaces are currently rented. Please visit us back later." << endl;
//         system("pause");
//         staff(name, id);
//         return;
//     }
    
//     // If the user's specific space type is full
//     if ((type == 1 && miniFull) || (type == 2 && bigFull)) {
//         cout << "Sorry, the space type you rented is currently fully booked." << endl;
//         system("pause");
//         staff(name, id);
//         return;
//     }
    
//     while (!proceed) {
//         cout << "\nAre you sure that you want to edit your booking information? (yes/no): ";
//         cin >> choice;
//         cin.ignore(numeric_limits<streamsize>::max(), '\n');

//         transform(choice.begin(), choice.end(), choice.begin(), ::tolower);

//         if (choice == "yes") {
//             proceed = true;
//             status = true;
//         }
//         else if (choice == "no") {
//             staff(name, id);
//             return;
//         }
//         else {
//             cout << "Invalid input. Please enter a valid option." << endl;
//         }
//     }
    
//     setStatus(status);
//     viewBookingInformation(name, id);
    
//     // Get new quantity
//     int newQty;
//     string qtys, newDate;
    
//     if (type == 1) { 
//         cout << "\n\nMini Spaces - Available Units: " << mini << endl; 
//     }
//     else if (type == 2) { 
//         cout << "\n\nBig Spaces - Available Units: " << big << endl; 
//     }
    
//     do {
//         cout << "Enter Quantity: ";
//         getline(cin, qtys);

//         if (isIntegerValid(qtys)) {
//             newQty = stoi(qtys);
//             if ((type == 1 && newQty <= mini) || (type == 2 && newQty <= big)) {
//                 flag = true;
//                 sr.setQuantity(newQty);
//             }
//             else {
//                 cout << "Insufficient quantity. Please enter a valid quantity." << endl;
//             }
//         }
//         else {
//             cout << "Invalid input. Please enter an integer value." << endl;
//         }
//     } while (!flag);
    
//     // Get new date
//     flag = false;
//     do {
//         cout << "Enter Today's Date (YYYY-MM-DD): ";
//         cin >> newDate;
//         cin.ignore();

//         if (!isValidDate(newDate) || newDate.compare(endDate) < 0) {
//             cout << "Invalid date format or date is before the current end date." << endl;
//             flag = false;
//         }
//         else if (newDate.compare(endDate) == 0 || newDate.compare(endDate) > 0) {
//             flag = true;
//             sr.setDate(newDate);
//             result2 = 0;
//             year2 = stoi(newDate.substr(0, 4));
//             month2 = stoi(newDate.substr(5, 2));
//             day2 = stoi(newDate.substr(8, 2));
//             for (int yy = 2000; yy < year2; yy++)
//                 result2 += isLeapYear(yy) ? 366 : 365;
//             for (int mm = 1; mm < month2; mm++)
//                 result2 += daysMonth(mm, year2);
//             result2 += day2 - 1;
//         }
//     } while (!flag);

//     int numDays = abs(result2 - result1);
    
//     // Calculate rental fee
//     if (numDays % 30 == 0) {
//         if (type == 1) {
//             rentalFee += (50 * qty) * (numDays / 30);
//             sr.setRentalFee(rentalFee);
//         }
//         else if (type == 2) {
//             rentalFee += (100 * qty) * (numDays / 30);
//             sr.setRentalFee(rentalFee);
//         }
//         lowerMonth = false;
//         setLowerMonthStatus(lowerMonth);
//     }
//     else if (numDays < 30) {
//         if (type == 1) {
//             rentalFee += (50 * qty);
//             sr.setRentalFee(rentalFee);
//         }
//         else if (type == 2) {
//             rentalFee += (100 * qty);
//             sr.setRentalFee(rentalFee);
//         }
//         lowerMonth = true;
//         setLowerMonthStatus(lowerMonth);
//     }
//     else if (numDays % 30 != 0) {
//         if (type == 1) {
//             rentalFee += (50 * qty) * ((numDays / 30) + 1);
//             sr.setRentalFee(rentalFee);
//         }
//         else if (type == 2) {
//             rentalFee += (100 * qty) * ((numDays / 30) + 1);
//             sr.setRentalFee(rentalFee);
//         }
//         lowerMonth = false;
//         setLowerMonthStatus(lowerMonth);
//     }

//     cout << "You had rent for " << numDays << " days. Your updated rental fee will be RM" << rentalFee << endl;

//     // Get new rental months
//     string mth, endDate;
//     int no_days, rentMth;
//     flag = false;
//     do {
//         cout << "Enter Month to Rent: ";
//         getline(cin, mth);

//         if (!isIntegerValid(mth)) {
//             cout << "Invalid input. Please enter an integer value. " << endl;
//             flag = false;
//         }
//         else if (stoi(mth) > 12) {
//             cout << "Your rental months has exceeded 12 months, please enter again." << endl;
//             flag = false;
//         }
//         else {
//             rentMth = stoi(mth);
//             sr.setMonth(rentMth);
//             no_days = rentMth * 30;
//             endDate = calcEndDate(day2, month2, year2, no_days);
//             sr.setEndDate(endDate);
//             flag = true;
//             cout << "Your extended rental ends on: " << endDate << endl;
//         }
//     } while (!flag);

//     // Read all data into linked list
//     readData();

//     // Update the booking in linked list
//     SpaceRental* current = head;
//     bool updated = false;
//     while (current != nullptr) {
//         if (current->ID == id) {
//             current->type = sr.getType();
//             current->quantity = sr.getQuantity();
//             current->month = sr.getMonth();
//             current->date = sr.getDate();
//             current->rentalFee = sr.getRentalFee();
//             current->endDate = sr.getEndDate();
//             updated = true;
//             break;
//         }
//         current = current->next;
//     }

//     if (!updated) {
//         cout << "Error: Could not update booking." << endl;
//         system("pause");
//         staff(name, id);
//         return;
//     }

//     // Write all data back to file
//     ofstream w;
//     w.open("spacerental.txt", ios::out);
//     if (!w) {
//         cout << "Unable to open file for writing!" << endl;
//         system("pause");
//         staff(name, id);
//         return;
//     }
    
//     current = head;
//     while (current != nullptr) {
//         w << current->ID << "," << current->type << "," << current->quantity << "," 
//           << current->month << "," << current->date << "," << current->rentalFee << "," 
//           << current->endDate << "\n";
//         current = current->next;
//     }
//     w.close();

//     // Clean up linked list
//     current = head;
//     while (current != nullptr) {
//         SpaceRental* nextNode = current->next;
//         delete current;
//         current = nextNode;
//     }
//     head = nullptr;

//     cout << "Booking updated successfully." << endl;
//     system("pause");
//     staff(name, id);  // Add this at the end
//     return;
// }

// // Function to cancel booking of staff
// void SpaceRental::cancelBooking(string& name, int id) {
//     int year1, month1, day1, result1 = 0, year2, month2, day2, result2 = 0, roomType, qty, mth;
//     float rentalFee;
//     bool proceed = false, found = false, lowerMonth = false;
//     string endDate, choice, startDate;
//     ifstream r;
//     r.open("spacerental.txt", ios::in);
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//         return;
//     }
//     string line;
//     while (getline(r, line)) {
//         stringstream ss(line);
//         string fileIdStr, fileTypeStr, fileQtyStr, fileDate, fileRentalFee, fileEndDate, fileMthStr;

//         if (getline(ss, fileIdStr, ',') && getline(ss, fileTypeStr, ',') && getline(ss, fileQtyStr, ',') && getline(ss, fileMthStr, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && getline(ss, fileEndDate, ',')) {
//             int fileId = stoi(fileIdStr);

//             if (fileId == id) {
//                 rentalFee = stof(fileRentalFee);
//                 roomType = stoi(fileTypeStr);
//                 endDate = fileEndDate;
//                 mth = stoi(fileMthStr);
//                 qty = stoi(fileQtyStr);
//                 startDate = fileDate;
//                 year1 = stoi(fileDate.substr(0, 4));
//                 month1 = stoi(fileDate.substr(5, 2));
//                 day1 = stoi(fileDate.substr(8, 2));
//                 for (int yy = 1971; yy < year1; yy++)
//                     result1 += isLeapYear(yy) ? 366 : 365;
//                 for (int mm = 1; mm < month1; mm++)
//                     result1 += daysMonth(mm, year1);
//                 result1 += day1 - 1;
//                 found = true;
//                 break;
//             }
//         }
//     }
//     if (!found) {
//         cout << "\nYour booking was not found" << endl;
//         system("pause");
//         staff(name, id);
//     }
//     r.close();

//     string date;
//     bool flag;

//     // Prompt user for confirmation
//     while (!proceed) {
//         cout << "\nAre you sure that you want to cancel your booking? (yes/no): ";
//         cin >> choice;

//         transform(choice.begin(), choice.end(), choice.begin(), ::tolower);

//         if (choice == "yes") {
//             proceed = true;
//         }
//         else if (choice == "no") {
//             r.close();
//             staff(name, id);
//             proceed = false;
//         }
//         else {
//             cout << "Invalid input. Please enter a valid option." << endl;
//         }
//     }

//     // Ask user for cancellation date.
//     do {
//         cout << "\nEnter Cancellation Date (YYYY-MM-DD): ";
//         cin >> date;

//         if (!isValidDate(date) && date.compare(startDate) != 0 || date.compare(startDate) < 0) {
//             cout << "Invalid date format or date input. Please enter the date in the format 'YYYY-MM-DD'." << endl;
//             flag = false;
//         }
//         else if (date.compare(startDate) == 0 || date.compare(startDate) > 0) {
//             year2 = stoi(date.substr(0, 4));
//             month2 = stoi(date.substr(5, 2));
//             day2 = stoi(date.substr(8, 2));
//             for (int yy = 1971; yy < year2; yy++)
//                 result2 += isLeapYear(yy) ? 366 : 365;
//             for (int mm = 1; mm < month2; mm++)
//                 result2 += daysMonth(mm, year2);
//             result2 += day2 - 1;
//             flag = true;
//         }
//     } while (!flag);


//     float originalFee = rentalFee;


//     // Calculations for the rental days including the total rental fees
//     int numDays = abs(result2 - result1);
//     float newFee;
//     cout << "Your number of rental days: " << numDays << endl;
//     if (date.compare(endDate) > 0) {
//         int endyr, endmth, endday, endResult = 0;
//         endyr = stoi(endDate.substr(0, 4));
//         endmth = stoi(endDate.substr(5, 2));
//         endday = stoi(endDate.substr(8, 2));
//         for (int yy = 1971; yy < endyr; yy++)
//             endResult += isLeapYear(yy) ? 366 : 365;
//         for (int mm = 1; mm < endmth; mm++)
//             endResult += daysMonth(mm, endyr);
//         endResult += endday - 1;
//         int diffInDays = abs(result2 - endResult);
//         int exceedMth;
//         if (diffInDays % 30 == 0) {
//             exceedMth = diffInDays / 30;
//         }
//         else if (diffInDays % 30 != 0) {
//             exceedMth = (diffInDays / 30) + 1;
//         }
//         cout << "You had exceeded your rental durations for " << diffInDays << " days (" << exceedMth << " months), penalty will be charge accordingly to your total rental fees." << endl;
//         if (numDays % 30 == 0) {
//             if (roomType == 1) {
//                 newFee = (50 * (numDays / 30)) * qty + (25 * exceedMth);
//                 rentalFee += newFee - 100;
//                 cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//             }
//             else if (roomType == 2) {
//                 newFee = (100 * (numDays / 30)) * qty + (50 * exceedMth);
//                 rentalFee += newFee - 100;
//                 cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//             }
//             lowerMonth = false;
//             setLowerMonthStatus(lowerMonth);
//         }
//         else if (numDays % 30 != 0) {
//             if (roomType == 1) {
//                 newFee = (50 * ((numDays / 30) + 1)) * qty + (25 * exceedMth);
//                 rentalFee += newFee - 100;
//                 cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//             }
//             else if (roomType == 2) {
//                 newFee = (100 * ((numDays / 30) + 1)) * qty + (50 * exceedMth);
//                 rentalFee += newFee - 100;
//                 cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//             }
//             lowerMonth = false;
//             setLowerMonthStatus(lowerMonth);
//         }
//     }
//     else if (date.compare(endDate) < 0 || date.compare(endDate) == 0) {
//         if (numDays < 30) {
//             if (roomType == 1) {
//                 newFee = 50 * qty;
//                 rentalFee += newFee;
//                 cout << "Your rental is less than a month, deposit will not be refund.\nYour rental fees is RM " << rentalFee << ".\nThank you!" << endl;
//                 lowerMonth = true;
//             }
//             else if (roomType == 2) {
//                 newFee = 100 * qty;
//                 rentalFee += newFee;
//                 cout << "Your rental is less than a month, deposit will not be refund.\nYour rental fees is RM " << rentalFee << ".\nThank you!" << endl;
//                 lowerMonth = true;
//             }
//             setLowerMonthStatus(lowerMonth);
//         }
//         else if (numDays > 360) {
//             cout << "You had rent more than 12 months, penalty of RM300 will be charged into your total rental fees." << endl;
//             if (numDays % 30 == 0) {
//                 if (roomType == 1) {
//                     newFee = (50 * (numDays / 30)) * qty + 300;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;
//                 }
//                 else if (roomType == 2) {
//                     newFee = (100 * (numDays / 30)) * qty + 300;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;
//                 }
//                 lowerMonth = false;
//                 setLowerMonthStatus(lowerMonth);
//             }
//             else if (numDays % 30 != 0) {
//                 if (roomType == 1) {
//                     newFee = (50 * ((numDays / 30) + 1)) * qty + 300;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;
//                 }
//                 else if (roomType == 2) {
//                     newFee = (100 * ((numDays / 30) + 1)) * qty + 300;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction of deposit is RM " << rentalFee << endl;

//                 }
//                 lowerMonth = false;
//                 setLowerMonthStatus(lowerMonth);
//             }
//         }
//         else {
//             cout << "Your deposit will be deducted from your total rental fees." << endl;
//             if (numDays % 30 == 0) {
//                 if (roomType == 1) {
//                     newFee = (50 * (numDays / 30)) * qty;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//                 }
//                 else if (roomType == 2) {
//                     newFee = (100 * (numDays / 30)) * qty;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//                 }
//                 lowerMonth = false;
//                 setLowerMonthStatus(lowerMonth);
//             }
//             else if (numDays % 30 != 0) {
//                 if (roomType == 1) {
//                     newFee = (50 * ((numDays / 30) + 1)) * qty;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//                 }
//                 else if (roomType == 2) {
//                     newFee = (100 * ((numDays / 30) + 1)) * qty;
//                     rentalFee += newFee - 100;
//                     cout << "Your total rental fee after deduction is RM " << rentalFee << endl;
//                 }
//                 lowerMonth = false;
//                 setLowerMonthStatus(lowerMonth);
//             }
//         }
//     }

//     stringstream s1, s2, s3;
//     s1 << originalFee;
//     s2 << newFee;
//     s3 << rentalFee;
//     string result = "\nFee Receipt\n------------------------\n";
//     if (getStatus() && getLowerMonthStatus()) {

//         result += "Original Fees - RM " + s1.str() + "\n(Added)Deposit - RM 100\n";
//     }
//     else if (getStatus()) {
//         result += "Original Fees - RM " + s1.str() + "\n(Deducted)Deposit - RM 100\n";
//     }
//     else if (getLowerMonthStatus()) {
//         result += "(Added)Deposit - RM 100\n";
//     }
//     result += "Calculated Fees - RM " + s2.str() + "\n";
//     result += "------------------------\n";
//     result += "Total: RM " + s3.str() + "\n\n";
//     cout << result;

//     readData();

//     //Delete the booking data
//     SpaceRental* curr = head;
//     SpaceRental* prev = nullptr;

//     while (curr->next != nullptr) {
//         if (curr->ID == id) {
//             break;
//         }
//         prev = curr;
//         curr = curr->next;
//     }
//     if (prev == nullptr) {
//         head = curr->next;
//     }
//     else {
//         prev->next = curr->next;
//     }

//     ofstream w;
//     w.open("spacerental.txt", ios::out);
//     curr = head;
//     while (curr != nullptr) {
//         w << curr->ID << "," << curr->type << "," << curr->quantity << "," << curr->month << "," << curr->date << "," << curr->rentalFee << "," << curr->endDate << "\n";
//         curr = curr->next;
//     }
//     SpaceRental* nextNode;
//     while (curr != nullptr) {
//         nextNode = curr->next;
//         delete curr;
//         curr = nextNode;
//     }
//     head = nullptr;
//     w.close();

//     system("pause");
//     staff(name, id);  // Add this at the end
//     return;
// }

// // Function to add a new booking for staff
// void SpaceRental::booking(string& name, int id) {
//     SpaceRental sr;
//     bool flag = false, full = false, miniFull = false, bigFull = false, booking = false;
//     int type, quantity, rentMth;
//     string endDate;
//     float rentalFee;
//     int mini = 10, big = 10;
//     ifstream r;
//     r.open("spacerental.txt", ios::in);
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//         return;
//     }
//     else {
//         string line;
//         while (getline(r, line)) {
//             stringstream ss(line);
//             string fileIdStr, bookedType, bookedQty, fileDate, fileRentalFee, fileEndDate, bookedMth;
//             if (getline(ss, fileIdStr, ',') && getline(ss, bookedType, ',') && getline(ss, bookedQty, ',') && getline(ss, bookedMth, ',') && getline(ss, fileDate, ',') && getline(ss, fileRentalFee, ',') && getline(ss, fileEndDate, ',')) {
//                 int fileId = stoi(fileIdStr);
//                 if (fileId == id) {
//                     cout << "\nYou had rent a space already! " << endl;
//                     booking = true;
//                     system("pause");
//                     staff(name, id);
//                     return;
//                 }
//                 else {
//                     if (stoi(bookedType) == 1) {
//                         mini -= stoi(bookedQty);
//                     }
//                     else {
//                         big -= stoi(bookedQty);
//                     }
//                     if (mini == 0 && big == 0) {
//                         full = true;
//                     }
//                     else if (mini == 0) {
//                         miniFull = true;
//                     }
//                     else if (big == 0) {
//                         bigFull = true;
//                     }
//                 }
//             }
//         }
//         r.close();
//         if (!full && !booking) {
//             string choice;
//             char option;
//             bool flag = false;
//             string qty, date;
//             // Ask user for options
//             cout << "\nRules and regulations: " << endl;
//             cout << "1. Monthly rentals are counted as 30 days. If total monthly rentals are above 30 days such as 32, it would be considered an additional month to be charged." << endl;
//             cout << "2. Every staff is required to pay a deposit of RM100. If your rental duration is less than a month, the deposit will not be refunded. " << endl;
//             cout << "3. No staff is allowed to rent for more than 12 months. Penalty of RM300 will be charge upon those who break the rules." << endl;
//             cout << "4. Anyone who had exceeded their rental duration will be charged extra RM25 for mini space and RM50 for big space for every month exceeded." << endl;
//             cout << "\nIMPORTANT!!! \nIf staff want to change space type, staff are required to cancel their current booking and rent a new space again!\n" << endl;
//             cout << "Type of Spaces - (Price/Mth):\n";
//             cout << "\t1. Mini Spaces - RM 50 (Available Units: " << mini << " )\n\t2. Big Spaces - RM 100 (Available Units: " << big << " )\n";

//             do {
//                 cout << "\nChoice: ";
//                 cin >> choice;
//                 cin.ignore();
//                 if (choice == "1" || choice == "2") {
//                     option = choice[0];
//                     type = option - '0';
//                     if (type == 1 && !miniFull || (type == 2 && !bigFull)) {
//                         flag = true;
//                         sr.setType(type);
//                         break;
//                     }
//                     else if (type == 1 && miniFull) {
//                         cout << "Mini Spaces are currently unavailable. Please come back later." << endl;
//                         type = 0;
//                         break;
//                     }
//                     else if (type == 2 && bigFull) {
//                         cout << "Big Spaces are currently unavailable. Please come back later." << endl;
//                         type = 0;
//                         break;
//                     }
//                 }
//                 else {
//                     cout << "Invalid input. Please enter either '1' or '2'." << endl;
//                 }
//             } while (!flag);
//             flag = false;
//             if (type != 0) {
//                 do {
//                     // Enter quantity
//                     cout << "Quantity: ";
//                     getline(cin, qty);

//                     if (isIntegerValid(qty)) {
//                         quantity = stoi(qty);
//                         if ((type == 1 && quantity <= mini) || (type == 2 && quantity <= big)) {
//                             if (type == 1) {
//                                 mini -= quantity;
//                             }
//                             else {
//                                 big -= quantity;
//                             }
//                             flag = true;
//                             sr.setQuantity(quantity);
//                         }
//                         else {
//                             cout << "Insufficient quantity. Please enter a valid quantity." << endl;
//                         }
//                     }
//                     else {
//                         cout << "Invalid input. Please enter an integer value." << endl;
//                     }
//                 } while (!flag);
//             }

//             flag = false;

//             if (type != 0) {
//                 do {
//                     // Enter rental date
//                     cout << "Enter Rental Date (YYYY-MM-DD): ";
//                     cin >> date;
//                     cin.ignore();

//                     if (!isValidDate(date)) {
//                         cout << "Invalid date format. Please enter the date in the format 'YYYY-MM-DD'." << endl;
//                         flag = false;
//                     }
//                     else {
//                         flag = true;
//                         sr.setDate(date);
//                     }
//                 } while (!flag);

//                 string month;
//                 int yr, mth, day, no_days;
//                 flag = false;
//                 do {
//                     // Enter months to rent
//                     cout << "How many months do you want to rent?: ";
//                     getline(cin, month);

//                     if (!isIntegerValid(month)) {
//                         cout << "Invalid input. Please enter an integer value. " << endl;
//                         flag = false;
//                     }
//                     else if (stoi(month) > 12) {
//                         cout << "You can't rent more than 12 months. Please enter again. " << endl;
//                         flag = false;
//                     }
//                     else {
//                         rentMth = stoi(month);
//                         sr.setMonth(rentMth);
//                         no_days = rentMth * 30;
//                         yr = stoi(date.substr(0, 4));
//                         mth = stoi(date.substr(5, 2));
//                         day = stoi(date.substr(8, 2));
//                         endDate = calcEndDate(day, mth, yr, no_days);
//                         sr.setEndDate(endDate);
//                         flag = true;
//                         cout << "Your rental ends on: " << endDate << endl;
//                     }
//                 } while (!flag);

//                 if (type == 1) {
//                     rentalFee = 100;
//                     sr.setRentalFee(rentalFee);
//                 }
//                 else if (type == 2) {
//                     rentalFee = 100;
//                     sr.setRentalFee(rentalFee);
//                 }
//                 cout << "Your deposit will be RM" << rentalFee << endl;

//                 // SpaceRental* newNode = new SpaceRental;
//                 // newNode->ID = id;
//                 // newNode->type = sr.getType();
//                 // newNode->quantity = sr.getQuantity();
//                 // newNode->month = sr.getMonth();
//                 // newNode->date = sr.getDate();
//                 // newNode->rentalFee = sr.getRentalFee();
//                 // newNode->endDate = sr.getEndDate();
//                 // newNode->next = nullptr;

//                 // if (head == nullptr) {
//                 //     head = newNode;
//                 // }
//                 // else {
//                 //     SpaceRental* current = head;
//                 //     while (current->next != nullptr) {
//                 //         current = current->next;
//                 //     }
//                 //     current->next = newNode;
//                 // }
//                 // ofstream w;
//                 // w.open("spacerental.txt", ios::out | ios::app);
//                 // // Write staff booking to the file
//                 // SpaceRental* current = head;
//                 // while (current != nullptr) {
//                 //     w << current->ID << "," << current->type << "," << current->quantity << "," << current->month << "," << current->date << "," << current->rentalFee << "," << current->endDate << "\n";
//                 //     current = current->next;
//                 // }
//                 // cout << "Successfully Rented.\n";
//                 // w.close();

//                 // SpaceRental* nextNode;
//                 // while (current != nullptr) {
//                 //     nextNode = current->next;
//                 //     delete current;
//                 //     current = nextNode;
//                 // }
//                 // head = nullptr;

//                 // system("pause");
//                 // staff(name, id);
//                 // Write directly to file
//                 ofstream w;
//                 w.open("spacerental.txt", ios::out | ios::app);
//                 if (!w) {
//                     cout << "Unable to open file for writing!" << endl;
//                     return;
//                 }
                
//                 w << id << "," << sr.getType() << "," << sr.getQuantity() << "," 
//                 << sr.getMonth() << "," << sr.getDate() << "," << sr.getRentalFee() 
//                 << "," << sr.getEndDate() << "\n";
//                 w.close();
                
//                 cout << "Successfully Rented.\n";
//                 system("pause");
//                 staff(name, id);
//             }
//         }
//         else if (full) {
//             cout << "We are Sorry. All the spaces are currently rented. Please visit us back later." << endl;
//             system("pause");
//             staff(name, id);
//         }
//         system("pause");
//     }
// }

// // Function to search user based on id and password for login process.
// bool SpaceRental::searchUser(int id, string& pw, string& name) {
//     ifstream r;
//     r.open("spacerentaluser.txt", ios::in);
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//         return false;
//     }
//     else {
//         string line;
//         while (getline(r, line)) {
//             stringstream ss(line);
//             string fileIdStr, filePw, fileNameStr;

//             if (getline(ss, fileIdStr, ',') && getline(ss, fileNameStr, ',') && getline(ss, filePw)) {
//                 int fileId = stoi(fileIdStr);

//                 if (fileId == id && filePw == pw) {
//                     name = fileNameStr;
//                     r.close();
//                     return true;
//                 }
//             }
//         }
//     }
//     r.close();
//     return false;
// }

// // Function to search user based on id for registration process.
// bool SpaceRental::searchRegisteredUser(int id, string& pw, string& name) {
//     ifstream r;
//     r.open("spacerentaluser.txt", ios::in);
//     if (!r) {
//         cout << "File Unable to Open." << endl;
//         return false;
//     }
//     else {
//         string line;
//         while (getline(r, line)) {
//             stringstream ss(line);
//             string fileIdStr, filePw, fileNameStr;

//             if (getline(ss, fileIdStr, ',') && getline(ss, fileNameStr, ',') && getline(ss, filePw)) {
//                 int fileId = stoi(fileIdStr);

//                 if (fileId == id) {
//                     r.close();
//                     return true;
//                 }
//             }
//         }
//     }
//     r.close();
//     return false;
// }

// // Main Function
// int main() {
//     SpaceRental sr;
//     string choice;
//     bool flag = false;
//     // do {
//     //     system("cls");
//     //     cout << "\tSPACE RENTAL MANAGEMENT SYSTEM" << endl;
//     //     cout << "\t\t1. Register" << endl;
//     //     cout << "\t\t2. Login" << endl;
//     //     cout << "\t\t3. Exit" << endl;
//     //     cout << "\t\tChoice: ";
//     //     cin >> choice;

//     //     if (choice == "1" || choice == "2" || choice == "3") {
//     //         flag = true;
//     //         break;
//     //     }
//     //     else {
//     //         cout << "Invalid input. Please enter either '1', '2', or '3'." << endl;
//     //     }
//     // } while (!flag);

//     // char option = choice[0];
//     // switch (option) {
//     // case '1':
//     //     sr.Register();
//     //     break;
//     // case '2':
//     //     sr.Login();
//     //     break;
//     // case '3':
//     // default:
//     //     cout << "Exited.\n\n";
//     //     break;
//     // }
//     // return 0;

//     while (true) {  // Add infinite loop
//         do {
//             system("cls");
//             cout << "\tSPACE RENTAL MANAGEMENT SYSTEM" << endl;
//             cout << "\t\t1. Register" << endl;
//             cout << "\t\t2. Login" << endl;
//             cout << "\t\t3. Exit" << endl;
//             cout << "\t\tChoice: ";
//             cin >> choice;

//             if (choice == "1" || choice == "2" || choice == "3") {
//                 flag = true;
//                 break;
//             }
//             else {
//                 cout << "Invalid input. Please enter either '1', '2', or '3'." << endl;
//             }
//         } while (!flag);

//         char option = choice[0];
//         switch (option) {
//         case '1':
//             sr.Register();
//             break;
//         case '2':
//             sr.Login();
//             break;
//         case '3':
//             cout << "Exited.\n\n";
//             return 0;  // Exit program
//         default:
//             break;
//         }
//         flag = false;  // Reset flag for next iteration
//     }
//     return 0;
// }


// // Function to register new staff account
// void SpaceRental::Register() {
//     SpaceRental sr;
//     int id;
//     string password, name;
//     // Get staff ID
//     cout << "\nEnter staff ID: ";
//     cin >> id;
//     sr.setID(id);
//     // Validate staff ID
//     while (cin.fail()) {
//         cout << "Invalid input. Please enter a valid staff ID: ";
//         cin.clear();
//         cin.ignore(numeric_limits<streamsize>::max(), '\n');
//         cin >> id;
//         sr.setID(id);
//     }

//     cin.ignore(numeric_limits<streamsize>::max(), '\n');
//     cout << "Enter Name: ";
//     getline(cin, name);
//     sr.setName(name);

//     // Get staff password
//     cout << "Enter password: ";
//     getline(cin, password);
//     sr.setPassword(password);

//     if (searchRegisteredUser(id, password, name)) {
//         cout << "ID has already been used" << endl;
//         system("pause");
//         return;
//     }

//     ofstream file;
//     file.open("spacerentaluser.txt", ios::app);
//     if (!file) {
//         cout << "Unable to open file." << endl;
//         return;
//     }

//     // Write staff information directly
//     file << id << "," << name << "," << password << "\n";
//     file.close();

//     cout << "Registration successful!" << endl;
//     system("pause");
//     return; 
// }

// // Function to login to an registered staff account.
// void SpaceRental::Login() {
//     int id;
//     string pw, name;

//     // Clear the input buffer
//     cin.ignore(numeric_limits<streamsize>::max(), '\n');

//     // Get staff ID
//     cout << "\nEnter staff ID: ";
//     cin >> id;

//     // Validate staff ID
//     while (cin.fail()) {
//         cout << "Invalid input. Please enter a valid staff ID: ";
//         cin.clear();
//         cin.ignore(numeric_limits<streamsize>::max(), '\n');
//         cin >> id;
//     }

//     // Get staff password
//     cin.ignore(numeric_limits<streamsize>::max(), '\n');
//     cout << "Enter password: ";
//     getline(cin, pw);

//     // Check if the staff exists in the file
//     if (searchUser(id, pw, name)) {
//         cout << "Login successful!" << endl;
//         staff(name, id); // Call the staff function with the logged-in staff ID
//     }
//     else {
//         cout << "Wrong username or password.\n";
//         system("pause");
//         return;
//     }
// }