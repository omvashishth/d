#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

struct Appointment {
    int startMin; // minutes from 00:00
    int endMin;
    string name;
    Appointment* next;
};

void printTime(int mins) {
    int h = mins / 60;
    int m = mins % 60;
    if (h < 10) cout << "0";
    cout << h << ":";
    if (m < 10) cout << "0";
    cout << m;
}

class AppointmentSchedule {
private:
    Appointment* head;
    int dayStart;
    int dayEnd;
    int minDuration;
    int maxDuration;

public:
    AppointmentSchedule(int startH, int endH, int minDur, int maxDur)
        : head(nullptr), dayStart(startH * 60), dayEnd(endH * 60),
          minDuration(minDur), maxDuration(maxDur) {}

    ~AppointmentSchedule() {
        while (head) {
            Appointment* temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool overlaps(int s, int e) const {
        Appointment* curr = head;
        while (curr) {
            if (!(e <= curr->startMin || s >= curr->endMin)) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    void addRandomDemo() {
        // Insert a few random unsorted non-overlapping slots
        int starts[] = {14 * 60, 10 * 60, 16 * 60};
        int durs[] = {60, 30, 45};
        string names[] = {"Demo_B", "Demo_A", "Demo_C"};
        for (int i = 0; i < 3; i++) {
            int s = starts[i], e = s + durs[i];
            if (s >= dayStart && e <= dayEnd && durs[i] >= minDuration && durs[i] <= maxDuration && !overlaps(s, e)) {
                Appointment* node = new Appointment{s, e, names[i], head};
                head = node;
            }
        }
    }

    void sortByValues() {
        if (!head || !head->next) return;
        for (Appointment* i = head; i != nullptr; i = i->next) {
            for (Appointment* j = i->next; j != nullptr; j = j->next) {
                if (j->startMin < i->startMin) {
                    swap(i->startMin, j->startMin);
                    swap(i->endMin, j->endMin);
                    swap(i->name, j->name);
                }
            }
        }
        cout << "Sorted appointments by swapping values.\n";
    }

    // e) Sort using pointer manipulation (without swapping data values)
    void sortByPointers() {
        if (!head || !head->next) {
            cout << "Sorted appointments using pointer manipulation.\n";
            return;
        }
        Appointment* sorted = nullptr;
        Appointment* curr = head;
        while (curr != nullptr) {
            Appointment* nextNode = curr->next;
            if (!sorted || curr->startMin < sorted->startMin) {
                curr->next = sorted;
                sorted = curr;
            } else {
                Appointment* temp = sorted;
                while (temp->next != nullptr && temp->next->startMin <= curr->startMin) {
                    temp = temp->next;
                }
                curr->next = temp->next;
                temp->next = curr;
            }
            curr = nextNode;
        }
        head = sorted;
        cout << "Sorted appointments using pointer manipulation (no value swapping).\n";
    }

    void displaySchedule() const {
        cout << "\n--- Booked Appointments ---\n";
        if (!head) {
            cout << "No appointments booked.\n";
            return;
        }
        Appointment* curr = head;
        while (curr) {
            printTime(curr->startMin);
            cout << " - ";
            printTime(curr->endMin);
            cout << " : " << curr->name << "\n";
            curr = curr->next;
        }
    }

    void displayAvailableSlots() {
        sortByPointers();
        cout << "\n--- Available Time Slots ---\n";
        int cursor = dayStart;
        Appointment* curr = head;
        bool any = false;
        while (curr) {
            if (curr->startMin - cursor >= minDuration) {
                printTime(cursor);
                cout << " - ";
                printTime(curr->startMin);
                cout << " (" << (curr->startMin - cursor) << " mins)\n";
                any = true;
            }
            if (curr->endMin > cursor) cursor = curr->endMin;
            curr = curr->next;
        }
        if (dayEnd - cursor >= minDuration) {
            printTime(cursor);
            cout << " - ";
            printTime(dayEnd);
            cout << " (" << (dayEnd - cursor) << " mins)\n";
            any = true;
        }
        if (!any) cout << "No available slots >= " << minDuration << " mins.\n";
    }

    void bookAppointment() {
        int sh, sm, dur;
        string name;
        cout << "Enter start time (HH MM in 24hr), duration (mins), and client name: ";
        cin >> sh >> sm >> dur >> name;

        int s = sh * 60 + sm;
        int e = s + dur;

        if (dur < minDuration || dur > maxDuration) {
            cout << "Error: Duration must be between " << minDuration << " and " << maxDuration << " mins.\n";
            return;
        }
        if (s < dayStart || e > dayEnd) {
            cout << "Error: Appointment outside clinic hours.\n";
            return;
        }
        if (overlaps(s, e)) {
            cout << "Error: Slot overlaps with an existing appointment!\n";
            return;
        }

        Appointment* node = new Appointment{s, e, name, head};
        head = node;
        cout << "Appointment booked for " << name << ".\n";
    }

    void cancelAppointment() {
        int sh, sm;
        cout << "Enter start time of appointment to cancel (HH MM): ";
        cin >> sh >> sm;
        int s = sh * 60 + sm;

        if (s < dayStart || s >= dayEnd) {
            cout << "Invalid time outside schedule bounds.\n";
            return;
        }

        Appointment* curr = head;
        Appointment* prev = nullptr;
        while (curr) {
            if (curr->startMin == s) {
                if (!prev) head = curr->next;
                else prev->next = curr->next;
                cout << "Cancelled appointment for " << curr->name << ".\n";
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        cout << "No appointment found at that start time.\n";
    }
};

int main() {
    int startH, endH, minDur, maxDur;
    cout << "Enter day start hour, end hour (e.g., 9 17): ";
    cin >> startH >> endH;
    cout << "Enter min and max duration in mins (e.g., 15 90): ";
    cin >> minDur >> maxDur;

    AppointmentSchedule sched(startH, endH, minDur, maxDur);
    sched.addRandomDemo();

    int choice;
    do {
        cout << "\n--- Appointment Scheduler Menu ---\n";
        cout << "1. Display Booked Appointments\n";
        cout << "2. Display Available Time Slots\n";
        cout << "3. Book Appointment\n";
        cout << "4. Cancel Appointment\n";
        cout << "5. Sort Appointments (Value Swap)\n";
        cout << "6. Sort Appointments (Pointer Manipulation)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: sched.displaySchedule(); break;
            case 2: sched.displayAvailableSlots(); break;
            case 3: sched.bookAppointment(); break;
            case 4: sched.cancelAppointment(); break;
            case 5: sched.sortByValues(); break;
            case 6: sched.sortByPointers(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
