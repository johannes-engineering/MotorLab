#include "program.hpp"

#include <nlohmann/json.hpp>
#include <iostream>

int main(const int argc, char* argv[])
{
	if (argc < 2)
	{
		std::cerr << "Missing JSON argument for configuring the simulation.";
		return 1;
	}
	if (argc > 2)
	{
		std::cerr << "Too many arguments. Only pass the JSON for configuring the simulation.";
		return 1;
	}

	motorlab::simulate(nlohmann::json::parse(argv[1]));
	
	return 0;
}
