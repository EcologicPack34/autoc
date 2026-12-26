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
        default:
            return "unknown";
        }
}

Target::Type Target::typeFromString(stringview str){
    if (str == "executable")
            return Target::EXECUTABLE;

        if (str == "static_lib")
            return Target::STATIC_LIB;

        return Target::UNKNOWN;
}


//TODO: add exeception throwing instead of return
Target::Target(stringview name, toml::table& target){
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
    if (!type) throw TempException{std::format("[Target: {}]: Missing '{}' field", name, "type")};

    auto typeEnum = Target::typeFromString(*type);
    if(typeEnum == Target::UNKNOWN){
        throw TempException{std::format("[Target: {}]: Unkown target type '{}'", name, *type)};
    } 

    auto output = get_string("output");
    if (!output) throw TempException{std::format("[Target: {}]: Missing '{}' field", name, "output")};

    auto deps = get_vector("dependencies");
    if(!deps) throw TempException{std::format("[Target: {}]: Missing '{}' field", name, "dependencies")};

    auto compile_flags = get_vector("compile_flags");
    if(!compile_flags) throw TempException{std::format("[Target: {}]: Missing '{}' field", name, "compile_flags")};

    auto link_flags = get_vector("link_flags");
    if(!link_flags) throw TempException{std::format("[Target: {}]: Missing '{}' field", name, "link_flags")};

    auto static_libraries = get_vector("static_libraries");
    if(!static_libraries) throw TempException{std::format("[Target: {}]: Missing '{}' field", name, "static_libraries")};


    this->name = name;
    this->type = typeEnum;
    this->output_name = *output;

    this->compile_flags = *compile_flags;
    this->link_flags = *link_flags;

    this->static_libraries = *static_libraries;

    this->dependencies = *deps;
}