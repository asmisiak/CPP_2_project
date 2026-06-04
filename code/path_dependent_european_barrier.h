#ifndef PATH_DEPENDENT_EUROPEAN_BARRIER_H
#define PATH_DEPENDENT_EUROPEAN_BARRIER_H

#include "path_dependent.h"
#include "payoff_bridge.h"

// this class inherits after PathDependent class
class PathDependentEuropeanBarrier : public PathDependent
{
public:
    // constructor takes three arguments
    PathDependentEuropeanBarrier(const MJArray &look_at_times_,
                       double delivery_time_,
                       const PayOffBridge &the_payoff_,
                       double lower_barrier);

    virtual unsigned long max_number_of_cash_flows() const;
    virtual MJArray possible_cash_flow_times() const;
    virtual unsigned long cash_flows(const MJArray &spot_values,
                                     std::vector<CashFlow> &generated_flows) const;
    virtual ~PathDependentEuropeanBarrier() {}
    virtual PathDependent *clone() const;

private:
    double delivery_time;
    PayOffBridge the_payoff;
    unsigned long number_of_times;
    double lower_barrier;
};

#endif
