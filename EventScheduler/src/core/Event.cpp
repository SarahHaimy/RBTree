#include "include/core/Event.h"

// Default constructor
Event::Event()
    : timestamp(0), id(0), description("")
{
}

// Parameterized constructor
Event::Event(long long ts, int id, const std::string &desc)
    : timestamp(ts), id(id), description(desc)
{
}

// Ordering: first by time, then by id
bool Event::operator<(const Event &other) const
{
    if (timestamp != other.timestamp)
        return timestamp < other.timestamp;

    return id < other.id;
}

// Equality: same event identity
bool Event::operator==(const Event &other) const
{
    return timestamp == other.timestamp && id == other.id;
}