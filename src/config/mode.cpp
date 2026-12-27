#include "config/mode.hpp"

#include <iostream>

#include "config/temp_excep.hpp"
#include <format>

Mode::Mode(stringview name, const vec<string>& compile_flags, const vec<string>& link_flags,
            const vec<string>& defines)
: name{name}, compile_flags{compile_flags}, link_flags{link_flags}, defines{defines}
{}

optional<Mode> parse_mode(stringview name, toml::table& table){
    auto get_vector = [&](const std::string& key) -> optional<vec<string>>
    {
        try{
            auto arr = table.at(key).as_array();

            if (!arr) {
                std::cerr << "[Mode: " << name << "]: Missing '" << key << "'\n";
                return {};
            }

            vec<std::string> result;

            for (const auto& item : *arr) {
                auto value = item.value<string>();

                if (!value) {
                    std::cerr << "[Mode: " << name << "]: Invalid value in '" << key << "'\n";
                    return {};
                }
                result.push_back(std::move(*value));
            }
            return result;
        }catch(...){
            return {};
        }
    };

    auto comp_flags = get_vector("compile_flags");
    if(!comp_flags) return {};

    auto link_flags = get_vector("link_flags");
    if(!link_flags) return {};

    auto defines = get_vector("defines");
    if(!defines) return {};

    return Mode{name, *comp_flags, *link_flags, *defines};
}