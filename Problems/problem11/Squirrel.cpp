#include "Squirrel.hpp"

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

Squirrel::Squirrel()
{
  // TODO
  energy = 4 * MOVE_ENERGY;
  direction_index = 0;

}

Squirrel::Squirrel(int e)
{
  // TODO
  energy = e;
  direction_index = 0;
}

AgentType Squirrel::get_type() const
{
  // TODO
  return SQUL;
}

int Squirrel::get_energy() const
{
  // TODO
  return energy;
}

void Squirrel::energize(int e)
{
  // TODO
  energy += e;
}

Direction Squirrel::action() const
{
  // TODO
  if (direction_index == 0)
        return UP;
    else
        return LEFT;
}

Direction Squirrel::next_action()
{
  // TODO
  direction_index = (direction_index + 1) % MOVES;
  return action();
}

bool Squirrel::can_act() const
{
  // TODO
  return energy > 0;
}

bool Squirrel::act()
{
  // TODO
  if (can_act())
    {
        if (energy >= MOVE_ENERGY)
            energy -= MOVE_ENERGY;
        else
            energy = 0;

        next_action();
        return true;
    }

    return false;
}