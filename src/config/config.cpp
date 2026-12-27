#include "config/config.hpp"

#include <iostream>
#include <toml/toml.hpp>

#include "config/temp_excep.hpp"

/******************
 * TARGET PARSING *
 ******************/

/**
 * @brief Parse toml table for targets
 * 
 * @param table 
 * @return optional<umap<string,Target>> 
 */
optional<umap<string,Target>> parse_config_targets(toml::table& table){
	
	umap<string,Target> map;
	
	auto targets_tbl = table.at_path("targets");
	if(!targets_tbl)
		return {};
	
	for(auto&& [name,value] : *targets_tbl.as_table())
	{
		//duplicate target
		if (map.contains(string{name})) {
			return {};
		}

		auto target_tbl = value.as_table();
		
		optional<Target> target = parse_target(name, *target_tbl);
		if (!target) 
			return {};

		map.emplace(name, *target);
	}

	return map;
}

bool validate_config_targets(const umap<string, Target>& targets){

	//Check if dependencies(other targets) exist
	for (auto& [name, target] : targets){
		for (auto& dep : target.getDependencies()){
			if (!targets.contains(dep)){
				//error message??? - IDEA: global error class like errno instead of exceptions, easier to handle.
				return false;
			}
		}
	}
	return true;
}


/******************
 * CONFIG PARSING *
 ******************/
Config::Config(stringview config_path){
    
	try{
		toml::table tbl = toml::parse_file(config_path);

		//When making common parent class, consider making a generic function to create all maps
		
		/**************
		TARGET PARSING
		***************/
		optional<umap<string,Target>> targets = parse_config_targets(tbl);
		if (!targets){
			throw TempException{"Error parsing targets"};
		}
		this->targets = *targets;

		if (!validate_config_targets(this->targets)){
			throw TempException{"Error parsing targets"};
		}


		//Build and check dependency graph before reading rest


		//Separate into functions rest of parsing like targets

		/*****************
		TOOLCHAIN PARSING
		*****************/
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
		
		/************
		MODES PARSING
		************/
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


		/*****************
		PROJECT PARSING
		*****************/
		auto name = get_string("name");
		if(!name) throw TempException{"No project name"};

		auto toolchain = get_string("toolchain");
		if(!toolchain) throw TempException{"No toolchain specified"};
		if(toolchains.contains(string{*toolchain}) == false){
			std::cerr << "[Project: toolchain" << *toolchain << "is not a valid toolchain]\n";
			return;
		} 

		auto target = get_string("target");
		if(!target) throw TempException{"No target specified"};
		if(this->targets.contains(string{*target}) == false){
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