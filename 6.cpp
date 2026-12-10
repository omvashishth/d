#include <iostream>
using namespace std;

struct Seat {
    int no, booked;
    Seat *prev, *next;
};

Seat* head[8];

void init() {
    int seed = 5;
    for (int r = 0; r < 8; r++) {
        head[r] = NULL;
        Seat* tail = NULL;
        for (int s = 1; s <= 8; s++) {
            seed = (seed * 17 + 13) % 100;
            Seat* n = new Seat{s, (seed % 4 == 0), NULL, NULL};
            if (!head[r]) {
                head[r] = tail = n;
                n->next = n->prev = n;
            } else {
                n->prev = tail; n->next = head[r];
                tail->next = n; head[r]->prev = n;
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

Seat* findSeat(int r, int s) {
    if (r < 1 || r > 8 || s < 1 || s > 8) return NULL;
    Seat* p = head[r - 1];
    do {
        if (p->no == s) return p;
        p = p->next;
    } while (p != head[r - 1]);
    return NULL;
}

int main() {
    init();
    int ch, cnt, r, s;
    do {
        cout << "\n1.Display 2.Book 3.Cancel 0.Exit: ";
        cin >> ch;
        if (ch == 1) display();
        else if (ch == 2) {
            cout << "How many seats: "; cin >> cnt;
            for (int i = 0; i < cnt; i++) {
                cin >> r >> s;
                Seat* p = findSeat(r, s);
                if (p && !p->booked) { p->booked = 1; cout << "Booked\n"; }
                else cout << "Unavailable\n";
            }
        } else if (ch == 3) {
            cin >> r >> s;
            Seat* p = findSeat(r, s);
            if (p && p->booked) { p->booked = 0; cout << "Cancelled\n"; }
            else cout << "Not booked\n";
        }
    } while (ch != 0);
    return 0;
}
