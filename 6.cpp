#include <iostream>
using namespace std;

struct Seat {
    int no;
    int booked;
    Seat* prev;
    Seat* next;
};

Seat* head[8];

void create() {
    for (int r = 0; r < 8; r++) {
        head[r] = NULL;
        Seat* tail = NULL;
        for (int s = 1; s <= 8; s++) {
            Seat* n = new Seat;
            n->no = s;
            n->booked = ((r * 3 + s * 5) % 4 == 0) ? 1 : 0;
            if (head[r] == NULL) {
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
    cout << "\nAvailable Seats:\n";
    for (int r = 0; r < 8; r++) {
        cout << "Row " << r + 1 << ": ";
        Seat* t = head[r];
        for (int s = 1; s <= 8; s++) {
            if (t->booked == 0) cout << t->no << " ";
            t = t->next;
        }
        cout << endl;
    }
}

void book() {
    int k, r, s;
    cout << "How many seats to book? ";
    cin >> k;
    for (int i = 0; i < k; i++) {
        cout << "Enter row (1-8) and seat (1-8): ";
        cin >> r >> s;
        if (r < 1 || r > 8 || s < 1 || s > 8) {
            cout << "Invalid!\n";
            continue;
        }
        Seat* t = head[r - 1];
        for (int j = 1; j < s; j++) t = t->next;
        if (t->booked) cout << "Already booked!\n";
        else {
            t->booked = 1;
            cout << "Booked Row " << r << " Seat " << s << endl;
        }
    }
}

void cancel() {
    int r, s;
    cout << "Enter row (1-8) and seat (1-8) to cancel: ";
    cin >> r >> s;
    if (r < 1 || r > 8 || s < 1 || s > 8) {
        cout << "Invalid!\n";
        return;
    }
    Seat* t = head[r - 1];
    for (int j = 1; j < s; j++) t = t->next;
    if (!t->booked) cout << "Seat is not booked!\n";
    else {
        t->booked = 0;
        cout << "Cancelled Row " << r << " Seat " << s << endl;
    }
}

int main() {
    create();
    int ch;
    do {
        cout << "\n1.Display Available  2.Book  3.Cancel  4.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) display();
        else if (ch == 2) book();
        else if (ch == 3) cancel();
    } while (ch != 4);
    return 0;
}

// A2 Q1 (Unit II - Linked List): Galaxy Multiplex ticket reservation (8 rows x 8 seats, doubly circular linked list per row, array of head pointers): display, book, cancel.
