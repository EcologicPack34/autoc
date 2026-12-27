#include "toolchain.hpp"

#include <iostream>

#include "config/temp_excep.hpp"

#include <format>

Toolchain::Toolchain(stringview name, stringview c_comp, stringview cpp_comp) 
: name{name}, c_compiler{c_comp}, cpp_compiler{cpp_comp}
{}


optional<Toolchain> parse_toolchain(stringview name, toml::table& table){
    auto get_string = [&](const string& key) -> optional<stringview> {
        auto val = table.at(key).value<stringview>();

        if (!val) {
            std::cerr << "[Toolchain: " << name << "]: Missing '" << key << "'\n";
            return {};
        }
        return *val;
    };
    
    auto cc = get_string("cc");
    if(!cc) return {};

    auto cpp = get_string("cxx");
    if(!cpp) return {};

    return Toolchain{name, *cc, *cpp};
}