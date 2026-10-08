#include <iostream>
#include <filesystem>

#include "types.hpp"

#include "config/config.hpp"
#include "config/temp_excep.hpp"


const string configFileName{"autoc.toml"};

int main() {
	
	auto cwd{ std::filesystem::current_path() };
	string filePath {cwd / configFileName};

	/*C_CPP_Module main_module{cwd};
	if(main_module.read_settings(map_settings_file(filePath)) == false){
		std::cerr << "Could not map settings correctly\n";
		return 1;
	}
	if(main_module.create_project_structure() == false){
		std::cerr << "Could not create project structure correctly\n";
		return 1;
	}
	main_module.compile();
	main_module.link();*/


	/*
		NOTES:
			improve exception handling
			lookup for better exception handling for toml++, including .at_path returns
	*/

	try{
		Config config{filePath};
	}catch(const TempException& err){
		std::cerr << err.what() << "\n";
	}

	return 0;
}
