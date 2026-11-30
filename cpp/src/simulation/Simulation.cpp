#include "Simulation.hpp"
#include "MotorFactory.hpp"
#include "Load.hpp"
#include "PIDController.hpp"
#include "Motor.hpp"

#include <nlohmann/json.hpp>
#include <memory>
#include <iostream>
#include <format>

using nlohmann::json;

namespace motorlab
{
    namespace
    {
        Load parseLoad(const json& load_config)
        {
            return Load{
                .inertia_kgm2{ load_config.at("inertia_kgm2").get<double>() },
                .torque_Nm{ load_config.at("torque_Nm").get<double>() }
            };
        }

        PIDController parsePID(const std::string& mode, const json& pid_config)
        {
            if (mode == "closed-loop")
            {
                return PIDController{
                    pid_config.at("kp").get<double>(),
                    pid_config.at("ki").get<double>(),
                    pid_config.at("kd").get<double>(),
                    pid_config.at("output_min").get<double>(),
                    pid_config.at("output_max").get<double>()
                };
            }
            return PIDController{
                0.0,
                0.0,
                0.0,
                0.0,
                0.0
            };
        }
    }

    Simulation::Simulation(const json& sim_config)
        : scenario{ sim_config.at("scenario").get<std::string>() }
        , motor{ createMotor(sim_config.at("motor")) }
        , load{ parseLoad(sim_config.at("load")) }
        , control_mode{ sim_config.at("control").at("mode").get<std::string>() }
        , pid{
            parsePID(
                sim_config.at("control").at("mode").get<std::string>(),
            sim_config.at("control").at("pid")
            )
        }
        , setpoint{ sim_config.at("control").at("setpoint").get<double>() }
        , time_step_s{ sim_config.at("time_step_s").get<double>() }
        , duration_s{ sim_config.at("duration_s").get<double>() }
    {
        output.reserve(static_cast<std::size_t>(duration_s / time_step_s));
    }

    void Simulation::run()
    {
        const int steps { static_cast<int>(duration_s / time_step_s) };
        for (int i { 0 }; i < steps; ++i)
        {
            motor->step(
                time_step_s,
                pid.step(time_step_s, setpoint - motor->getVelocity_rad_s()),
                load
                );
            output.push_back(SimulationSample{
                .time_s{ time_step_s * (i + 1) },
                .acceleration_rad_s2{ motor->getAcceleration_rad_s2() },
                .velocity_rad_s{ motor->getVelocity_rad_s() },
                .position_rad{ motor->getPosition_rad() }
            });
        }
    }
}
