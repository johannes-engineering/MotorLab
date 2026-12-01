#include "program.hpp"

#include <filesystem>
#include <gtest/gtest.h>

namespace fs = std::filesystem;

class EndToEnd : public testing::Test
{
protected:
	fs::path results_dir;

	void SetUp() override
	{
		const auto temp = fs::temp_directory_path();
		results_dir = temp / "motorlab-test";
		try
		{
			fs::create_directory(results_dir);
		}
		catch (int)
		{
			FAIL() << "Failed to create temporary results folder " <<
				results_dir.string() << "'.";
		}
	}

	void TearDown() override
	{
		try
		{
			fs::remove_all(results_dir);
		}
		catch (int)
		{
			FAIL() << "Failed to delete temporary results folder '" <<
				results_dir.string() << "'.";
		}
	}
};

TEST_F(EndToEnd, ValidConfiguration)
{
    json sim_config = json::parse(R"(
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
			"results_folder": ""
		}
	)");
	sim_config["results_folder"] = results_dir.string();

	try
	{
		const auto sim{ motorlab::simulate(sim_config) };

		EXPECT_FALSE(sim.output.empty());
		EXPECT_TRUE(fs::is_regular_file(sim.results_file_path));
	}
	catch (const std::exception& e)
	{
		FAIL() << "Simulation failed: " << e.what();
	}
}
