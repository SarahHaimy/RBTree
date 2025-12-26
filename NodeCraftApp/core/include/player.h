#include <string>
#include <PuzzleTypes.h>
using namespace std;
class player
{
    private:
    string name;
    int id;
    inline static int next_id = 1;
    int score;

public:
    player(string name)
    {
        this->name=name;
        this->id=next_id++;
        this->score=0;
    };


int getId() const
{
    return id;
}

string getName() const
{
    return name;
}

int getScore() const
{
    return score;
}

void addScore(Difficulty difficulty)
{
    switch (difficulty)
    {
        case Difficulty::Easy:
        {
            score++;
        }
        case Difficulty::Medium:
        {
            score=score+2;
        }
        case Difficulty::Hard:
        {
            score=score+3;
        }
    }
}



};