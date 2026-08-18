#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Major {
protected:
    string majorName;
    float pricePerHour;

public:
    Major(string name, float price) : majorName(name), pricePerHour(price) {}
    virtual ~Major() {}

    string getMajorName() const { return majorName; }
    
    virtual float calculateFees(int hours) const {
        return (pricePerHour * hours) + 50;
    }
};

class ITMajor : public Major {
public:
    ITMajor() : Major("IT", 20) {}
};

class CyberMajor : public Major {
public:
    CyberMajor() : Major("Cyber", 25) {}
};

class AIMajor : public Major {
public:
    AIMajor() : Major("AI", 30) {}
};

class Student {
private:
    string firstName;
    string lastName;
    string idNumber;
    string universalNumber;
    float average;
    int hours;
    Major* studentMajor;

public:

Student(string fName, string lName, string id, string uniNum, float avg, int hrs, Major* major) {
        firstName = fName;
        lastName = lName;
        idNumber = id;
        universalNumber = uniNum;
        average = avg;
        hours = hrs;
        studentMajor = major;
    }

    string getGrade() const {
        if (average >= 84) return "Excellent";
        if (average >= 76) return "Very Good";
        if (average >= 68) return "Good";
        if (average >= 60) return "Acceptable";
        return "Fail";
    }

    void displaySummary() const {
        cout << "\n--- Student Data Summary ---" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "First Name: " << firstName << endl;
        cout << "Last Name: " << lastName << endl;
        cout << "National Number: " << idNumber << endl;
        cout << "Universal Number: " << universalNumber << endl;
        cout << "Major: " << studentMajor->getMajorName() << endl;
        cout << "Number of hours: " << hours << endl;
        cout << "Average: " << average << endl;
        cout << "Grade: " << getGrade() << endl;
        cout << "Total price = " << studentMajor->calculateFees(hours) << endl;
        cout << "-----------------------------------------" << endl;
    }
};

int main() {
    string firstName, lastName, idNumber, universalNumber, majorChoice;
    float average;
    int hours;
    Major* selectedMajor = nullptr;

    cout << "Welcome to the Student Management System" << endl;
    cout << "Please enter the student information" << endl;
    
    cout << "Enter first name: ";
    getline(cin, firstName);
    
    cout << "Enter last name: ";
    getline(cin, lastName);
    
    cout << "Enter national number: ";
    getline(cin, idNumber);
    
    cout << "Enter universal number: ";
    getline(cin, universalNumber);
    
    cout << "Enter your major (IT, Cyber, AI): ";
    getline(cin, majorChoice);
    
    if (majorChoice == "IT") {
        selectedMajor = new ITMajor();
    } else if (majorChoice == "Cyber") {
        selectedMajor = new CyberMajor();
    } else if (majorChoice == "AI") {
        selectedMajor = new AIMajor();
    } else {
        cout << "Major not found! Exiting..." << endl;
        return 0;
    }

    cout << "Enter your Average: ";
    cin >> average;

    cout << "Enter number of hours (not exceeding 18 hours): " << endl;
    do {
        cin >> hours;
        if (hours > 18) {
            cout << "Error: Number of hours cannot exceed 18. Try again: ";
        }
    } while (hours > 18);

    Student student(firstName, lastName, idNumber, universalNumber, average, hours, selectedMajor);
    
    student.displaySummary();

    delete selectedMajor;

    cout << "\nPress Enter to exit...";
    cin.ignore();
    cin.get();
    return 0;
}
