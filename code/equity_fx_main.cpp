#include <iostream>
#include "park_miller.h"
#include "statistics_mc.h"
#include "path_dependent_european_barrier.h"
#include "exotic_bs_engine.h"

using namespace std;

int main()
{
    // We first declare variables and ask the user to provide them.
    double expiry;
    double strike_otm;
    double strike_itm;
    double strike_atm;
    double spot;
    double vol;
    double r;
    double d;
    double lower_barrier;
    unsigned long int number_of_paths;
    unsigned long int number_of_dates;

    short unsigned decision = 2;
    while (decision > 1)
    {
        cout << "Do you want to take default parameters (0) or provide your own (1)?\n";
        cin >> decision;
    }

    if (decision == 0)
    {
        expiry = 0.5;
        strike_otm = 130;
        strike_atm = 110;
        strike_itm = 90;
        spot = 110;
        vol = 0.23;
        r = 0.05;
        d = 0.0;
        lower_barrier = 100;
        number_of_paths = 100000;
        number_of_dates = 126;
    }
    else
    {
        cout << "\nEnter expiry\n";
        cin >> expiry;

        cout << "\nEnter strike for the in-the-money option\n";
        cin >> strike_itm;

        cout << "\nEnter strike for the at-the-money option\n";
        cin >> strike_atm;

        cout << "\nEnter strike for the out-of-the-money option\n";
        cin >> strike_otm;

        cout << "\nEnter spot\n";
        cin >> spot;

        cout << "\nEnter barrier for the options\n";
        cin >> lower_barrier;

        cout << "\nEnter volatility\n";
        cin >> vol;

        cout << "\nEnter risk-free rate\n";
        cin >> r;

        cout << "\nEnter dividend rate\n";
        cin >> d;

        cout << "\nEnter number of intervals\n";
        cin >> number_of_dates;

        cout << "\nEnter number of paths\n";
        cin >> number_of_paths;
    }

    // Create an object of PayOffCall type.
    PayOffCall the_payoff_call_itm(strike_itm)
        , the_payoff_call_atm(strike_atm)
        , the_payoff_call_otm(strike_otm);

    // Create an array (an object of type MJArray) which will store
    // time index for each date (interval).
    MJArray times(number_of_dates);
    for (unsigned long i = 0; i < number_of_dates; i++)
    {
        times[i] = (i + 1.0) * expiry / number_of_dates;
    }
    // Note, that for daily intervals expiry/number_of_dates should equal to 1/252.

    // Create constant volatility, risk-free rate and dividend rate parameters
    // (these are objects of already well known ParametersConstant class).
    ParametersConstant vol_param(vol);
    ParametersConstant r_param(r);
    ParametersConstant d_param(d);

    // Create the product, ie. an object of the PathDependentAsian class.
    // This class inherits after the PathDependent base class.
    // Note, that one of the arguments of the constructor is thePayOff,
    // ie. the object of the PayOffCall class.
    PathDependentEuropeanBarrier the_option_call_itm(times, expiry, the_payoff_call_itm, lower_barrier);
    PathDependentEuropeanBarrier the_option_call_atm(times, expiry, the_payoff_call_atm, lower_barrier);
    PathDependentEuropeanBarrier the_option_call_otm(times, expiry, the_payoff_call_otm, lower_barrier);


    // Create the object of the StatisticsMean class
    // responsible for calculating the mean discounted pay-off.
    // Note, that the StatisticsMean class inherits after StatisticsMC base class.
    StatisticsMean gatherer_call_itm;
    StatisticsMean gatherer_call_atm;
    StatisticsMean gatherer_call_otm;

    //ConvergenceTable gatherer2(gatherer_call);

    // Create an object of the ConvergenceTable.
    // We use here the decoration pattern: gatherer2 can take the gatherer as argument
    // and store it as its data member. This trick is called 'the decoration pattern'.
    // Note, that the ConvergenceTable class also inherits after StatisticsMC base class.
    //ConvergenceTable gatherer_call(gatherer);
    //ConvergenceTable gatherer_put(gatherer);

    // Create an object of the RandomParkMiller class, responsible for drawing normal variates.
    // RandomParkMiller inherits after RandomBase base class.
    // numberOfDates serves as dimensionality, for example: for expiry = 0.5 we have 126 days to maturity,
    // and this means, that for each of 126 we have to simulate increment, ie. draw a single gaussian variate.
    // The second argument (seed) is missing here, as it has a default value.
    RandomParkMiller generator(number_of_dates);
    RandomParkMiller generator2(number_of_dates);
    RandomParkMiller generator3(number_of_dates);

    // Create an object of the AntiThetic class.
    // AntiThetic class also inherits after the RandomBase class.
    // generator2 can take generator as its argument and store it as its data member.
    //AntiThetic generator2(generator);

    // Create our ENGINE: an object of the ExoticBSEngine. This class inherits after the ExoticEngine base class
    // and is responsible for simulating the single paths of underlying prices, according to the
    // Black-Scholes assumptions, ie. under geometric Brownian motion
    // Having created theEngine, we put into it:
    // 1) the product, ie. the specific (path-dependent) option, with defined payoff function
    // 2) three (constant) stochastic process parameters
    // 3) pseudo-random numbers generator, decorated with the Antithetic subclass
    // 4) spot price of the underlying (at the moment of pricing)
    ExoticBSEngine the_engine_call_itm(the_option_call_itm, r_param, d_param, vol_param, generator, spot);
    ExoticBSEngine the_engine_call_atm(the_option_call_atm, r_param, d_param, vol_param, generator2, spot);
    ExoticBSEngine the_engine_call_otm(the_option_call_otm, r_param, d_param, vol_param, generator3, spot);

    // Run OUR ENGINE: call the doSimulation() method of theEngine (i.e the object of the ExoticBSEngine subclass)
    // This method does the job of the SimpleMonteCarlo() method, ie. performs looping.
    // It needs to know: which statistics gatherer to use and how many times to loop.
    the_engine_call_itm.do_simulation(gatherer_call_itm, number_of_paths);
    the_engine_call_atm.do_simulation(gatherer_call_atm, number_of_paths);
    the_engine_call_otm.do_simulation(gatherer_call_otm, number_of_paths);

    // We gather the results, ie. the convergence table after the desired number of loops
    // into results of type 'vector of vector of doubles'.
    vector<vector<double>> results_itm = gatherer_call_itm.get_results_so_far();
    vector<vector<double>> results_atm = gatherer_call_atm.get_results_so_far();
    vector<vector<double>> results_otm = gatherer_call_otm.get_results_so_far();
    double itm_price = results_itm[0][0];
    double atm_price = results_atm[0][0];
    double otm_price = results_otm[0][0];
    double results = -itm_price + 2 * atm_price - otm_price;

    cout << "\nThe price of the itm option is: " << itm_price << "\n";
    cout << "\nThe price of the atm option is: " << atm_price << "\n";
    cout << "\nThe price of the otm option is: " << otm_price << "\n";
    cout << "\nThe price of the short butterfly strategy is: " << results << "\n";

    return 0;
}
