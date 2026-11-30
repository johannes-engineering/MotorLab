#pragma once

#include <cmath>
#include <stdexcept>

namespace motorlab::simulation
{
    /**
     * Checks that the simulation time step is finite and positive.
     *
     * @param dt_s Time step in seconds.
     * @throws std::invalid_argument If dt_s is non-finite, zero, or negative.
     */
    inline void validateTimeStep(double dt_s)
    {
        if (!std::isfinite(dt_s) || dt_s <= 0.0)
        {
            throw std::invalid_argument{"dt_s must be finite and positive"};
        }
    }
}
