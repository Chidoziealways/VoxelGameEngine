cmake_minimum_required(VERSION 4.2.1)
project(VoxelGameEngine)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPERIMENTAL_CXX_MODULE_DYNDEP 1)

file(GLOB_RECURSE SRCFILESL "${CMAKE_CURRENT_SOURCE_DIR}/engine/src/*.cpp")
file(GLOB_RECURSE SRCFILESS "${CMAKE_CURRENT_SOURCE_DIR}/shared/src/*.cpp")
file(GLOB_RECURSE SRCFILESE "${CMAKE_CURRENT_SOURCE_DIR}/client/src/*.cpp")
file(GLOB_RECURSE SRCFILESES "${CMAKE_CURRENT_SOURCE_DIR}/server/src/*.cpp")


list (REMOVE_ITEM SRCFILESES
        "${CMAKE_CURRENT_SOURCE_DIR}/server/src/main.cpp"
)

list (REMOVE_ITEM SRCFILESE
        "${CMAKE_CURRENT_SOURCE_DIR}/client/src/main.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/client/src/CGlobals.cpp"
)

#STD Module
add_library(stdmodule OBJECT)
target_sources(stdmodule
        PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS
        "$ENV{VCToolsInstallDir}/modules"
        FILES
        "$ENV{VCToolsInstallDir}/modules/std.ixx"
        "$ENV{VCToolsInstallDir}/modules/std.compat.ixx"
)

#Shared
add_library(VoxelShared STATIC)
target_sources(VoxelShared
        PUBLIC
                FILE_SET CXX_MODULES FILES
                        ${SRCFILESS}
)

#Game
add_library(VoxelGame SHARED)
target_sources(VoxelGame
        PUBLIC
        FILE_SET CXX_MODULES FILES
        ${SRCFILESL}
)
target_include_directories(VoxelGame PUBLIC engine/include)
install(TARGETS VoxelGame
        FILE_SET CXX_MODULES DESTINATION modules
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
)

#CLIENT
add_executable(VoxelGameClient
        client/src/main.cpp
        client/src/CGlobals.cpp
)
target_include_directories(VoxelGameClient PRIVATE client/include)
target_sources(VoxelGameClient
        PRIVATE
                assets/resources.rc
        PUBLIC
                FILE_SET CXX_MODULES FILES
                        ${SRCFILESE}
)

#SERVER
add_executable(VoxelGameServer
        server/src/main.cpp
)
target_sources(VoxelGameServer
        PUBLIC
                FILE_SET CXX_MODULES FILES
                        ${SRCFILESES}
)

#TEMPTEST
add_executable(TEMPTEST
)
target_sources(TEMPTEST PRIVATE
        test/src/main.cpp
)

target_compile_options(stdmodule PUBLIC
        /std:c++latest
)

#ltarget_compile_options(VoxelShared PUBLIC /fsanitize=address /Zi)

target_compile_options(VoxelShared PUBLIC
        $<$<CONFIG:Debug>:/fsanitize=address /Zi>
)

target_compile_definitions(VoxelShared PUBLIC /Z7)

target_compile_definitions(VoxelGame PRIVATE VOXELGAME_EXPORTS)
target_compile_definitions(VoxelShared PUBLIC GLM_FORCE_LEFT_HANDED GLM_FORCE_DEPTH_ZERO_TO_ONE)
target_precompile_headers(VoxelGameClient PRIVATE client/include/pch.h)
target_link_libraries(VoxelShared PUBLIC stdmodule)
target_link_libraries(VoxelGame PUBLIC VoxelShared)
target_link_libraries(VoxelGameClient PRIVATE VoxelGame)
target_link_libraries(VoxelGameServer PRIVATE VoxelGame)
target_link_libraries(TEMPTEST PRIVATE VoxelGame)

