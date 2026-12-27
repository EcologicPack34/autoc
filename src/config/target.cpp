#include "config/target.hpp"

#include <optional>
#include <iostream>

#include "config/temp_excep.hpp"
#include <format>

stringview Target::typeToString(Target::Type type){
    
    switch (type)
        {
        case Target::EXECUTABLE:
            return "executable";
        case Target::STATIC_LIB:
            return "static_lib";
        case Target::OBJECT:
            return "object";
        default:
            return "unknown";
        }
}

Target::Type Target::typeFromString(stringview str){
    if (str == "executable")
        return Target::EXECUTABLE;
    if (str == "static_lib")
        return Target::STATIC_LIB;
    if (str == "object")
        return Target::OBJECT;

    return Target::UNKNOWN;
}

Target::Target(stringview name, Target::Type type, stringview output_name, const vec<string>& compile_flags, 
                const vec<string>& link_flags, const vec<string>& static_libs, const vec<string>& deps)
: name{name}, type{type}, output_name{output_name}, compile_flags{compile_flags},
    link_flags{link_flags}, static_libraries{static_libs}, dependencies{deps}
{}

optional<Target> parse_target(stringview name, toml::table& target){
    auto get_string = [&](const string& key) -> optional<stringview> {
        auto val = target.at(key).value<stringview>();

        if (!val) {
            std::cerr << "[Target: " << name << "]: Missing '" << key << "'\n";
            return {};
        }
        return *val;
    };

    auto get_vector = [&](const std::string& key) -> optional<vec<string>>
    {
        auto arr = target.at(key).as_array();

        if (!arr) {
            std::cerr << "[Target: " << name << "]: Missing '" << key << "'\n";
            return {};
        }

        vec<std::string> result;

        for (const auto& item : *arr) {
            auto value = item.value<string>();

            if (!value) {
                std::cerr << "[Target: " << name << "]: Invalid value in '" << key << "'\n";
                return {};
            }
            result.push_back(std::move(*value));
        }
        return result;
    };
    
    auto type = get_string("type");
    if (!type) return {};

    auto typeEnum = Target::typeFromString(*type);
    if(typeEnum == Target::UNKNOWN){
        return {};
    } 

    auto output = get_string("output");
    if (!output) return {};

    auto deps = get_vector("dependencies");
    if(!deps) return {};

    auto compile_flags = get_vector("compile_flags");
    if(!compile_flags) return {};

    auto link_flags = get_vector("link_flags");
    if(!link_flags) return {};

    auto static_libraries = get_vector("static_libraries");
    if(!static_libraries) return {};


    return Target{name, typeEnum, *output, *compile_flags, *link_flags, *static_libraries, *deps};
}