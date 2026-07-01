#pragma once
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
    player ()
    {
        name = "";
        score = 0;
        id = next_id++;
    }
    player(string name, int score){
        this->name = name;
        this->score=score;
        this->id=next_id++;
    }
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
            break;
        }
        case Difficulty::Medium:
        {
            score=score+2;
            break;
        }
        case Difficulty::Hard:
        {
            score=score+3;
            break;
        }
    }
}

bool operator<(const player& other) const
{
    if (score != other.score)
        return score < other.score;
    if (id != other.id)
        return id < other.id;
    return name < other.name;
}

};
