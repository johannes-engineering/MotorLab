#include "program.hpp"
#include "Simulation.hpp"

#include <nlohmann/json.hpp>
#include <format>
#include <iostream>

using nlohmann::json;

namespace
{
    void print_steps(const motorlab::Simulation& sim)
    {
        for (int i { 0 }; i < size(sim.output); ++i)
        {
            std::cout << std::format(
                  "Time: {:8.3f},\tAcc: {:8.3f},\tVel: {:8.3f},\tPos: {:8.3f}\n",
                  sim.output[i].time_s,
                  sim.output[i].acceleration_rad_s2,
                  sim.output[i].velocity_rad_s,
                  sim.output[i].position_rad
                  );
        }
    }
}

namespace motorlab
{
    Simulation simulate(const json& sim_config)
    {
        Simulation sim{ sim_config };
        sim.run();
        print_steps(sim);

        return sim;
    }
}