#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

Acorn::Acorn()
{
    // TODO
    energy = PHOTO_ENERGY;
    direction_index = 0;
}

Acorn::Acorn(int e)
{
    // TODO
    energy = e;
    direction_index = 0;
}

AgentType Acorn::get_type() const
{
    // TODO
    return ACORN;
}

int Acorn::get_energy() const
{
    // TODO
    return energy;
}

void Acorn::energize(int e)
{
    // TODO
    energy += PHOTO_ENERGY + e;
}

Direction Acorn::action() const
{
    // TODO
    if (direction_index == 0)
        return LEFT;
    else if (direction_index == 1)
        return UP;
    else if (direction_index == 2)
        return RIGHT;
    else
        return DOWN;

}

Direction Acorn::next_action()
{
    // TODO
    direction_index = (direction_index + 1) % MOVES;
    return action();
}

bool Acorn::can_act() const
{
    // TODO
    return energy >= GROW_ENERGY;
}

bool Acorn::act()
{
    // TODO
    if (can_act())
    {
        energy -= GROW_ENERGY;
        next_action();
        return true;
    }

    return false;
}