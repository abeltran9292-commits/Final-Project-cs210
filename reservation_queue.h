#ifndef RESERVATION_QUEUE_H
#define RESERVATION_QUEUE_H

#include <queue>
#include <string>

class ReservationQueue {
    std::queue<std::string> requests;

public:
    void enqueue(const std::string& reservation);
    std::string next();
    bool empty() const;
};

#endif
