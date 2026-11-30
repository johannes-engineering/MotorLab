#pragma once

#include "Load.hpp"
#include "Motor.hpp"
#include "PIDController.hpp"
#include "SimulationSample.hpp"

#include <nlohmann/json.hpp>
#include <memory>
#include <vector>

using nlohmann::json;

namespace motorlab
{
    /** Simulates a motor and its mechanical load at fixed time intervals. */
    class Simulation
    {
    public:
        /**
         * Configures the motor, load, controller and simulation timing.
         *
         * @param sim_config JSON object containing `scenario`, `motor`, `load`,
         *        `control`, `time_step_s` and `duration_s`.
         * @pre The time step is positive and the duration is nonnegative.
         * @throws nlohmann::json::exception If a required field is missing or has an incompatible type.
         * @throws std::invalid_argument If the motor type is unknown.
         */
        explicit Simulation(const json& sim_config);

        /**
         * Advances the simulation by the number of whole steps in the configured duration.
         * Appends one sample per step to @ref output. Repeated calls continue from the
         * current motor and controller state, with sample times relative to each call.
         * After each run, writes all accumulated samples to a timestamped CSV file in
         * the configured results folder and stores its path in @ref results_file_path.
         */
        void run();

        /** Samples in the order in which the simulation steps were executed. */
        std::vector<SimulationSample> output;

        std::string results_file_path{}; ///< Path to the created results file
    private:
        std::string scenario;

        std::unique_ptr<Motor> motor;
        Load load;

        const std::string control_mode;
        PIDController pid;
        const double setpoint;
        const double time_step_s;
        const double duration_s;

        const std::string results_folder;

        void save_results();
    };
}
