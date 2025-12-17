#include "core/EventScheduler.h"
#include <iostream>
#include <stdexcept>
using namespace std;

// Insert event into RBTree
void EventScheduler::scheduleEvent(const Event &event)
{
    eventTree.insert(event);
}

// Remove event from RBTree
void EventScheduler::cancelEvent(const Event &event)
{
    eventTree.erase(event);
}

// Return earliest scheduled event
Event EventScheduler::getNextEvent() const
{
    if (eventTree.size() == 0)
        throw runtime_error("No events scheduled");

    // RBTree must return the minimum (leftmost) element
    return eventTree.minimum()->data;
}

// Process and remove earliest event
void EventScheduler::processNextEvent()
{
    Event next = getNextEvent();

    // Simulate execution
    cout << "Processing event ["
         << next.timestamp << "] "
         << next.description << std::endl;

    // Remove from scheduler
    eventTree.erase(next);
}

// True if no events
bool EventScheduler::isEmpty() const
{
    return eventTree.size() == 0;
}

// Number of events
int EventScheduler::size() const
{
    return eventTree.size();
}