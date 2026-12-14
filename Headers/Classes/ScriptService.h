//
// Created by win11 on 14/12/2026.
//

#ifndef UNTITLED1_SCRIPTSERVICE_H
#define UNTITLED1_SCRIPTSERVICE_H
#include <memory>
#include <vector>

#include "lua.h"
#include "Script.h"

struct ScriptService {
    void OnBegin();
    // void OnTick();

    void RunScript(ScriptNode &script);

    void Test();

    std::vector<std::unique_ptr<ScriptNode*>> scriptsInGame;
};


#endif //UNTITLED1_SCRIPTSERVICE_H
