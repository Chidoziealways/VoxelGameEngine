//
// Created by Hanzo on 5/12/2026.
//

export module engine.registry.Registry;

//#include "VoxelGameExports.h"

import std.compat;

namespace registry {
    export template<typename T>
    class Registry {
    public:
        uint16_t intId = 0;
        template<typename Factory, typename AfterReg>
        T* registerObject(const std::string& id, Factory factory, AfterReg afterReg) {
            if (registry().contains(id)) throw std::invalid_argument("This already exists " + id + "!");
            T* obj = factory();
            registry()[id] = std::unique_ptr<T>(obj);

            idRegistry().push_back(obj);

            afterReg(obj, intId);

            std::cout << "id: " << intId << "\n";
            intId++;

            return registry()[id].get();
        }
        inline std::vector<T*>& idRegistry()  {
            static std::vector<T*> r;
            return r;
        }
        inline std::unordered_map<std::string, std::unique_ptr<T>>&registry() {
            static std::unordered_map<std::string,  std::unique_ptr<T>> r;
            return r;
        }
    };
}
