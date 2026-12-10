#include <iostream>
#include <cstdlib>
using namespace std;

struct Seat {
    int no;
    int booked;
    Seat *prev, *next;
};

Seat* head[8];

void initSeats() {
    for (int r = 0; r < 8; r++) {
        head[r] = NULL;
        Seat* tail = NULL;
        for (int s = 1; s <= 8; s++) {
            Seat* n = new Seat{s, rand() % 4 == 0, NULL, NULL};
            if (!head[r]) {
                head[r] = tail = n;
                n->next = n->prev = n;
            } else {
                n->prev = tail;
                n->next = head[r];
                tail->next = n;
                head[r]->prev = n;
                tail = n;
            }
        }
    }
}

void display() {
    for (int r = 0; r < 8; r++) {
        cout << "Row " << r + 1 << ": ";
        Seat* p = head[r];
        do {
            cout << p->no << (p->booked ? "[X] " : "[O] ");
            p = p->next;
        } while (p != head[r]);
        cout << "\n";
    }
}

Seat* getSeat(int r, int s) {
    if (r < 1 || r > 8 || s < 1 || s > 8) return NULL;
    Seat* p = head[r - 1];
    do {
        if (p->no == s) return p;
        p = p->next;
    } while (p != head[r - 1]);
    return NULL;
}

void book() {
    int count, r, s;
    cout << "How many seats to book: ";
    cin >> count;
    for (int i = 0; i < count; i++) {
        cout << "Enter row (1-8) and seat (1-8): ";
        cin >> r >> s;
        Seat* p = getSeat(r, s);
        if (!p) cout << "Invalid seat.\n";
        else if (p->booked) cout << "Already booked.\n";
        else { p->booked = 1; cout << "Booked.\n"; }
    }
}

void cancel() {
    int r, s;
    cout << "Enter row (1-8) and seat (1-8) to cancel: ";
    cin >> r >> s;
    Seat* p = getSeat(r, s);
    if (!p) cout << "Invalid seat.\n";
    else if (!p->booked) cout << "Not booked.\n";
    else { p->booked = 0; cout << "Cancelled.\n"; }
}

int main() {
    initSeats();
    int ch;
    do {
        cout << "\n1.Display 2.Book 3.Cancel 0.Exit: ";
        cin >> ch;
        if (ch == 1) display();
        else if (ch == 2) book();
        else if (ch == 3) cancel();
    } while (ch != 0);
    return 0;
}
