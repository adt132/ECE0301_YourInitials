#include "PracticalVsCircuit.hpp"

#include <vector>
#include <cmath>

PracticalVsCircuit::PracticalVsCircuit(double vs, double rs, double rl)
    : VoltageDivider(vs, std::vector<double>{rs, rl}.data(), 2)
{
}

double PracticalVsCircuit::get_source_voltage() const
{
    return VoltageDivider::get_source_voltage() - get_resistor_voltage(0);
}

void PracticalVsCircuit::set_load(double rl)
{
    set_resistance(1, rl);
}

double PracticalVsCircuit::get_load_power() const
{
    double voltage = get_resistor_voltage(1);
    double resistance = get_resistance(1);

    return voltage * voltage / resistance;
}

bool PracticalVsCircuit::maximum_power_transfer(double rl)
{
    set_load(rl);

    double ideal_voltage = VoltageDivider::get_source_voltage();
    double source_resistance = get_resistance(0);
    double maximum_power = ideal_voltage * ideal_voltage / (4 * source_resistance);

    return std::abs(get_load_power() - maximum_power) <= 1e-9;
}