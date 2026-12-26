#include "toolchain.hpp"

#include <iostream>

#include "config/temp_excep.hpp"

#include <format>

//Change return to exception throwing
Toolchain::Toolchain(stringview name, toml::table& table){
    auto get_string = [&](const string& key) -> optional<stringview> {
        auto val = table.at(key).value<stringview>();

        if (!val) {
            std::cerr << "[Toolchain: " << name << "]: Missing '" << key << "'\n";
            return {};
        }
        return *val;
    };
    
    auto cc = get_string("cc");
    if(!cc) throw TempException{std::format("[Toolchain: {}]: Missing '{}' field", name, "cc")};

    auto cpp = get_string("cxx");
    if(!cpp) throw TempException{std::format("[Toolchain: {}]: Missing '{}' field", name, "cxx")};

    this->name = name;
    this->c_compiler = *cc;
    this->cpp_compiler = *cpp;
}