#pragma once

#include "Motor.hpp"

#include <nlohmann/json.hpp>
#include <memory>

namespace motorlab {
    /**
     * Constructs the motor model selected by the configuration.
     * @param config Motor object with a `type` field and model-specific `params`.
     * @return Exclusive ownership of the configured motor.
     * @throws std::invalid_argument If `type` names an unsupported motor model.
     * @throws nlohmann::json::exception If a required field is missing or has an incompatible type.
     */
    std::unique_ptr<Motor> createMotor(const nlohmann::json& config);
}
