#include "CurrentDivider.hpp"

#include <stdexcept>

CurrentDivider::CurrentDivider(double c, double res[], int num_res)
    : Network(2, num_res + 1), num_resistors(num_res)
{
    if (num_res < 1)
    {
        throw std::invalid_argument("At least one resistor is required");
    }

    CurrentSource *cs = new CurrentSource();
    set_component(0, cs);
    set_component_value(0, c);

    connect_component_terminal_a(0, 0);
    connect_component_terminal_b(0, 1);

    for (int i = 0; i < num_resistors; i++)
    {
        Resistor *r = new Resistor();
        set_component(i + 1, r);
        set_component_value(i + 1, res[i]);

        connect_component_terminal_a(i + 1, 0);
        connect_component_terminal_b(i + 1, 1);
    }

    update_node_voltages();
}

void CurrentDivider::update_node_voltages()
{
    double conductance = 0;
    bool zero_resistance = false;

    for (int i = 0; i < num_resistors; i++)
    {
        if (get_resistance(i) == 0)
        {
            zero_resistance = true;
        }
        else
        {
            conductance += 1.0 / get_resistance(i);
        }
    }

    set_node_voltage(0, 0);

    if (zero_resistance)
    {
        set_node_voltage(1, 0);
    }
    else
    {
        set_node_voltage(1, get_source_current() / conductance);
    }
}

int CurrentDivider::get_num_resistors() const
{
    return num_resistors;
}

double CurrentDivider::get_source_current() const
{
    return get_component_current(0);
}

double CurrentDivider::get_resistance(int idx) const
{
    if (idx < 0 || idx >= num_resistors)
    {
        throw std::out_of_range("Resistor index out of range");
    }

    return get_component_value(idx + 1);
}

double CurrentDivider::get_resistor_voltage() const
{
    return get_component_voltage(1);
}

double CurrentDivider::get_resistor_current(int idx) const
{
    if (idx < 0 || idx >= num_resistors)
    {
        throw std::out_of_range("Resistor index out of range");
    }

    return get_component_current(idx + 1);
}

void CurrentDivider::set_source_current(double c)
{
    set_component_value(0, c);
    update_node_voltages();
}

void CurrentDivider::set_resistance(int idx, double r)
{
    if (idx < 0 || idx >= num_resistors)
    {
        throw std::out_of_range("Resistor index out of range");
    }

    set_component_value(idx + 1, r);
    update_node_voltages();
}