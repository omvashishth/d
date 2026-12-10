#include <iostream>
using namespace std;

const int DAY_START = 9;
const int DAY_END = 17;
const int MIN_DUR = 1;
const int MAX_DUR = 3;

struct Slot {
    int start;
    int end;
    Slot* next;
};

Slot* head = NULL;

void addSlot(int s, int e) {
    Slot* n = new Slot;
    n->start = s;
    n->end = e;
    n->next = NULL;
    if (head == NULL) {
        head = n;
        return;
    }
    Slot* t = head;
    while (t->next != NULL) t = t->next;
    t->next = n;
}

void displayBooked() {
    cout << "\nBooked Appointments:\n";
    if (head == NULL) {
        cout << "None\n";
        return;
    }
    for (Slot* t = head; t != NULL; t = t->next) {
        cout << t->start << ":00 - " << t->end << ":00\n";
    }
}

void displayAvailable() {
    int s[50], e[50], n = 0;
    for (Slot* t = head; t != NULL; t = t->next) {
        s[n] = t->start;
        e[n] = t->end;
        n++;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (s[j] > s[j + 1]) {
                int ts = s[j]; s[j] = s[j + 1]; s[j + 1] = ts;
                int te = e[j]; e[j] = e[j + 1]; e[j + 1] = te;
            }
        }
    }
    cout << "\nAvailable Slots:\n";
    int cur = DAY_START;
    for (int i = 0; i < n; i++) {
        if (s[i] - cur >= MIN_DUR) cout << cur << ":00 - " << s[i] << ":00\n";
        if (e[i] > cur) cur = e[i];
    }
    if (DAY_END - cur >= MIN_DUR) cout << cur << ":00 - " << DAY_END << ":00\n";
}

void book() {
    int s, e;
    cout << "Enter start and end hour (" << DAY_START << " to " << DAY_END << "): ";
    cin >> s >> e;
    if (s < DAY_START || e > DAY_END || e - s < MIN_DUR || e - s > MAX_DUR) {
        cout << "Invalid time or duration (" << MIN_DUR << "-" << MAX_DUR << " hrs)!\n";
        return;
    }
    for (Slot* t = head; t != NULL; t = t->next) {
        if (!(e <= t->start || s >= t->end)) {
            cout << "Slot already booked / overlaps!\n";
            return;
        }
    }
    addSlot(s, e);
    cout << "Appointment booked.\n";
}

void cancel() {
    int s, e;
    cout << "Enter start and end hour to cancel: ";
    cin >> s >> e;
    if (s < DAY_START || e > DAY_END || e - s < MIN_DUR || e - s > MAX_DUR) {
        cout << "Invalid time or duration!\n";
        return;
    }
    Slot* cur = head;
    Slot* prev = NULL;
    while (cur != NULL) {
        if (cur->start == s && cur->end == e) {
            if (prev == NULL) head = cur->next;
            else prev->next = cur->next;
            delete cur;
            cout << "Appointment cancelled.\n";
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    cout << "Appointment not found!\n";
}

void sortData() {
    for (Slot* i = head; i != NULL; i = i->next) {
        for (Slot* j = i->next; j != NULL; j = j->next) {
            if (i->start > j->start) {
                int ts = i->start; i->start = j->start; j->start = ts;
                int te = i->end; i->end = j->end; j->end = te;
            }
        }
    }
    cout << "Sorted by swapping data.\n";
    displayBooked();
}

void sortPointers() {
    Slot* sorted = NULL;
    Slot* cur = head;
    while (cur != NULL) {
        Slot* nxt = cur->next;
        if (sorted == NULL || cur->start < sorted->start) {
            cur->next = sorted;
            sorted = cur;
        } else {
            Slot* t = sorted;
            while (t->next != NULL && t->next->start <= cur->start) t = t->next;
            cur->next = t->next;
            t->next = cur;
        }
        cur = nxt;
    }
    head = sorted;
    cout << "Sorted using pointer manipulation.\n";
    displayBooked();
}

int main() {
    addSlot(14, 15);
    addSlot(11, 12);
    cout << "Day: " << DAY_START << ":00 to " << DAY_END << ":00 (Duration " << MIN_DUR << "-" << MAX_DUR << " hrs)\n";
    displayBooked();

    int ch;
    do {
        cout << "\n1.Available  2.Book  3.Cancel  4.Sort(Data)  5.Sort(Pointers)  6.Booked  7.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) displayAvailable();
        else if (ch == 2) book();
        else if (ch == 3) cancel();
        else if (ch == 4) sortData();
        else if (ch == 5) sortPointers();
        else if (ch == 6) displayBooked();
    } while (ch != 7);
    return 0;
}

// A2 Q2 (Unit II - Linked List): Single-day appointment scheduler using linked list (start/end time, min/max duration): available slots, book, cancel, sort by data, sort by pointer manipulation.
