#include "MotorFactory.hpp"
#include "Motor.hpp"
#include "DCMotor.hpp"
#include "DCMotorParameters.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <memory>
#include <format>

namespace motorlab
{
    namespace
    {
        /**
         * Reads the electrical and mechanical parameters of a DC motor.
         * @param params The `params` object from the motor configuration.
         * @return Parameters used to construct the DC motor.
         */
        [[maybe_unused]] DCMotorParameters parseDCMotorParams(const nlohmann::json& params)
        {
            return DCMotorParameters{
                .inertia_kgm2 {
                    params.at("inertia_kgm2").get<double>()
                },
                .armature_resistance_Ohm {
                    params.at("armature_resistance_Ohm").get<double>()
                },
                .armature_inductance_H {
                    params.at("armature_inductance_H").get<double>()
                },
                .torque_constant_Nm_A {
                    params.at("torque_constant_Nm_A").get<double>()
                },
                .back_emf_constant_Vs_rad {
                    params.at("back_emf_constant_Vs_rad").get<double>()
                },
                .viscous_friction_coefficient_Nms_rad {
                    params.at("viscous_friction_coefficient_Nms_rad").get<double>()
                },
                .nominal_voltage_V {
                    params.at("nominal_voltage_V").get<double>()
                }
            };
        }
    }

    std::unique_ptr<Motor> createMotor(const nlohmann::json& config)
    {
        auto motorType{config.at("type").get<std::string>()};
        if (motorType == "DCMotor")
        {
            return std::make_unique<DCMotor>(parseDCMotorParams(config.at("params")));
        }
        throw std::invalid_argument{
            std::format("Unknown MotorType (value: {})", motorType)
        };
    }
}
