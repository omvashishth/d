#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int ROWS = 8;
const int SEATS = 8;

struct SeatNode {
    int seatNo;
    bool booked;
    SeatNode* prev;
    SeatNode* next;
};

class GalaxyMultiplex {
private:
    SeatNode* heads[ROWS];

public:
    GalaxyMultiplex() {
        srand(static_cast<unsigned int>(time(0)));
        for (int r = 0; r < ROWS; r++) {
            heads[r] = nullptr;
            SeatNode* tail = nullptr;
            for (int s = 1; s <= SEATS; s++) {
                SeatNode* node = new SeatNode{s, (rand() % 4 == 0), nullptr, nullptr};
                if (!heads[r]) {
                    heads[r] = node;
                    node->next = node;
                    node->prev = node;
                    tail = node;
                } else {
                    node->prev = tail;
                    node->next = heads[r];
                    tail->next = node;
                    heads[r]->prev = node;
                    tail = node;
                }
            }
        }
    }

    ~GalaxyMultiplex() {
        for (int r = 0; r < ROWS; r++) {
            if (!heads[r]) continue;
            SeatNode* curr = heads[r];
            for (int s = 0; s < SEATS; s++) {
                SeatNode* nxt = curr->next;
                delete curr;
                curr = nxt;
            }
        }
    }

    void displayAvailableSeats() const {
        cout << "\n--- Galaxy Multiplex Seat Map (O = Available, X = Booked) ---\n";
        for (int r = 0; r < ROWS; r++) {
            cout << "Row " << (r + 1) << ": ";
            SeatNode* curr = heads[r];
            do {
                cout << "[" << curr->seatNo << ":" << (curr->booked ? "X" : "O") << "] ";
                curr = curr->next;
            } while (curr != heads[r]);
            cout << "\n";
        }
    }

    SeatNode* findSeat(int row, int seat) const {
        if (row < 1 || row > ROWS || seat < 1 || seat > SEATS) return nullptr;
        SeatNode* curr = heads[row - 1];
        do {
            if (curr->seatNo == seat) return curr;
            curr = curr->next;
        } while (curr != heads[row - 1]);
        return nullptr;
    }

    void bookSeats() {
        int count;
        cout << "How many seats do you want to book? ";
        cin >> count;
        for (int i = 0; i < count; i++) {
            int r, s;
            cout << "Enter Row (1-8) and Seat (1-8) for ticket " << (i + 1) << ": ";
            cin >> r >> s;
            SeatNode* target = findSeat(r, s);
            if (!target) {
                cout << "Invalid row or seat number.\n";
            } else if (target->booked) {
                cout << "Seat (" << r << ", " << s << ") is already booked!\n";
            } else {
                target->booked = true;
                cout << "Seat (" << r << ", " << s << ") booked successfully.\n";
            }
        }
    }

    void cancelBooking() {
        int r, s;
        cout << "Enter Row (1-8) and Seat (1-8) to cancel: ";
        cin >> r >> s;
        SeatNode* target = findSeat(r, s);
        if (!target) {
            cout << "Invalid row or seat number.\n";
        } else if (!target->booked) {
            cout << "Seat (" << r << ", " << s << ") is not booked.\n";
        } else {
            target->booked = false;
            cout << "Booking for Seat (" << r << ", " << s << ") cancelled.\n";
        }
    }
};

int main() {
    GalaxyMultiplex multiplex;
    int choice;

    do {
        cout << "\n--- Galaxy Multiplex Menu ---\n";
        cout << "1. Display Available Seats\n";
        cout << "2. Book Seat(s)\n";
        cout << "3. Cancel Booking\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                multiplex.displayAvailableSeats();
                break;
            case 2:
                multiplex.bookSeats();
                break;
            case 3:
                multiplex.cancelBooking();
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
