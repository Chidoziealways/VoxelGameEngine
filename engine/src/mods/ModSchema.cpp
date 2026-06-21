//
// Created by Hanzo on 5/26/2026.
//
module;
#include <nlohmann/json-schema.hpp>
#include <nlohmann/json.hpp>
export module engine.mods.ModSchema;

using json = nlohmann::json;
using nlohmann::json_schema::json_validator;

namespace mods {
    export class ModSchema {
        static json createModSchema() {
            return json{
                    {"type", "object"},
                    {"required", {"name", "version", "entry"}},
                    {"properties", {
                        {"name", {
                            {"type", "string"},
                            {"minLength", 1}
                        }},
                        {"version", {
                            {"type", "string"},
                            {"pattern", "^[0-9]+\\.[0-9]+\\.[0-9]+$"}
                        }},
                        {"entry", {
                            {"type", "string"},
                            {"minLength", 1}
                        }},
                        {"engineVersion", {
                            {"type", "string"},
                            {"pattern", "^[0-9]+\\.[0-9]+\\.[0-9]+$"}
                        }}
                    }},
                {"additionalProperties", false}
            };
        }
    public:
        static json_validator& get() {
            static json_validator validator;
            static bool initialized = false;

            if (!initialized) {
                json schema = createModSchema();
                validator.set_root_schema(schema);
                initialized = true;
            }

            return validator;
        }
    };
}