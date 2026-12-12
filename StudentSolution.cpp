#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>

// helper: find a resident by name
Resident* findResident(WaterManager& manager, const std::string& name)
{
    for (Resident* r : manager.getResidents())
    {
        if (r && r->getName() == name) return r;
    }
    return nullptr;
}

// helper: open a turnout while its resident still needs water, close it after
void controlTurnout(WaterManager& manager, GateController* ctrl,
                    const std::string& gateId, const std::string& resName,
                    double opening)
{
    Resident* r = findResident(manager, resName);
    if (!r) return;
    if (r->isSatisfied()) ctrl->closeGate(gateId);
    else ctrl->setOpening(gateId, opening);
}

void solveProblems(WaterManager& manager)
{
    GateController* ctrl = manager.getController();
    if (!ctrl) return;

    while (!manager.allResidentsSatisfied() && manager.hasStepsRemaining())
    {
        // check gates stay open so water keeps moving downstream
        ctrl->setOpening("CHK-1", 1.0);
        ctrl->setOpening("CHK-2", 1.0);

        // each turnout opens only until its resident has enough water
        controlTurnout(manager, ctrl, "TO-1A", "Res_1A", 1.0);
        controlTurnout(manager, ctrl, "TO-1B", "Res_1B", 1.0);
        controlTurnout(manager, ctrl, "TO-1C", "Res_1C", 1.0);
        controlTurnout(manager, ctrl, "TO-2A", "Res_2A", 1.0);
        controlTurnout(manager, ctrl, "TO-2B", "Res_2B", 1.0);
        controlTurnout(manager, ctrl, "TO-3A", "Res_3A", 1.0);

        manager.step();
    }
}