add_library(Temp SHARED
        temp/src/entry.cpp
)
target_sources(Temp
        PUBLIC
        FILE_SET CXX_MODULES FILES
        temp/src/ModBlocks.cpp
        temp/src/PlayerEvents.cpp
)
target_link_libraries(Temp PRIVATE VoxelGame)

set(SHADER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets/voxelgame/shaders)
set(COMPILED_SHADER_DIR ${CMAKE_CURRENT_BINARY_DIR}/assets/voxelgame/shaders)

file(GLOB_RECURSE HLSL_FILES "${SHADER_DIR}/*.hlsl")
file(GLOB_RECURSE SHADER_HEADERS "${SHADER_DIR}/*.hlsli")
file(MAKE_DIRECTORY ${COMPILED_SHADER_DIR})

foreach (SHADER ${HLSL_FILES})
        file(RELATIVE_PATH REL_PATH ${SHADER_DIR} ${SHADER})
        get_filename_component(SHADER_NAME ${REL_PATH} NAME_WE)
        get_filename_component(SHADER_PATH ${REL_PATH} PATH)
        set(OUTPUT_DIR ${COMPILED_SHADER_DIR}/${SHADER_PATH})
        file(MAKE_DIRECTORY ${OUTPUT_DIR})
        string(REGEX MATCH "\\.([a-z]+)\\.hlsl$" SHADER_TYPE_MATCH ${SHADER})
        set(SHADER_TYPE "${CMAKE_MATCH_1}")

        if (SHADER_TYPE STREQUAL "vs")
                set(SHADER_TARGET "vs_6_5")
        elseif (SHADER_TYPE STREQUAL "ps")
                set(SHADER_TARGET "ps_6_5")
        elseif (SHADER_TYPE STREQUAL "cs")
                set(SHADER_TARGET "cs_6_5")
        else ()
                set(SHADER_TARGET "vs_6_5")
        endif ()

        set(OUT_FILE "${OUTPUT_DIR}/${SHADER_NAME}.cso")

        add_custom_command(
                OUTPUT ${OUT_FILE}
                COMMAND dxc -T ${SHADER_TARGET} -E main -Fo ${OUT_FILE} ${SHADER} -I ${SHADER_DIR}
                DEPENDS ${SHADER} ${SHADER_HEADERS}
                DEPENDS ${SHADER}
                COMMENT "Compiling shader ${REL_PATH} -> ${OUT_FILE}"
                VERBATIM
        )
        list(APPEND COMPILED_SHADERS ${OUT_FILE})
endforeach()

add_custom_target(CompileShaders ALL DEPENDS ${COMPILED_SHADERS})
add_dependencies(VoxelGameClient CompileShaders)

foreach(SHADER ${COMPILED_SHADERS})
        file(RELATIVE_PATH SHADER_REL ${COMPILED_SHADER_DIR} ${SHADER})
        add_custom_command(TARGET VoxelGameClient POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${SHADER} $<TARGET_FILE_DIR:VoxelGameClient>/${SHADER_REL}
                COMMENT "Copying shader ${SHADER_REL} to output directory"
        )
endforeach()

file(GLOB_RECURSE BLOCK_TEXTURES
        CONFIGURE_DEPENDS
        ${CMAKE_SOURCE_DIR}/assets/voxelgame/*)

list (REMOVE_ITEM BLOCK_TEXTURES
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/voxelgame/shaders/*"
)

add_custom_command(
        OUTPUT ${CMAKE_BINARY_DIR}/_asset_sync_block
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets/voxelgame
        $<TARGET_FILE_DIR:VoxelGameClient>/assets/voxelgame
        COMMAND ${CMAKE_COMMAND} -E touch ${CMAKE_BINARY_DIR}/_asset_sync_block
        DEPENDS ${BLOCK_TEXTURES}
)

add_custom_target(sync_block_assets ALL
        DEPENDS ${CMAKE_BINARY_DIR}/_asset_sync_block
)

add_dependencies(VoxelGameClient sync_block_assets)

include("libs.cmake")
