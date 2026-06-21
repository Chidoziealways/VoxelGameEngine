//
// Created by Hanzo on 5/23/2026.
//

module;
#include <nlohmann/json.hpp>
#include <windows.h>
export module engine.mods.ModLoader;

#include "VoxelGameExports.h"

import std;
import engine.mods.ModSchema;

namespace fs = std::filesystem;

namespace mods {
    export struct ModMetadata {
        std::string entry;
        std::string version;
        std::string id;
    };

    export struct LoadedMod {
        HMODULE mod;
        ModMetadata meta;
        ~LoadedMod() {
            FreeLibrary(mod);
        }
    };

    export class VOXELGAME_API ModLoader {
        static LoadedMod load(std::string& path, ModMetadata& metadata) {
            LoadedMod result = {};
            HMODULE dll = LoadLibraryA(path.c_str());
            if (dll) {
                auto func = (void(*)())GetProcAddress(dll, metadata.entry.c_str());
                std::cout << metadata.entry << std::endl;
                if (func) func();
                else throw std::invalid_argument("Function name doesn't exist! Potential Fix: use `extern C`");
            }
            result.mod = dll;
            return result;
        }

        static ModMetadata load_metadata(const fs::path &json_path) {
            std::ifstream file(json_path);
            nlohmann::json j;
            file >> j;
            validate_mod(j);
            ModMetadata meta;
            meta.entry = j["entry"].get<std::string>();
            meta.version = j["version"].get<std::string>();
            meta.id = j["name"].get<std::string>();
            return meta;
        }

        public:
        static inline std::vector<LoadedMod> loaded_mods;
        static void load_mods() {
            std::vector<fs::path> mods;
            for (auto& entry : fs::directory_iterator("mods")) {
                if (entry.is_directory())
                    mods.push_back(entry);
            }
            for (auto& mod : mods) {
                fs::path dll;
                fs::path json;
                fs::path resources;

                for (auto& entry : fs::directory_iterator(mod)) {
                    if (entry.is_regular_file()) {
                        if (entry.path().extension() == ".dll")
                            dll = entry.path();
                        if (entry.path().extension() == ".json")
                            json = entry.path();
                    }
                    else if (entry.is_directory()) {
                        if (entry.path().filename() == "resources")
                            resources = entry.path();
                    }
                }

                if (dll.empty() || json.empty()) {
                    std::cerr << "Invalid JSON file or DLL file\n";
                    continue;
                }

                auto st = dll.string();
                ModMetadata meta = load_metadata(json);
                LoadedMod loaded_mod = load(st, meta);
                loaded_mods.push_back(loaded_mod);
            }
        }

        static void validate_mod(const nlohmann::json& mod) {
            auto& validator = ModSchema::get();
            try {
                auto js = validator.validate(mod);
            } catch (const std::exception& e) {
                throw std::runtime_error(std::string("Invalid mod.json") + e.what());
            }
        }
    };

}
