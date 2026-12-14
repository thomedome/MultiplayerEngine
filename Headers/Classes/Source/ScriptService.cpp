//
// Created by win11 on 14/12/2026.
//

#include "../ScriptService.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "lua.h"
#include "lualib.h"
#include "Luau/Compiler.h"

static int engineTest(lua_State* state) {
    std::cout << "C++ working from Luau!" << '\n';
    return 0; // return 0 instead of success sig
}

void ScriptService::Test() {
    lua_State* state = luaL_newstate(); // create lua environment

    if (state == nullptr) {
        std::cerr << "Could not create state" << '\n';
        return;
    }

    luaL_openlibs(state); // open libs

    // Put the C++ func onto luau stack -> assign global name "EngineTest" // Now Luau API will have access to "EngineTest" which binds to C++ function
    lua_pushcfunction(state, engineTest, "EngineTest");
    lua_setglobal(state, "EngineTest");

    // define test source & compile it
    std::ifstream fileRead("../scripts/hello.luau");

    if (!fileRead.is_open()) {
        std::cout << "Working directory: " << std::filesystem::current_path() << "\n";
        std::cerr << "cannot find script" << '\n';
        lua_close(state);
        return;
    }

    std::ostringstream buffer;
    buffer << fileRead.rdbuf();

    const std::string source = buffer.str();
    const std::string bytecode = Luau::compile(source);

    // load bytecode & check for errors
    if (luau_load(state, "Test", bytecode.data(), bytecode.size(), 0 ) != 0 ) {
        std::cerr << lua_tostring(state, -1) << '\n';
        lua_close(state);
    }

    // call it & check for errors
    if (lua_pcall(state, 0, 0 , 0) != 0) {
        std::cerr << lua_tostring(state, -1) << '\n';
    }

    lua_close(state);
}
