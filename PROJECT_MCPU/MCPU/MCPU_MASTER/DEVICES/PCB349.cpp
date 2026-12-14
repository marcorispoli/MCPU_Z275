
#include "PCB349.h"
#include "Notify.h"
#include <thread>
#include "gantry_global_status.h"


/// <summary>
/// \ingroup PCB349_Module_Details
/// This function manages the steps to execute the mAsmeter manual Integrator command
/// </summary>
/// 
/// The Procedure executes the following steps:
/// + Dsables the masmeter monitoring
/// + Enables the Vref if requested
/// + Sends the command to the PCB349 board
/// + Waits for the integrator status flag being cleared. 
/// + Reads back the integrated data
/// 
/// The  following parameter data will be updated:
/// + protocol.status_register.dmas_integrated;
/// + protocol.status_register.mas_integrated_time;
/// 
/// @remark the command activates the monitoring with the vref at the seqeunce completion!
/// 
/// <param name=""></param>
void PCB349::CommandsExecution::CommandExecutionManualIntegratorSequence(void) {
    static bool mas_monitoring_enable_initial;
   
    switch (sequence) {

    case 0:
        // Disabilita il monitoraggio per non interfrire con i comandi
        // e abilita/disabilita la vref se necessario
        DisableMasmeterMonitor();        
        protocol.data_register.mas_monitor_with_vref = CommandsExecution::manual_integrator_use_vref;
        device->writeDataRegister((unsigned char)ProtocolStructure::DataRegister::register_index::SYSTEM_DATA_IDX, protocol.data_register.encodeSystemDataRegister());
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        LogClass::logInFile("PCB349: CommandExecutionManualIntegratorSequence - Command Activation");

        // Invia il comando di attivazione dell'integratore
        if (!device->commandNoWaitCompletion(protocol.command.encodeActivateIntegration(CommandsExecution::manual_integrator_dmas, CommandsExecution::manual_integrator_tmo) , 30)) {
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecutionManualIntegratorSequence - Case 0 - Command Activation Failed.");
            ActivateMasmeterMonitorInternalVref();
            return;
        }

        sequence = 1;
        return;

    case 1:
        if (device->isCommandError()) {
            CommandsExecution::busy = false;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            LogClass::logInFile("PCB349: CommandExecutionManualIntegratorSequence - Case 1 - Command Activation Rejected.");
            ActivateMasmeterMonitorInternalVref();
            return;
        }


        sequence = 2;
        return;

    case 2:
        // Monitor il flag dell'a calibrazione automatica 'integrazione in corso. Quando si trova a zero l'a calibrazione è terminata l'integrazione è terminata
        // E i dati di integrazione sono disponibili sul relativo registro di stato
        if (protocol.status_register.mas_integrator_activated) return;

        // Procede con la lettura del parametro di calibrazione salvato
        protocol.status_register.decodeMasIntegratorStatusRegister(device->readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::MAS_INTEGRATOR_STATUS_IDX));
        LogClass::logInFile("PCB349: CommandExecutionManualIntegratorSequence - Command Completed: dmAs =" + protocol.status_register.dmas_integrated + ",Time(ms) = " + protocol.status_register.mas_integrated_time);

        // Finisce quoi con il comando di lancio
        CommandsExecution::busy = false;
        CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_SUCCESS;
        CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
        ActivateMasmeterMonitorInternalVref();
        return;

    }


    // Sequenza non gestita. Bug software
    CommandsExecution::busy = false;
    CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
    CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
    LogClass::logInFile("PCB349: CommandExecutionManualIntegratorSequence - Invalid Sequence Code.");
    ActivateMasmeterMonitorInternalVref();
    return;


}

