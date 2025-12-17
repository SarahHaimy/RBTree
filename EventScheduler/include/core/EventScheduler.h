#include "core/Event.h"
#include "RBTree/RBTree.h"

class EventScheduler
{
private:
    RBTree<Event> eventTree;

public:
    // Add a new event
    void scheduleEvent(const Event &event);

    // Remove an event (by full key)
    void cancelEvent(const Event &event);

    // Get the next event to execute (earliest time)
    Event getNextEvent() const;

    // Process and remove the next event
    void processNextEvent();

    // Check if scheduler is empty
    bool isEmpty() const;

    // Number of scheduled events
    int size() const;
};