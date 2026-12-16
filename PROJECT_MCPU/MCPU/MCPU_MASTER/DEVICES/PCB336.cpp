
#include "PCB336.h"
#include "Notify.h"
#include <thread>
#include "gantry_global_status.h"

void  PCB336::CommandsExecution::CommandExecutionActivateFilamentDetectionSequence(void) {
    System::String^ command_str = "PCB336: CommandExecutionActivateFilamentDetectionSequence";

    switch (sequence) {

    case 0:
    
        LogClass::logInFile(command_str + " - Command Activation");

        // Invia il comando di attivazione dell'integratore
        if (!device->commandNoWaitCompletion(protocol.command.encodeFilamentDetection(), 30)) {
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile(command_str + " - Case 0 - Command Activation Failed.");
            return;
        }

        sequence = 1;
        return;

    case 1:
        if (device->isCommandError()) {
            CommandsExecution::busy = false;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            LogClass::logInFile(command_str + " - Case 1 - Command Activation Rejected.");
            return;
        }

        sequence = 2;
        return;

    case 2:
        // Attende il completamento del comando Detection che finisce con i filamenti in OFF
        if (protocol.status_register.activity != filament_activities::FILSTAT_OFF) return;

        // Comando terminato: legge il registro diagnostica per verificare quali filamenti ha trovato

        protocol.status_register.decodeDgnStatusRegister(device->readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_DGN_IDX));

        LogClass::logInFile(command_str + " - Detection Filament Completed.");

        // Log dei filamenti identificati
        if ((unsigned char)protocol.status_register.filas_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT AS DETECTED");
        }

        if ((unsigned char)protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT AL DETECTED");
        }

        if ((unsigned char)protocol.status_register.filbs_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT BS DETECTED");
        }

        if ((unsigned char)protocol.status_register.filbl_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT BL DETECTED");
        }

        // Verifica se la configurazione è quella corretta: da fare
        if (!((unsigned char)protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::DETECTED)) {
            Notify::activate(Notify::messages::ERROR_FILAMENT_MISSING);
            LogClass::logInFile(command_str + " - CONFIGURED FILAMENT AL NOT DETECTED!!");
        }

        if (!((unsigned char)protocol.status_register.filas_dgn & (unsigned char)filament_dgn_bitfield::DETECTED)) {
            Notify::activate(Notify::messages::ERROR_FILAMENT_MISSING);
            LogClass::logInFile(command_str + " - CONFIGURED FILAMENT AS NOT DETECTED!!");
        }

        
        // Finisce quoi con il comando di lancio
        CommandsExecution::busy = false;
        CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_SUCCESS;
        CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;

        // Attiva il fuoco di default
        if (((unsigned char)protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::DETECTED))
            LogClass::logInFile(command_str + " - FILAMENT AL SELECTED AS DEFAULT!!");
            ActivateFilamentSelection(filament_selection::FILAMENT_AL, true);
        return;
    }


    // Sequenza non gestita. Bug software
    CommandsExecution::busy = false;
    CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
    CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
    LogClass::logInFile("PCB336: CommandExecutionActivateFilamentDetectionSequence - Invalid Sequence Code.");
    return;

}
void  PCB336::CommandsExecution::CommandExecutionActivateFilamentSelectionSequence(void) {
    System::String^ command_str = "PCB336: CommandExecutionActivateFilamentSelectionSequence";

    switch (sequence) {

    case 0:

        LogClass::logInFile(command_str + " - Command Activation");

        // Invia il comando di attivazione dell'integratore
        if (!device->commandNoWaitCompletion(protocol.command.encodeFilamentSelect(CommandsExecution::focus, CommandsExecution::warmup), 30)) {
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile(command_str + " - Case 0 - Command Activation Failed.");
            return;
        }

        sequence = 1;
        return;

    case 1:
        if (device->isCommandError()) {
            CommandsExecution::busy = false;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            LogClass::logInFile(command_str + " - Case 1 - Command Activation Rejected.");
            return;
        }

        sequence = 2;
        return;

    case 2:
        if (protocol.status_register.activity == filament_activities::FILSTAT_PROCESSING) return;

        // Finisce in error
        if (protocol.status_register.activity == filament_activities::FILSTAT_OFF) {
            CommandsExecution::busy = false;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            LogClass::logInFile(command_str + " - Case 2 - Activation failed.");
            return;

        }

        LogClass::logInFile(command_str + " - Filment Activated.");


        // Finisce quoi con il comando di lancio
        CommandsExecution::busy = false;
        CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_SUCCESS;
        CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
        return;
    }


    // Sequenza non gestita. Bug software
    CommandsExecution::busy = false;
    CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
    CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
    LogClass::logInFile(command_str + " - Invalid Sequence Code.");
    return;

}

