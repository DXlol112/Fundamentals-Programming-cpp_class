#include <iostream>

using Moisture = int;
using Liters = int;
using OperationCount = int;

enum class Action : int{
    Exit = 0,
    Status = 1,
    OpenValve = 2,
    CloseValve = 3,
    PulseWater = 4
};

enum class ValveState{
    Closed,
    Open
};

enum class ActionError{
    None,
    ValveAlreadyOpen,
    MoistureTooHighForOpen,
    MoistureTooHighForPulse
};

enum class ExitCode{
    Success = 0,
    InputError = 1,
    InvalidMoisture = 2
};

namespace limits{
    constexpr Moisture minMoisture{0};
    constexpr Moisture maxMoisture{100};
    constexpr Moisture maxMoistureForOpen{60};
    constexpr Moisture maxMoistureForPulse{85};
    constexpr Moisture pulseMoistureGain{20};
    constexpr Liters pulseWaterConsumption{5};
    constexpr OperationCount maxOperations{8};
}

bool isValidMoisture(Moisture moisture){
    return moisture >= limits::minMoisture && moisture <= limits::maxMoisture;
}

bool isKnownAction(int code){
    return code == static_cast<int>(Action::Exit)
            || code == static_cast<int>(Action::Status)
            || code == static_cast<int>(Action::OpenValve)
            || code == static_cast<int>(Action::CloseValve)
            || code == static_cast<int>(Action::PulseWater);
}

ActionError validateAction(Action action, ValveState valveState, Moisture moisture){
    if (action == Action::OpenValve){
        if (valveState == ValveState::Open)
            return ActionError::ValveAlreadyOpen;

        if (moisture >= limits::maxMoistureForOpen)
            return ActionError::MoistureTooHighForOpen;
    } else if (action == Action::PulseWater){
        if (valveState == ValveState::Open)
            return ActionError::ValveAlreadyOpen;

        if (moisture >= limits::maxMoistureForPulse)
            return ActionError::MoistureTooHighForPulse;
    }
    return ActionError::None;
}

ValveState nextValveState(Action action, ValveState valveState){
    switch (action){
    case Action::OpenValve:
        return ValveState::Open;
    case Action::CloseValve:
        return ValveState::Closed;
    case Action::Status:
    case Action::PulseWater:
    case Action::Exit:
        return valveState;
    }
    return valveState;
}

Moisture nextMoisture(Action action, Moisture moisture){
    if (action == Action::PulseWater){
        const Moisture updated{moisture + limits::pulseMoistureGain};
        
        if (updated > limits::maxMoisture)
            return limits::maxMoisture;
        
        return updated;
    }
    return moisture;
}

Liters nextWaterUsed(Action action, Liters waterUsed){
    if (action == Action::PulseWater)
        return waterUsed + limits::pulseWaterConsumption;

    return waterUsed;
}

void printActionError(ActionError error){
    switch (error){
    case ActionError::ValveAlreadyOpen:
    case ActionError::MoistureTooHighForOpen:
        std::cout << "Open denied\n";
        break;
    case ActionError::MoistureTooHighForPulse:
        std::cout << "Pulse denied\n";
        break;
    case ActionError::None:
        break;
    }
}

void printActionResult(Action action){
    switch (action){
    case Action::Status:
        std::cout << "Status\n";
        break;
    case Action::OpenValve:
        std::cout << "Valve opened\n";
        break;
    case Action::CloseValve:
        std::cout << "Valve closed\n";
        break;
    case Action::PulseWater:
        std::cout << "Pulse completed\n";
        break;
    case Action::Exit:
        break;
    }
}

void printTelemetry(ValveState valveState, Moisture moisture, Liters waterUsed){
    std::cout << "Valve open: " << (valveState == ValveState::Open) << "\n";
    std::cout << "Moisture: " << moisture << "%\n";
    std::cout << "Water used: " << waterUsed << " L\n";
}

ExitCode runController(Moisture initialMoisture){
    Moisture moisture{initialMoisture};
    ValveState valveState{ValveState::Closed};
    OperationCount operations{0};
    Liters waterUsed{0};

    std::cout << std::boolalpha;
    while (operations < limits::maxOperations){
        int code{0};
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> code)){
            std::cout << "Input error\n";
            return ExitCode::InputError;
        }

        if (!isKnownAction(code)){
            std::cout << "Unknown action\n";
            continue;
        }

        const Action action{static_cast<Action>(code)};
        if (action == Action::Exit){
            break;
        }

        const ActionError error{validateAction(action, valveState, moisture)};
        if (error != ActionError::None){
            printActionError(error);
            continue;
        }

        valveState = nextValveState(action, valveState);
        moisture = nextMoisture(action, moisture);
        waterUsed = nextWaterUsed(action, waterUsed);
        ++operations;

        printActionResult(action);
        printTelemetry(valveState, moisture, waterUsed);
    }

    std::cout << "Operations: " << operations << "\n";
    std::cout << "Total water: " << waterUsed << " L\n";
    return ExitCode::Success;
}

int main(){
    Moisture initialMoisture{0};
    std::cout << "Moisture: ";
    if (!(std::cin >> initialMoisture)){
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (!isValidMoisture(initialMoisture)){
        std::cout << "Invalid moisture\n";
        return static_cast<int>(ExitCode::InvalidMoisture);
    }

    return static_cast<int>(runController(initialMoisture));
}
