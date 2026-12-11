#include "Fox.hpp"

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

Fox::Fox()
{
  // TODO
  energy = 7 * MOVE_ENERGY;
  direction_index = 0;
}

Fox::Fox(int e)
{
  // TODO
  energy = e;
  direction_index = 0;
}

AgentType Fox::get_type() const
{
  // TODO
  return FOX;
}

int Fox::get_energy() const
{
  // TODO
  return energy;
}

void Fox::energize(int e)
{
  // TODO
  energy += e;
}

Direction Fox::action() const
{
  // TODO
  if (direction_index == 0 || direction_index == 1 || direction_index == 2)
      return UP;
  else
       return LEFT;
}

Direction Fox::next_action()
{
  // TODO
  direction_index = (direction_index + 1) % MOVES;
  return action();
}

bool Fox::can_act() const
{
  // TODO
  return energy > 0;
}

bool Fox::act()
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