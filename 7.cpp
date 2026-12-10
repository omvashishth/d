#include <iostream>
using namespace std;

struct Appt {
    int start, end;
    Appt* next;
};

Appt* head = NULL;
int dayStart = 9 * 60, dayEnd = 17 * 60, minDur = 30, maxDur = 90;

void printTime(int m) {
    cout << m / 60 << ":" << (m % 60 < 10 ? "0" : "") << m % 60;
}

void sortPointers() {
    Appt *sorted = NULL, *curr = head;
    while (curr) {
        Appt* nxt = curr->next;
        if (!sorted || curr->start < sorted->start) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Appt* t = sorted;
            while (t->next && t->next->start <= curr->start) t = t->next;
            curr->next = t->next;
            t->next = curr;
        }
        curr = nxt;
    }
    head = sorted;
}

void sortValues() {
    for (Appt* i = head; i; i = i->next) {
        for (Appt* j = i->next; j; j = j->next) {
            if (j->start < i->start) {
                int ts = i->start, te = i->end;
                i->start = j->start; i->end = j->end;
                j->start = ts; j->end = te;
            }
        }
    }
}

void displayAvailable() {
    sortPointers();
    int cur = dayStart;
    Appt* p = head;
    cout << "Available slots:\n";
    while (p) {
        if (p->start - cur >= minDur) {
            printTime(cur); cout << " - "; printTime(p->start); cout << "\n";
        }
        if (p->end > cur) cur = p->end;
        p = p->next;
    }
    if (dayEnd - cur >= minDur) {
        printTime(cur); cout << " - "; printTime(dayEnd); cout << "\n";
    }
}

void book() {
    int h, m, dur;
    cout << "Enter start (HH MM) and duration (mins): ";
    cin >> h >> m >> dur;
    int s = h * 60 + m, e = s + dur;
    if (dur < minDur || dur > maxDur || s < dayStart || e > dayEnd) {
        cout << "Invalid time or duration.\n";
        return;
    }
    for (Appt* p = head; p; p = p->next) {
        if (!(e <= p->start || s >= p->end)) {
            cout << "Slot already booked.\n";
            return;
        }
    }
    Appt* n = new Appt{s, e, head};
    head = n;
    cout << "Booked.\n";
}

void cancel() {
    int h, m;
    cout << "Enter start (HH MM) to cancel: ";
    cin >> h >> m;
    int s = h * 60 + m;
    if (s < dayStart || s >= dayEnd) {
        cout << "Invalid time.\n";
        return;
    }
    Appt *p = head, *prev = NULL;
    while (p) {
        if (p->start == s) {
            if (!prev) head = p->next;
            else prev->next = p->next;
            delete p;
            cout << "Cancelled.\n";
            return;
        }
        prev = p;
        p = p->next;
    }
    cout << "Appointment not found.\n";
}

void displayBooked() {
    for (Appt* p = head; p; p = p->next) {
        printTime(p->start); cout << " - "; printTime(p->end); cout << "\n";
    }
}

int main() {
    int ch;
    do {
        cout << "\n1.Available 2.Book 3.Cancel 4.Sort(Values) 5.Sort(Pointers) 6.Booked 0.Exit: ";
        cin >> ch;
        if (ch == 1) displayAvailable();
        else if (ch == 2) book();
        else if (ch == 3) cancel();
        else if (ch == 4) { sortValues(); displayBooked(); }
        else if (ch == 5) { sortPointers(); displayBooked(); }
        else if (ch == 6) displayBooked();
    } while (ch != 0);
    return 0;
}
