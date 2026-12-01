#pragma once

#include "Simulation.hpp"

#include <nlohmann/json.hpp>

using nlohmann::json;

namespace motorlab
{
    Simulation simulate(const json& sim_config);
}
