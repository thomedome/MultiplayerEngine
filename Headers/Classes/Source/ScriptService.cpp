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

int LuaMovePosition(lua_State* state) {
    auto reference = static_cast<Node**>(
        luaL_checkudata(state, 1, "Engine.Node")
    );

    const auto* offset = luaL_checkvector(state, 2);

    if (*reference == nullptr) {
        luaL_error(state, "Node reference is null");
    }

    (*reference)->MovePosition({
        offset[0], offset[1], offset[2]
    });

    return 0;
}

void ScriptService::RunScript(ScriptNode& script) {

    lua_State* state = luaL_newstate();
    if (state == nullptr) {return;}

    luaL_openlibs(state);

    // Setup Metatable for nodes
    luaL_newmetatable(state, "Engine.Node");

    lua_pushvalue(state, -1);
    lua_setfield(state, -2, "__index");

    lua_pushcfunction(state, LuaMovePosition, "MovePosition");
    lua_setfield(state,-2 ,"MovePosition");

    lua_pop(state, 1);

    Node* owner = script.GetParent();

    if (owner == nullptr) {
        std::cerr << "Script has no parent?" << '\n';
        return;
    }

    Node** reference = static_cast<Node**>(lua_newuserdata(state, sizeof(Node*))); // copy of owner (Node*) pointer

    *reference = script.GetParent();

    // Attach metatable to userdata
    luaL_getmetatable(state, "Engine.Node");
    lua_setmetatable(state, -2);
    lua_setglobal(state, "owner"); // exposes "owner" as the pointer

    std::ifstream fileRead(script.filePath);

    if (!fileRead.is_open()) {
        std::cerr << "cannot find script" << '\n';
        lua_close(state);
        return;
    }

    std::ostringstream buffer;
    buffer << fileRead.rdbuf();

    const std::string source = buffer.str();
    const std::string bytecode = Luau::compile(source);

    // load bytecode & check for errors
    if (luau_load(state, "chunk", bytecode.data(), bytecode.size(), 0 ) != 0 ) {
        std::cerr << lua_tostring(state, -1) << '\n';
        lua_close(state);
    }

    // call it & check for errors
    if (lua_pcall(state, 0, 0 , 0) != 0) {
        std::cerr << lua_tostring(state, -1) << '\n';
    }

    lua_close(state);
}

void ScriptService::Test() {
    lua_State* state = luaL_newstate(); // create lua environment

    if (state == nullptr) {
        std::cerr << "Could not create state" << '\n';
        return;
    }

    luaL_openlibs(state); // open libs

    // Put the C++ func onto luau stack -> assign global name "EngineTest" // Now Luau API will have access to "EngineTest" which binds to C++ function
    lua_pushcfunction(state, LuaMovePosition, "MovePosition");
    lua_setglobal(state, "MovePosition");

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
