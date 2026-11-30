#include "Simulation.hpp"

#include <nlohmann/json.hpp>
#include <iostream>
#include <format>

using nlohmann::json;

namespace {
	/**
	 * Runs a temporary manual playground simulation of PID motor speed control.
	 */
	void initial_test()
	{
		const json sim_config = json::parse(R"(
		{
			"scenario": "motor_test",
			"motor": {
				"type": "DCMotor",
				"params": {
					"inertia_kgm2": 1.0e-4,
					"armature_resistance_Ohm": 2.0,
					"armature_inductance_H": 2.0e-3,
					"torque_constant_Nm_A": 0.05,
					"back_emf_constant_Vs_rad": 0.05,
					"viscous_friction_coefficient_Nms_rad": 1.0e-5,
					"nominal_voltage_V": 12.0
				}
			},
			"load": { "inertia_kgm2": 0.0, "torque_Nm": 0.0 },
			"control": {
				"mode": "closed-loop",
				"pid": {
					"kp": 10.0,
					"ki": 0.5,
					"kd": 0.0,
					"output_min": -12.0,
					"output_max": 12.0
				},
				"setpoint": 50.0
			},
			"time_step_s": 0.001,
			"duration_s": 10,
			"results_folder": "C:/simulation_results"
		}
	)");
		motorlab::Simulation sim{ sim_config };
		sim.run();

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

		std::cin.get();
	}
}

int main()
{
	initial_test();
	
	return 0;
}