void  PCB336::CommandsExecution::CommandExecutionActivateFilamentTargetSequence(void) {

}
void  PCB336::CommandsExecution::CommandExecutionActivateFilamentSyncSequence(void) {

}



void PCB336::runningLoop(void) {
    static bool commerr = false;
    static bool fault = false;
    static unsigned short ifil = 0;
    static unsigned short vfil = 0;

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
    //protocol.status_register.decodeDgnStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_DGN_IDX));
    //std::this_thread::sleep_for(std::chrono::milliseconds(10));

    if (protocol.status_register.monitor_ifil < 100) protocol.status_register.monitor_ifil = 0;
    if (protocol.status_register.monitor_vfil < 100) protocol.status_register.monitor_vfil = 0;

    if ((ifil > protocol.status_register.monitor_ifil + 100) || (ifil < protocol.status_register.monitor_ifil - 100)) {
        ifil = protocol.status_register.monitor_ifil;
        LogClass::logInFile("IFIL:" + ifil.ToString());
    }
    if ((vfil > protocol.status_register.monitor_vfil + 100) || (vfil < protocol.status_register.monitor_vfil - 100)) {
        vfil = protocol.status_register.monitor_vfil;
        LogClass::logInFile("VFIL:" + vfil.ToString());
    }

    // Verifica presenza di Faults
    if (protocol.status_register.fault) {

        // In fault scarica il contenuto del registro delle info i fault
        protocol.status_register.decodeDgnStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_DGN_IDX));
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        
        if (!fault) {
            Notify::activate(Notify::messages::ERROR_FILAMENT_FAULT);

            // Log della condizione di fault rilevata            
            if (protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::FAULT) {
                System::String^ faulstr = "PCB336: FILAMENT AL IN FAULT: ";
                if (protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "High Current Detected";
                else if (protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "Low Current Detected";
                else if (protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "Max Current Detected";
                else if (protocol.status_register.filal_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "Open Filament Detected";
                LogClass::logInFile(faulstr);
            }
            if (protocol.status_register.filas_dgn & (unsigned char)filament_dgn_bitfield::FAULT) {
                System::String^ faulstr = "PCB336: FILAMENT AS IN FAULT: ";
                if (protocol.status_register.filas_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "High Current Detected";
                else if (protocol.status_register.filas_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "Low Current Detected";
                else if (protocol.status_register.filas_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "Max Current Detected";
                else if (protocol.status_register.filas_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "Open Filament Detected";
                LogClass::logInFile(faulstr);
            }
            if (protocol.status_register.filbl_dgn & (unsigned char)filament_dgn_bitfield::FAULT) {
                System::String^ faulstr = "PCB336: FILAMENT BL IN FAULT: ";
                if (protocol.status_register.filbl_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "High Current Detected";
                else if (protocol.status_register.filbl_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "Low Current Detected";
                else if (protocol.status_register.filbl_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "Max Current Detected";
                else if (protocol.status_register.filbl_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "Open Filament Detected";
                LogClass::logInFile(faulstr);
            }
            if (protocol.status_register.filbs_dgn & (unsigned char)filament_dgn_bitfield::FAULT) {
                System::String^ faulstr = "PCB336: FILAMENT BS IN FAULT: ";
                if (protocol.status_register.filbs_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "High Current Detected";
                else if (protocol.status_register.filbs_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "Low Current Detected";
                else if (protocol.status_register.filbs_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "Max Current Detected";
                else if (protocol.status_register.filbs_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "Open Filament Detected";
                LogClass::logInFile(faulstr);
            }

            fault = true;
        }
    }
    else {
        if (fault) {
            Notify::deactivate(Notify::messages::ERROR_FILAMENT_FAULT);
            fault = false;
        }
    }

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
    System::String^ command_str = "PCB336: configurationLoop";
   
    LogClass::logInFile(command_str + "- CONFIGURATION EVENT ");

    // Al termine del loop di configurazione viene lanciata l'auto detection del filamento
    if(!ActivateFilamentDetection()) LogClass::logInFile(command_str + "- FILAMENT DETECTION COMMAND FAILED! ");

    return true;
}
