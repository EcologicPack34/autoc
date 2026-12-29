#include "toolchain.hpp"

#include <iostream>

#include "config/temp_excep.hpp"

#include <format>
#include "logger.hpp"

Toolchain::Toolchain(stringview name, stringview c_comp, stringview cpp_comp) 
: name{name}, c_compiler{c_comp}, cpp_compiler{cpp_comp}
{}


optional<Toolchain> parse_toolchain(stringview name, toml::table& table){
    auto get_string = [&](const string& key) -> optional<stringview> {
        const auto *val = table.get_as<string>(key);
        
        if (!val) {
            logger.log(std::format("[Toolchain: {}]: missing '{}'", name, key));
            //std::cerr << "[Target: " << name << "]: Missing '" << key << "'\n";
            return {};
        }

        return stringview{val->get()};
    };
    
    auto cc = get_string("cc");
    if(!cc) return {};

    auto cpp = get_string("cxx");
    if(!cpp) return {};

    return Toolchain{name, *cc, *cpp};
}