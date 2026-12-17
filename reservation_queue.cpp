#include "reservation_queue.h"

void ReservationQueue::enqueue(const std::string& reservation) {
    requests.push(reservation);
}

std::string ReservationQueue::next() {
    if (requests.empty()) return "No reservations";
    std::string reservation = requests.front();
    requests.pop();
    return reservation;
}

bool ReservationQueue::empty() const {
    return requests.empty();
}
