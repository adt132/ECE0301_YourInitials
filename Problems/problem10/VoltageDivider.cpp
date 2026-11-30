#include "VoltageDivider.hpp"

#include <stdexcept>

VoltageDivider::VoltageDivider(double v, double res[], int num_res)
    : Network(num_res + 1, num_res + 1), num_resistors(num_res)
{
    if (num_res < 1)
    {
        throw std::invalid_argument("At least one resistor is required");
    }

    VoltageSource *vs = new VoltageSource();
    set_component(0, vs);
    set_component_value(0, v);

    connect_component_terminal_a(0, 0);
    connect_component_terminal_b(0, 1);

    for (int i = 0; i < num_resistors; i++)
    {
        Resistor *r = new Resistor();
        set_component(i + 1, r);
        set_component_value(i + 1, res[i]);

        if (i < num_resistors - 1)
        {
            connect_component_terminal_a(i + 1, i + 2);
            connect_component_terminal_b(i + 1, i + 1);
        }
        else
        {
            connect_component_terminal_a(i + 1, 0);
            connect_component_terminal_b(i + 1, num_resistors);
        }
    }

    update_node_voltages();
}

void VoltageDivider::update_node_voltages()
{
    double vs = get_component_value(0);
    
    set_node_voltage(0, 0);
    set_node_voltage(1, get_source_voltage());

    double total_resistance = 0;

    for (int i = 0; i < num_resistors; i++)
    {
        total_resistance += get_resistance(i);
    }

    double current = get_source_voltage() / total_resistance;

    for (int i = 0; i < num_resistors - 1; i++)
    {
        double voltage = get_node_voltage(i + 1)
                       - current * get_resistance(i);

        set_node_voltage(i + 2, voltage);
    }
}

int VoltageDivider::get_num_resistors() const
{
    return num_resistors;
}

double VoltageDivider::get_source_voltage() const
{
    return get_component_voltage(0);
}

double VoltageDivider::get_resistance(int idx) const
{
    if (idx < 0 || idx >= num_resistors)
    {
        throw std::out_of_range("Resistor index out of range");
    }

    return get_component_value(idx + 1);
}

double VoltageDivider::get_resistor_voltage(int idx) const
{
    if (idx < 0 || idx >= num_resistors)
    {
        throw std::out_of_range("Resistor index out of range");
    }

    return get_component_voltage(idx + 1);
}

double VoltageDivider::get_loop_current() const
{
    return get_component_current(1);
}

void VoltageDivider::set_source_voltage(double v)
{
    set_component_value(0, v);
    update_node_voltages();
}

void VoltageDivider::set_resistance(int idx, double r)
{
    if (idx < 0 || idx >= num_resistors)
    {
        throw std::out_of_range("Resistor index out of range");
    }

    set_component_value(idx + 1, r);
    update_node_voltages();
}