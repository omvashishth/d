#include <iostream>
using namespace std;

struct Appt {
    int start, end;
    Appt* next;
};

struct Schedule {
    Appt* head;
    int dayStart, dayEnd, minDur, maxDur;

    void printTime(int m) const {
        cout << m / 60 << ":" << (m % 60 < 10 ? "0" : "") << m % 60;
    }

    bool overlaps(int s, int e) const {
        for (Appt* p = head; p; p = p->next) {
            if (!(e <= p->start || s >= p->end)) return true;
        }
        return false;
    }

    void init(int sh, int eh, int mn, int mx) {
        head = NULL;
        dayStart = sh * 60;
        dayEnd = eh * 60;
        minDur = mn;
        maxDur = mx;
        int s[] = {14 * 60, 10 * 60, 15 * 60};
        int d[] = {60, 30, 45};
        for (int i = 0; i < 3; i++) {
            int st = s[i], en = st + d[i];
            if (st >= dayStart && en <= dayEnd && d[i] >= minDur && d[i] <= maxDur && !overlaps(st, en)) {
                head = new Appt{st, en, head};
            }
        }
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

    void displayAvailable() const {
        int s[50], e[50], cnt = 0;
        for (Appt* p = head; p && cnt < 50; p = p->next) {
            s[cnt] = p->start;
            e[cnt] = p->end;
            cnt++;
        }
        for (int i = 0; i < cnt - 1; i++) {
            for (int j = i + 1; j < cnt; j++) {
                if (s[j] < s[i]) {
                    int ts = s[i], te = e[i];
                    s[i] = s[j]; e[i] = e[j];
                    s[j] = ts; e[j] = te;
                }
            }
        }
        int cur = dayStart;
        cout << "Available slots:\n";
        for (int i = 0; i < cnt; i++) {
            if (s[i] - cur >= minDur) {
                printTime(cur); cout << " - "; printTime(s[i]); cout << "\n";
            }
            if (e[i] > cur) cur = e[i];
        }
        if (dayEnd - cur >= minDur) {
            printTime(cur); cout << " - "; printTime(dayEnd); cout << "\n";
        }
    }

    void displayBooked() const {
        for (Appt* p = head; p; p = p->next) {
            printTime(p->start); cout << " - "; printTime(p->end); cout << "\n";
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
        if (overlaps(s, e)) {
            cout << "Slot already booked.\n";
            return;
        }
        head = new Appt{s, e, head};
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

    void freeAll() {
        while (head) {
            Appt* t = head;
            head = head->next;
            delete t;
        }
    }
};

int main() {
    int sh, eh, mn, mx, ch;
    cout << "Enter start hour, end hour, min duration, max duration: ";
    cin >> sh >> eh >> mn >> mx;
    Schedule sc;
    sc.init(sh, eh, mn, mx);
    do {
        cout << "\n1.Available 2.Book 3.Cancel 4.Sort(Values) 5.Sort(Pointers) 6.Booked 0.Exit: ";
        cin >> ch;
        if (ch == 1) sc.displayAvailable();
        else if (ch == 2) sc.book();
        else if (ch == 3) sc.cancel();
        else if (ch == 4) { sc.sortValues(); sc.displayBooked(); }
        else if (ch == 5) { sc.sortPointers(); sc.displayBooked(); }
        else if (ch == 6) sc.displayBooked();
    } while (ch != 0);
    sc.freeAll();
    return 0;
}
