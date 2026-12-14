
#include "PCB336.h"
#include "Notify.h"
#include <thread>
#include "gantry_global_status.h"

void PCB336::runningLoop(void) {
    static bool commerr = false;


    // Test the communication status
    if (commerr != isCommunicationError()) {
        commerr = isCommunicationError();
        if (isCommunicationError()) {
            Notify::activate(Notify::messages::ERROR_PCB334_COMMUNICATION_ERROR);
        }
        else {
            Notify::deactivate(Notify::messages::ERROR_PCB334_COMMUNICATION_ERROR);
        }
        error_count = 0;
    }

    // In Demo mode Only the Display works
    if (Gantry::isOperatingDemo()) {
        return;
    }

    //	Read System Status Register
    protocol.status_register.decodeSystemStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::SYSTEM_STATUS_IDX));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    protocol.status_register.decodeMonitorStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_MONITOR_IDX));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    protocol.status_register.decodeDgnStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_DGN_IDX));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Command execution request here: the commands can be executed only if the Auto In/Out is disabled
    // The test commands are executed with the with delayed protocol command. So if a command complete is detected 
    // the previous in/out status shall be restored
    if (!device->isCommandCompleted()) return;
    CommandsExecution::CommandExecutionLoop();

    return;
}


void PCB336::resetLoop(void) {

    LogClass::logInFile("PCB336 (Filament) : RESET EVENT");
}

bool PCB336::configurationLoop(void) {

    LogClass::logInFile("PCB336(Filament) : CONFIGURATION EVENT");

    return true;
}
