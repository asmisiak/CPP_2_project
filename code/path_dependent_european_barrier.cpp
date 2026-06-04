#include "path_dependent_european_barrier.h"

PathDependentEuropeanBarrier::PathDependentEuropeanBarrier(const MJArray &look_at_times_,
                                       double delivery_time_,
                                       const PayOffBridge &the_payoff_,
                                       double lower_barrier)
    : PathDependent(look_at_times_),
      delivery_time(delivery_time_),
      the_payoff(the_payoff_),
      number_of_times(look_at_times_.size()),
      lower_barrier(lower_barrier)
{
}

// definitions of methods
unsigned long PathDependentEuropeanBarrier::max_number_of_cash_flows() const
{
    return 1UL; // 1UL stands for 'one unsigned long'
}

MJArray PathDependentEuropeanBarrier::possible_cash_flow_times() const
{
    MJArray tmp(1UL);
    tmp[0] = delivery_time;
    return tmp;
}


// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ! this method is (partially) responsible for determining payments of the option!!
// is uses the object of the PayOffCall subclass (thePayOff), which previously took
// as argument the final price of underlying. Since we are pricing arithmetic asian call,
// this time it takes mean spot price of underlying.
unsigned long PathDependentEuropeanBarrier::cash_flows(const MJArray &spot_values,
                                             std::vector<CashFlow> &generated_flows) const
{
    //double lower_barrier=95;
    double last = spot_values[spot_values.size() - 1];

    generated_flows[0].time_index = 0UL;
    generated_flows[0].amount = the_payoff(last);

    if (spot_values.min() <= lower_barrier)
    {
        generated_flows[0].amount = 0.0; // option is knocked out
    }

    return 1UL;
}

// standard method for cloning (making a copy of this object)
PathDependent *PathDependentEuropeanBarrier::clone() const
{
    return new PathDependentEuropeanBarrier(*this);
}
