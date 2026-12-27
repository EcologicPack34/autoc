#include "config/config.hpp"

#include <iostream>
#include <toml/toml.hpp>

#include "config/temp_excep.hpp"

//Add exepcion checked exception throwing instead of return to know when it fails
Config::Config(stringview config_path){
    
	try{
		toml::table tbl = toml::parse_file(config_path);

		//When making common parent class, consider making a generic function to create all maps
		//Read Targets
		auto targets_tbl = tbl.at_path("targets");
		if(!targets_tbl){
			throw TempException{"No targets found"};
		}
		for(auto&& [name,value] : *targets_tbl.as_table())
		{
			auto target_tbl = value.as_table();
			
			optional<Target> target = parse_target(name, *target_tbl);
			if (!target) 
				throw TempException{"Error parsing target"};

            this->targets.emplace(name, *target);
		}

		//Build and check dependency graph before reading rest

		//Read toolchains
		auto toolchains_tbl = tbl.at_path("toolchain");
		if(!toolchains_tbl){
			throw TempException{"No toolchains found"};
		}
		for (auto&& [name, value] : *toolchains_tbl.as_table()){
			auto toolchain_tbl = value.as_table();

			optional<Toolchain> toolchain = parse_toolchain(name, *toolchain_tbl);
			if (!toolchain)
				throw TempException{"Error parsing toolchain"};

			this-> toolchains.emplace(name, *toolchain);
		}
		
		//Read modes
		auto modes_tbl = tbl.at_path("modes");
		if(!modes_tbl){
			throw TempException{"No build modes found"};
		}
		for(auto&& [name, value] : *modes_tbl.as_table()){
			auto mode_tbl = value.as_table();

			optional<Mode> mode = parse_mode(name, *mode_tbl);
			if (!mode)
				throw TempException{"Error parsing Mode"};

			this->build_modes.emplace(name, *mode);
		}

		auto get_string = [&](const string& key) -> optional<stringview> {
			//temp, improve this
			//NOTE: change in all, at throws exception if key not found -> handle that
			auto val = tbl.at("project").as_table()->at(key).value<stringview>();

			if (!val) {
				std::cerr << "[Project: " << tbl << "]: Missing '" << key << "'\n";
				return {};
			}
			return *val;
		};

		auto name = get_string("name");
		if(!name) return;

		auto toolchain = get_string("toolchain");
		if(!toolchain) return;
		if(toolchains.contains(string{*toolchain}) == false){
			std::cerr << "[Project: toolchain" << *toolchain << "is not a valid toolchain]\n";
			return;
		} 

		auto target = get_string("target");
		if(!target) return;
		if(targets.contains(string{*target}) == false){
			std::cerr << "[Project: target" << *target << "is not a valid target]\n";
			return;
		} 

	}
	catch (const toml::parse_error& err){
		throw TempException{err.what()};
	}
	catch (...){
		throw;
	}
}