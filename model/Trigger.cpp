#include "Trigger.h"
#include "Lemming.h"
#include "Model.h"
#include "Floater.h"
#include "Digger.h"
#include "Climber.h"
#include <iostream>

void UmbrellaTrigger::apply(Lemming& l, Model& m) {
    l.role = std::make_unique<Floater>();
}

void ShovelTrigger::apply(Lemming& l, Model& m) {
    l.role = std::make_unique<Digger>();
}

void ClimberTrigger::apply(Lemming& l, Model& m) {
    if (dynamic_cast<Climber*>(l.role.get()) != nullptr) {
        return;
    }
    l.role = std::make_unique<Climber>();
}
