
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
        if (!device->commandNoWaitCompletion(ProtocolStructure::Commands::encodeFilamentDetection(), 30)) {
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
        if (ProtocolStructure::SystemStatusRegister::activity != filament_activities::FILSTAT_OFF) return;

        // Comando terminato: legge il registro diagnostica per verificare quali filamenti ha trovato
        ProtocolStructure::FilamentDgnRegister::read();
        LogClass::logInFile(command_str + " - Detection Filament Completed.");

        // Log dei filamenti identificati
        if ((unsigned char)ProtocolStructure::FilamentDgnRegister::filas_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT AS DETECTED");
        }

        if ((unsigned char)ProtocolStructure::FilamentDgnRegister::filal_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT AL DETECTED");
        }

        if ((unsigned char)ProtocolStructure::FilamentDgnRegister::filbs_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT BS DETECTED");
        }

        if ((unsigned char)ProtocolStructure::FilamentDgnRegister::filbl_dgn & (unsigned char)filament_dgn_bitfield::DETECTED) {
            LogClass::logInFile(command_str + " - FILAMENT BL DETECTED");
        }

        // Verifica se la configurazione è quella corretta: da fare
        if (!((unsigned char)ProtocolStructure::FilamentDgnRegister::filal_dgn & (unsigned char)filament_dgn_bitfield::DETECTED)) {
            Notify::activate(Notify::messages::ERROR_FILAMENT_CONNECTION);
            LogClass::logInFile(command_str + " - CONFIGURED FILAMENT AL NOT DETECTED!!");
        }

        if (!((unsigned char)ProtocolStructure::FilamentDgnRegister::filas_dgn & (unsigned char)filament_dgn_bitfield::DETECTED)) {
            Notify::activate(Notify::messages::ERROR_FILAMENT_CONNECTION);
            LogClass::logInFile(command_str + " - CONFIGURED FILAMENT AS NOT DETECTED!!");
        }

        
        // Finisce quoi con il comando di lancio
        CommandsExecution::busy = false;
        CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_SUCCESS;
        CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;

        // Attiva il fuoco di default
        if (((unsigned char)ProtocolStructure::FilamentDgnRegister::filal_dgn & (unsigned char)filament_dgn_bitfield::DETECTED))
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
        if (!device->commandNoWaitCompletion(ProtocolStructure::Commands::encodeFilamentSelect(CommandsExecution::focus, CommandsExecution::warmup), 30)) {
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
        if (ProtocolStructure::SystemStatusRegister::activity == filament_activities::FILSTAT_PROCESSING) return;

        // Finisce in error
        if (ProtocolStructure::SystemStatusRegister::activity == filament_activities::FILSTAT_OFF) {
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

    System::String^ command_str = "PCB336: CommandExecutionActivateFilamentTargetSequence";

    switch (sequence) {

    case 0:

        LogClass::logInFile(command_str + " - Command Activation");

        // Invia il comando di attivazione dell'integratore
        if (!device->commandNoWaitCompletion(ProtocolStructure::Commands::encodeFilamentSetTargetCurrent(CommandsExecution::current_ma, CommandsExecution::tmo_ms), 30)) {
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
        if (ProtocolStructure::SystemStatusRegister::activity == filament_activities::FILSTAT_PROCESSING) return;

        // Finisce in error
        if (ProtocolStructure::SystemStatusRegister::activity == filament_activities::FILSTAT_OFF) {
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
void  PCB336::CommandsExecution::CommandExecutionActivateFilamentSyncSequence(void) {

}



void PCB336::runningLoop(void) {
    static bool commerr = false;
    static bool fault = false;
   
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
    ProtocolStructure::SystemStatusRegister::read();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));


    // Verifica presenza di Faults
    if (ProtocolStructure::SystemStatusRegister::fault) {

        // In fault scarica il contenuto del registro delle info i fault
        ProtocolStructure::FilamentDgnRegister::read();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        
        if (!fault) {
            Notify::activate(Notify::messages::ERROR_FILAMENT_FAULT);
            System::String^ faulstr = "PCB336: FILAMENT IN FAULT:\n\r ";

            if (ProtocolStructure::FilamentDgnRegister::filal_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "AL: High Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filal_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "AL:Low Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filal_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "AL:Max Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filal_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "AL:Open Filament Detected\n\r";

            if (ProtocolStructure::FilamentDgnRegister::filas_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "AS: High Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filas_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "AS:Low Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filas_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "AS:Max Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filas_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "AS:Open Filament Detected\n\r";

            if (ProtocolStructure::FilamentDgnRegister::filbl_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "BL: High Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filbl_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "BL:Low Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filbl_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "BL:Max Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filbl_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "BL:Open Filament Detected\n\r";

            if (ProtocolStructure::FilamentDgnRegister::filbs_dgn & (unsigned char)filament_dgn_bitfield::HIGH) faulstr += "BS: High Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filbs_dgn & (unsigned char)filament_dgn_bitfield::LOW) faulstr += "BS:Low Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filbs_dgn & (unsigned char)filament_dgn_bitfield::MAX) faulstr += "BS:Max Current Detected\n\r";
            else if (ProtocolStructure::FilamentDgnRegister::filbs_dgn & (unsigned char)filament_dgn_bitfield::OPEN) faulstr += "BS:Open Filament Detected\n\r";

            LogClass::logInFile(faulstr);

            fault = true;
        }
    }
    else {
        if (fault) {
            System::String^ faulstr = "PCB336: FILAMENT OPERATING:\n\r ";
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
