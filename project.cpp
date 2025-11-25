#include <iostream>
#include <iomanip>
#include <map>
#include <queue>
#include <string>

using namespace std;

// Month structure for Linked List
struct MonthNode {
    int monthNumber;
    string monthName;
    int days;
    MonthNode* next;
};

map<string, string> events; // Key: "DD-MM-YYYY", Value: Event Description
queue<pair<string, string>> eventQueue; // FIFO event list

string monthNames[] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getStartDay(int year, int month) {
    if (month < 3) {
        month += 12;
        year--;
    }
    int d = 1;
    int k = year % 100;
    int j = year / 100;
    int day = (d + 13 * (month + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
    return (day + 6) % 7;
}

MonthNode* buildCalendar(int year) {
    if (isLeapYear(year)) daysInMonth[1] = 29;
    else daysInMonth[1] = 28;

    MonthNode* head = nullptr;
    MonthNode* tail = nullptr;

    for (int i = 0; i < 12; i++) {
        MonthNode* node = new MonthNode;
        node->monthNumber = i + 1;
        node->monthName = monthNames[i];
        node->days = daysInMonth[i];
        node->next = nullptr;

        if (!head) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void addEvent() {
    int d, m, y;
    string note;
    cout << "Enter date (DD MM YYYY): ";
    cin >> d >> m >> y;
    cin.ignore();
    cout << "Enter event: ";
    getline(cin, note);

    string key = to_string(d) + "-" + to_string(m) + "-" + to_string(y);
    events[key] = note;
    eventQueue.push({key, note});
    cout << "Event added!\n";
}

void showUpcomingEvents() {
    cout << "\nUpcoming Events:\n";
    if (eventQueue.empty()) {
        cout << "No events scheduled.\n";
        return;
    }
    queue<pair<string, string>> temp = eventQueue;
    while (!temp.empty()) {
        cout << temp.front().first << " => " << temp.front().second << endl;
        temp.pop();
    }
}

void printMonth(MonthNode* node, int year) {
    int startDay = getStartDay(year, node->monthNumber);
    cout << "\n\n====== " << node->monthName << " " << year << " ======\n";
    cout << "Sun Mon Tue Wed Thu Fri Sat\n";

    int day;
    for (day = 0; day < startDay; day++) cout << "    ";

    for (int date = 1; date <= node->days; date++) {
        string key = to_string(date) + "-" + to_string(node->monthNumber) + "-" + to_string(year);
        bool hasEvent = events.find(key) != events.end();

        cout << setw(3) << date << (hasEvent ? "*" : " ");

        if (++day > 6) {
            cout << endl;
            day = 0;
        }
    }
    cout << endl;
    for (int d = 1; d <= node->days; d++) {
        string key = to_string(d) + "-" + to_string(node->monthNumber) + "-" + to_string(year);
        if (events.find(key) != events.end()) {
            cout << "* " << d << ": " << events[key] << endl;
        }
    }
}

void displayCalendar(MonthNode* head, int year) {
    MonthNode* temp = head;
    while (temp) {
        printMonth(temp, year);
        temp = temp->next;
    }
}

int main() {
    int year, choice;
    MonthNode* calendar = nullptr;

    do {
        cout << "\n====== DSA Calendar Menu ======\n";
        cout << "1. Generate calendar for a year\n";
        cout << "2. Show specific month\n";
        cout << "3. Add event\n";
        cout << "4. Show upcoming events\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter year: ";
            cin >> year;
            calendar = buildCalendar(year);
            displayCalendar(calendar, year);
        } else if (choice == 2) {
            int month;
            cout << "Enter year and month (1-12): ";
            cin >> year >> month;
            calendar = buildCalendar(year);
            MonthNode* temp = calendar;
            while (temp && temp->monthNumber != month)
                temp = temp->next;
            if (temp)
                printMonth(temp, year);
        } else if (choice == 3) {
            addEvent();
        } else if (choice == 4) {
            showUpcomingEvents();
        } else if (choice != 5) {
            cout << "Invalid option!\n";
        }

    } while (choice != 5);

    cout << "Goodbye!\n";
    return 0;
}