/// <summary>
/// \ingroup PCB349_Module_Details
/// This function manages the steps to execute the mAsmeter automatic calibration command
/// </summary>
/// 
/// The Procedure executes the following steps:
/// + Sends the command to the PCB349 board
/// + Waits for the status flag cleared of the auto calibration. 
/// + Reads back the calibrated data parameter
/// 
/// The  following parameter data will be updated:
/// + protocol.parameter_register.calibrated_pulses;
/// + protocol.parameter_register.calibrated_anodic_current;
/// + protocol.parameter_register.calibrated_integration_time_10ms
/// 
/// see the parameter IDX = MAS_PARAM_IDX  for data details.
/// 
/// 
/// <param name=""></param>
void PCB349::CommandsExecution::CommandExecutionActivateAutoMasmeterCalibrationSequence(void) {
    switch (sequence) {

    case 0:

        LogClass::logInFile("PCB349: CommandExecutionActivateAutoMasmeterCalibrationSequence - Command Activation");

        // Invia il comando di reset fault
        if (!device->commandNoWaitCompletion(protocol.command.encodeActivateAutocalibration(), 30)) {
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecutionActivateAutoMasmeterCalibrationSequence - Case 0 - Command Activation Failed.");
            return;
        }

        sequence = 1;
        return;

    case 1:
        if (device->isCommandError()) {
            CommandsExecution::busy = false;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            LogClass::logInFile("PCB349: CommandExecutionActivateAutoMasmeterCalibrationSequence - Case 1 - Command Activation Rejected.");
            return;
        }


        sequence = 2;
        return;

    case 2:
        // Monitor il flag della calibrazione automatica in corso. Quando si trova a zero la calibrazione è terminata 
        // E i dati di calibrazione sono disponibili sul relativo parametro
        if (protocol.status_register.mas_auto_calibration_activated) return;

        // Procede con la lettura del parametro di calibrazione salvato
        protocol.parameter_register.decodeMasParamRegister(device->readParamRegister((unsigned char)ProtocolStructure::ParameterRegister::register_index::MAS_PARAM_IDX));
        LogClass::logInFile("PCB349: CommandExecutionActivateAutoMasmeterCalibrationSequence - Command Completed: Pulse =" + protocol.parameter_register.calibrated_pulses + ",Iref = " + protocol.parameter_register.calibrated_anodic_current + ",Time(10ms)=" + protocol.parameter_register.calibrated_integration_time_10ms);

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
    LogClass::logInFile("PCB349: CommandExecutionActivateAutoMasmeterCalibrationSequence - Invalid Sequence Code.");
    return;


}



/// <summary>
/// \ingroup PCB349_Module_Details
/// This function manages the steps to execute the mAsmeter manual calibration command
/// </summary>
/// 
/// The Procedure executes the following steps:
/// + Sends the command to the PCB349 board
/// + Waits for the status flag cleared of the manual calibration. 
/// + Reads back the calibrated data parameter
/// 
/// The  following parameter data will be updated:
/// + protocol.parameter_register.calibrated_pulses;
/// + protocol.parameter_register.calibrated_anodic_current;
/// + protocol.parameter_register.calibrated_integration_time_10ms
/// 
/// see the parameter IDX = MAS_PARAM_IDX  for data details.
/// 
/// 
/// <param name=""></param>
void PCB349::CommandsExecution::CommandExecutionActivateManualMasmeterCalibrationSequence(void) {
    switch (sequence) {
    
    case 0:
        
        LogClass::logInFile("PCB349: CommandExecutionActivateManualMasmeterCalibrationSequence - Command Activation");

        // Invia il comando di reset fault
        if (!device->commandNoWaitCompletion(protocol.command.encodeActivateManualcalibration(CommandsExecution::ANODE_CALIB_CURRENT), 30)) {
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecutionActivateManualMasmeterCalibrationSequence - Case 0 - Command Activation Failed.");
            return;
        }

        sequence = 1;
        return;

    case 1:
        if (device->isCommandError()) {
            CommandsExecution::busy = false;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            LogClass::logInFile("PCB349: CommandExecutionActivateManualMasmeterCalibrationSequence - Case 1 - Command Activation Rejected.");
            return;
        }


        sequence = 2;
        return;

    case 2:
        // Monitor il flag della calibrazione manuale in corso. Quando si trova a zero la calibrazione è terminata 
        // E i dati di calibrazione sono disponibili sul relativo parametro
        if (protocol.status_register.mas_manual_calibration_activated) return;

        // Procede con la lettura del parametro di calibrazione salvato
        protocol.parameter_register.decodeMasParamRegister(device->readParamRegister((unsigned char)ProtocolStructure::ParameterRegister::register_index::MAS_PARAM_IDX));
        LogClass::logInFile("PCB349: CommandExecutionActivateManualMasmeterCalibrationSequence - Command Completed: Pulse =" + protocol.parameter_register.calibrated_pulses + ",Iref = " + protocol.parameter_register.calibrated_anodic_current + ",Time(10ms)="+ protocol.parameter_register.calibrated_integration_time_10ms);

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
    LogClass::logInFile("PCB349: CommandExecutionActivateManualMasmeterCalibrationSequence - Invalid Sequence Code.");
    return;


}

/// <summary>
/// \ingroup PCB349_Module_Details
/// This function manages the steps to activate the Starter device at the expected Speed (low or High)
/// </summary>
/// 
/// The Procedure executes the following steps:
/// + In case of fault condition, executes the reset fault command;
/// + Waits for the reset fault completion (if activated);
/// + In case of a persistent fault, it  terminates.
/// + Finally the Start Rotation command is executed and the procedure terminates.
/// 
/// @remark The starter device takes seconds to drive the Anode to the expected speed level.
/// This command will not wait the activation completion but terminates as soon as the command is 
/// accepted. The actual command behavior may be further monitored with the status monitoring command
/// PCB349::StarterGetStatus()
/// 
/// @note the target Speed is stored into the CommandsExecution::HSMODE variable 
/// from the activation function PCB349::ActivateStarterDevice();
/// 
/// <param name=""></param>
void PCB349::CommandsExecution::CommandExecutionActivateStarterSequence(void) {
    switch (sequence) {
    case 0:
        // Verifica se c'è un fault in corso
        if (StarterGetStatus() != _STARTER_STATUS_t::STARTER_FAULT_STATUS) {
            sequence = 2;
            return;
        }
        
        LogClass::logInFile("PCB349: CommandExecutionActivateStarterSequence - Case 0 - Reset Fault Procedure Started");

        // Invia il comando di reset fault
        if (!device->commandNoWaitCompletion(protocol.command.encodStarterResetFaultCommand(), 30)) {
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecutionActivateStarterSequence - Case 0 - encodStarterResetFaultCommand filed.");
            return;
        }

        sequence = 1;
        return;

    case 1:
        if (device->isCommandError()) {
            CommandsExecution::busy = false;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            LogClass::logInFile("PCB349: CommandExecutionActivateStarterSequence - Case 1 - encodStarterResetFaultCommand returned error.");
            return;
        }

        // Se lo starter si trova ancora in Fault finisce qui
        if (StarterGetStatus() == _STARTER_STATUS_t::STARTER_FAULT_STATUS) {
            LogClass::logInFile("PCB349: CommandExecutionActivateStarterSequence - Case 1 - Reset Fault Failed.");
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            return;
        }

        // Attende che sia terminato il comando
        if (StarterGetStatus() == _STARTER_STATUS_t::STARTER_COMMAND_EXECUTION_STATUS) {
            return;
        }

        
        sequence = 2;
        return;

    case 2:

        // Lancia il comando di attivazione starter alla velocità richiesta
        if (CommandsExecution::HSMODE) device->commandNoWaitCompletion(protocol.command.encodStarterHsCommand(), 30);
        else device->commandNoWaitCompletion(protocol.command.encodStarterLsCommand(), 30);
    
        LogClass::logInFile("PCB349: CommandExecutionActivateStarterSequence - Command Completed.");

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
    LogClass::logInFile("PCB349: CommandExecutionActivateStarterSequence - Invalid Sequence Code.");
    return;

}


void PCB349::CommandsExecution::CommandExecution2DManualExposureSequence(void) {
    switch (sequence) {
    case 0:
        // Carica I Dati del Generatore
        if (!device->commandNoWaitCompletion(protocol.command.encodUploadGeneratorDataCommand(_EXPOSURE_PULSE_TYPE_t::EXPOSURE_MAIN_PULSE, main_pulse.dkv), 30)) {
            CommandsExecution::result.result_code = _EXPOSURE_ERRORS_t::EXPERR_COMMAND_PREPARATION;
            CommandsExecution::result.ready = true;
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - case 0 - Upload Generator Data failed");
            return;
        }
        sequence++;
        return;

    case 1:
        if (device->isCommandError()) {
            CommandsExecution::result.result_code = _EXPOSURE_ERRORS_t::EXPERR_COMMAND_REJECTED;
            CommandsExecution::result.ready = true;
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - case 1 - Upload Generator Data Command Rejected");
            return;
        }

        // Carica I Dati del Integratore
        if (!device->commandNoWaitCompletion(protocol.command.encodUploadIntegratorDataCommand(_EXPOSURE_PULSE_TYPE_t::EXPOSURE_MAIN_PULSE, main_pulse.dmas, main_pulse.tmo_ms/100), 30)) {
            CommandsExecution::result.result_code = _EXPOSURE_ERRORS_t::EXPERR_COMMAND_PREPARATION;
            CommandsExecution::result.ready = true;
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - case 1 - Upload Integrator Data failed");
            return;
        }

        sequence++;
        return;

    case 2:
        if (device->isCommandError()) {
            CommandsExecution::result.result_code = _EXPOSURE_ERRORS_t::EXPERR_COMMAND_REJECTED;
            CommandsExecution::result.ready = true;
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - case 2 - Upload Integrator Data Rejected");
            return;
        }

        // Comando di partenza
        if (!device->commandNoWaitCompletion(protocol.command.encodStartExposureCommand(mode, options), 200)) {
            CommandsExecution::result.result_code = _EXPOSURE_ERRORS_t::EXPERR_COMMAND_PREPARATION;
            CommandsExecution::result.ready = true;
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - case 2 - Start Exposure Command Failed");
            return;
        }

        sequence++;
        return;

    case 3:
        if (device->isCommandError()) {
            CommandsExecution::result.result_code = _EXPOSURE_ERRORS_t::EXPERR_COMMAND_TIMEOUT;
            CommandsExecution::result.ready = true;
            CommandsExecution::busy = false;
            CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
            CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
            LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - case 3 - Start Exposure Command Rejected");
            return;
        }

        // Esposizione terminata: si acquisisce il risultato
        CommandsExecution::result.result_code = (_EXPOSURE_ERRORS_t)device->getCommandResult0();
        LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - case 3 - Exposure Command Completed with code:" + CommandsExecution::result.result_code.ToString());

        CommandsExecution::result.ready = true;
        CommandsExecution::busy = false;
        CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_SUCCESS;
        CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
        return;
    }


    // Sequenza non gestita. Bug software
    CommandsExecution::result.result_code = _EXPOSURE_ERRORS_t::EXPERR_UNHANDLED_SEQUENCE;
    CommandsExecution::result.ready = true;
    CommandsExecution::busy = false;
    CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_ERROR;
    CommandsExecution::command_request = CommandsExecution::command_request_index::NO_COMMAND;
    LogClass::logInFile("PCB349: CommandExecution2DManualExposureSequence - Invalid Sequence Code.");
    return;
    
}

void PCB349::runningLoop(void) {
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

    // Nessuna azione in demo
    if (Gantry::isOperatingDemo()) {
        return;
    }

   
    //	Read System Status Register
    protocol.status_register.decodeSystemStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::SYSTEM_STATUS_IDX));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));


    // Monitoraggio del masmetro    
    int local_mas_monitor_error_level = 0;
    static int mas_monitor_error_level = 0;

    if (mas_monitoring_enable) {
        protocol.data_register.mas_internal_monitor = true;
        protocol.data_register.mas_monitor_with_vref = mas_monitoring_with_vref;

        // Legge il registro di monitoraggio
        protocol.status_register.decodeMasMonitorStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::MAS_MONITOR_STATUS_IDX));
        mas_monitor_detected_current = protocol.status_register.mas_anodic_current;

        // Se la modalità monitoraggio con Vref risulta attiva allora valuta l'errore percentuale
        if ((mas_monitoring_with_vref) && (protocol.status_register.mas_vref_activated)) {

            // Valutazione delle performances
            mas_monitor_error_perc = ((float)protocol.status_register.mas_anodic_current - (float)mAsMonitorIReference) * 100 / (float)mAsMonitorIReference;

            if (mas_monitor_error_perc >= mas_monitor_error_level_3) local_mas_monitor_error_level = 3;
            else if (mas_monitor_error_perc >= mas_monitor_error_level_2) local_mas_monitor_error_level = 2;
            else if (mas_monitor_error_perc >= mas_monitor_error_level_1) local_mas_monitor_error_level = 1;
            else local_mas_monitor_error_level = 0;
        }else local_mas_monitor_error_level = 0;
    }
    else
    {
        protocol.data_register.mas_internal_monitor = false;        
        local_mas_monitor_error_level = 0;
        mas_monitor_detected_current = 0;
        mas_monitor_error_perc = 0;
    }

  
    // Valuta se bisogna cambiare l'impostazione dei messaggi di errore
    if (local_mas_monitor_error_level != mas_monitor_error_level) {
        mas_monitor_error_level = local_mas_monitor_error_level;

        Notify::deactivate(Notify::messages::ERROR_MASSMETER_MALFUNCTION);
        Notify::deactivate(Notify::messages::WARNING_MASSMETER_NOT_ACCURATE);
        Notify::deactivate(Notify::messages::INFO_MASSMETER_NOT_ACCURATE);

        if (local_mas_monitor_error_level == 3) {
            Notify::activate(Notify::messages::ERROR_MASSMETER_MALFUNCTION);

        }else if (local_mas_monitor_error_level == 2) {
            Notify::activate(Notify::messages::WARNING_MASSMETER_NOT_ACCURATE);
        }else if (local_mas_monitor_error_level == 1) {
            Notify::activate(Notify::messages::INFO_MASSMETER_NOT_ACCURATE);
        }
    }
 

    // Read the INtegrator register
    //protocol.status_register.decodeMasIntegratorStatusRegister(readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::MAS_INTEGRATOR_STATUS_IDX));
    //std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Write Data Registers here
    writeDataRegister((unsigned char)ProtocolStructure::DataRegister::register_index::SYSTEM_DATA_IDX, protocol.data_register.encodeSystemDataRegister());
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

   
    // Read Starter Param Register
    protocol.parameter_register.decodeStarterParamRegister(readParamRegister((unsigned char)ProtocolStructure::ParameterRegister::register_index::STARTER_PARAM_IDX));
   

    // Command execution request here: the commands can be executed only if the Auto In/Out is disabled
    // The test commands are executed with the with delayed protocol command. So if a command complete is detected 
    // the previous in/out status shall be restored
    if (!device->isCommandCompleted()) return;
    CommandsExecution::CommandExecutionLoop();


    return;
}

void PCB349::resetLoop(void) {

    LogClass::logInFile("PCB349 (Generator) : RESET EVENT");
}

bool PCB349::configurationLoop(void) {

    LogClass::logInFile("PCB349 (Generator) : CONFIGURATION EVENT");

    return true;
}
