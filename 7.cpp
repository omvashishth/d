#include <iostream>
using namespace std;

struct Appt {
    int start, end;
    Appt* next;
};

Appt* head = NULL;
int dayStart, dayEnd, minDur, maxDur;

Appt* newAppt(int s, int e) {
    Appt* n = new Appt;
    n->start = s;
    n->end = e;
    n->next = head;
    return n;
}

bool overlaps(int s, int e) {
    for (Appt* p = head; p != NULL; p = p->next) {
        if (!(e <= p->start || s >= p->end)) return true;
    }
    return false;
}

void sortValues() {
    for (Appt* i = head; i != NULL; i = i->next) {
        for (Appt* j = i->next; j != NULL; j = j->next) {
            if (j->start < i->start) {
                int ts = i->start;
                int te = i->end;
                i->start = j->start;
                i->end = j->end;
                j->start = ts;
                j->end = te;
            }
        }
    }
}

void sortPointers() {
    Appt* sorted = NULL;
    Appt* curr = head;
    while (curr != NULL) {
        Appt* nxt = curr->next;
        if (sorted == NULL || curr->start < sorted->start) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Appt* t = sorted;
            while (t->next != NULL && t->next->start <= curr->start) {
                t = t->next;
            }
            curr->next = t->next;
            t->next = curr;
        }
        curr = nxt;
    }
    head = sorted;
}

void showAvailable() {
    int s[50], e[50], cnt = 0;
    for (Appt* p = head; p != NULL; p = p->next) {
        s[cnt] = p->start;
        e[cnt] = p->end;
        cnt++;
    }
    for (int i = 0; i < cnt - 1; i++) {
        for (int j = i + 1; j < cnt; j++) {
            if (s[j] < s[i]) {
                int ts = s[i]; s[i] = s[j]; s[j] = ts;
                int te = e[i]; e[i] = e[j]; e[j] = te;
            }
        }
    }
    int cur = dayStart;
    cout << "Available slots:\n";
    for (int i = 0; i < cnt; i++) {
        if (s[i] - cur >= minDur) cout << cur << " - " << s[i] << "\n";
        if (e[i] > cur) cur = e[i];
    }
    if (dayEnd - cur >= minDur) cout << cur << " - " << dayEnd << "\n";
}

void showBooked() {
    for (Appt* p = head; p != NULL; p = p->next) {
        cout << p->start << " - " << p->end << "\n";
    }
}

void book() {
    int s, dur;
    cout << "Enter start hour and duration: ";
    cin >> s >> dur;
    int e = s + dur;
    if (dur < minDur || dur > maxDur || s < dayStart || e > dayEnd || overlaps(s, e)) {
        cout << "Invalid or unavailable slot\n";
        return;
    }
    head = newAppt(s, e);
    cout << "Booked\n";
}

void cancel() {
    int s;
    cout << "Enter start hour to cancel: ";
    cin >> s;
    if (s < dayStart || s >= dayEnd) {
        cout << "Invalid time\n";
        return;
    }
    Appt* p = head;
    Appt* prev = NULL;
    while (p != NULL) {
        if (p->start == s) {
            if (prev == NULL) head = p->next;
            else prev->next = p->next;
            delete p;
            cout << "Cancelled\n";
            return;
        }
        prev = p;
        p = p->next;
    }
    cout << "Not found\n";
}

int main() {
    cout << "Enter day start, day end, min dur, max dur (hours, e.g. 9 17 1 2): ";
    cin >> dayStart >> dayEnd >> minDur >> maxDur;

    int demo[] = {14, 10, 15};
    for (int i = 0; i < 3; i++) {
        if (demo[i] >= dayStart && demo[i] + 1 <= dayEnd && !overlaps(demo[i], demo[i] + 1)) {
            head = newAppt(demo[i], demo[i] + 1);
        }
    }

    int ch;
    do {
        cout << "\n1.Available 2.Book 3.Cancel 4.Sort(Values) 5.Sort(Pointers) 6.Booked 0.Exit: ";
        cin >> ch;
        if (ch == 1) showAvailable();
        else if (ch == 2) book();
        else if (ch == 3) cancel();
        else if (ch == 4) { sortValues(); showBooked(); }
        else if (ch == 5) { sortPointers(); showBooked(); }
        else if (ch == 6) showBooked();
    } while (ch != 0);
    return 0;
}
