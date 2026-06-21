target_link_libraries(VoxelShared PUBLIC ws2_32)
target_link_libraries(VoxelShared PRIVATE winmm)

find_package(unofficial-enet CONFIG REQUIRED)
target_link_libraries(VoxelShared PUBLIC unofficial::enet::enet)

find_package(glfw3 CONFIG REQUIRED)

target_link_libraries(VoxelGame PUBLIC glfw)

find_package(glm CONFIG REQUIRED)

target_link_libraries(VoxelShared PUBLIC glm::glm)

find_package(Stb REQUIRED)
target_include_directories(VoxelGame PUBLIC C:/Users/Hanzo/vcpkg/packages/stb_x64-windows/include)

find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(VoxelGame PUBLIC nlohmann_json::nlohmann_json)

find_package(nlohmann_json_schema_validator CONFIG REQUIRED)
target_link_libraries(VoxelGame PUBLIC nlohmann_json_schema_validator::validator)


target_link_libraries(VoxelGame PUBLIC d3d12 dxgi dxguid d3dcompiler)

find_package(directxtex CONFIG REQUIRED)
target_link_libraries(VoxelGameClient PRIVATE Microsoft::DirectXTex)

find_path(TINYGLTF_INCLUDE_DIRS "tiny_gltf.h")
target_include_directories(VoxelGameClient PRIVATE ${TINYGLTF_INCLUDE_DIRS})