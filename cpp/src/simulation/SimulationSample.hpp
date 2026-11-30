#pragma once

namespace motorlab {
    /** Rotational measurements recorded after one motor simulation step. */
    struct SimulationSample
    {
        const double time_s;              ///< Elapsed time in seconds since the start of this run.
        const double acceleration_rad_s2; ///< Angular acceleration in rad/s^2
        const double velocity_rad_s;      ///< Angular velocity in rad/s
        const double position_rad;        ///< Angular position in radians
    };
}
