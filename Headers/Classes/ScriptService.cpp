//
// Created by win11 on 14/12/2026.
//

#include "ScriptService.h"
#include <iostream>
#include <string>

#include "lua.h"
#include "lualib.h"
#include "Luau/Compiler.h"

void ScriptService::Test() {
    lua_State* state = luaL_newstate(); // create lua environment

    if (state == nullptr) {
        std::cerr << "Could not create state" << '\n';
        return;
    }

    luaL_openlibs(state); // open libs

    // define test source & compile it
    const std::string source = R"(print('Hello from luau!'))";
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
