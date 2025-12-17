#include <string>
using namespace std;

class Event
{
public:
    long long timestamp; // execution time
    int id;              // unique identifier
    string description;  // event info

    // Constructors
    Event();
    Event(long long ts, int id, const std::string &desc);

    // Comparison operators (for RBTree)
    bool operator<(const Event &other) const;
    bool operator==(const Event &other) const;
};