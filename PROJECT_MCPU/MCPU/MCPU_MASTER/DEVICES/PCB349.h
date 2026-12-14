#pragma once
#include "CanDeviceProtocol.h"
#include "Log.h"

/**
* \defgroup PCB349_Module_Details PCB349 Module Implementation Details
* \ingroup PCB349_Module
* 
* This section describes the inner module functionning at the unit level.
* 
*/

/**
* \defgroup PCB349_Module_Function_Interface PCB349 Module Function Interface
* \ingroup PCB349_Module
* This section describes the function that can be used internally to the MCPU software from other modules
* 
*/

/**
* \defgroup PCB349_Module_Data_Interface PCB349 Module Data Structures
* \ingroup PCB349_Module
* 
* This section describes the data structures that can be used internally to the MCPU software from other modules
*/

/// <summary>
/// \defgroup PCB349_Module PCB349 Module Description
/// 
/// # Overview
/// This module implements the data struct and functions to control the PCB349 board,
/// in charg of the x-ray generation.
/// 
/// This module implements the following features:
/// + Control the Anode Starter;
/// + Control the mAs meter;
/// + Activate the four basic exposure sequences:
///		+ Manual 2D exposure;
///		+ AEC 2D Exposure;
///		+ Manual 3D exposure;
///		+ AEC 3D Exposure;
/// + Control the board internal status and diagnostic.
/// 
/// # Module Command Sequence Control
/// 
/// This module provides several methods to activate the module functions.
/// Most of those methods takes time to be completed. 
/// 
/// The module provides a dedicated method to check the current command execution status:
/// + PCB349::GetCommandSequenceStatus();
/// 
/// This method returns several codes (see PCB349::CommandsExecution::sequence_activation_status for reference) 
/// 
/// @remark if a procedure is executing no other command can be executed (busy condition) 
/// @remark the result of a command may be a data content or not. See the command desription for details.
/// 
/// # High Speed Starter Control
/// 
/// ## Manual Activation/Stop rotation
/// 
/// Although the starter is automatically activated to the proper target
/// speed during the exposure sequence (see further section), however 
/// it may be manually activated manually for test or in case an early 
/// activation may be optimal for timing.
/// 
/// This module implements dedicated commands to manually control the Anode rotation:
/// + PCB349::ActivateStarterDevice(): this is the activation procedure (to high or low speed)
/// + PCB349::StopStarterDevice(): this is the procedure to stop the current rotation.
/// 
/// See the section **Activation Rules** for details related to the rotation rules
/// 
/// The procedure executes the following steps:
/// 
/// + Test if the starter device should be in fault condition. In that case 
/// the procedure will try to reset the fault condition first.
/// 
/// + The procedure will send the proper can protocol command to the device
/// to start the anode rotation at the expected speed (low speed or high speed)
/// 
/// + When the command is acknowledged by the Device, the activation step terminates.
/// 
/// @remark this procedure terminates when the starter device starts launching. 
/// In case the device should fail in launching the anode, a fault condition will be 
/// signaled and in this case an error message will be ativated on the GUI interface.
/// 
/// See the section **Activity monitoring** for the methods to monitor the actual starter device status.
/// 
/// ## Starter Auto Activation in Exposure mode
/// 
/// The PCB349 board firmware automatically starts the Starter at the requested rotation speed.
/// 
/// The target speed is passed as an option in the exposure procedure activation. (see the **Activation Rules** section for details).
/// 
/// If the activation should fail the exposure procedure will abort in error condition.
/// 
/// In case the Starter should already running, the exposure procedure will only 
/// test the speed level before to proceed with the exposure. If the speed level should not 
/// be detected in a given time, the exposure terminates in error condition.
/// 
/// See the **Exposure Activation** section and the **Activation Rules** section for details.
/// 
/// ## Starter Keeping Running Timer 
/// 
/// The PCB349 board keeps the current Anode rotation for at least 3 minutes.
/// This timer prevents to stress the Tube bearings due to continuing 
/// accelerations. The keeping timer is auto restored after every starter activation command
/// or every exposure activation command.
/// 
/// The module however provides a command to manually reset this timer:
/// + PCB349::ResetStarterTimeout();
/// 
/// ## Starter Activation Rules
/// 
/// The starter activation follow the following rules:
/// 
/// + The Starter cannot be activated if a Fault condition should be present. However
/// the Activation sequence, before to start the device, try to reset itself a pending fault.
/// @remark in case of fault condition the PCB349::ResetStarterDeviceFault() may be called 
/// alone to remove the fault condition.
/// 
/// + The Starter rotation automatically terminates (Stop) after 3 minutes from the last 
/// activation command or exposure activation command.
/// @remark any activation command or exposure activation command will reset the internal timer.
/// 
/// + The starter cannot be set to low speed when executiing an high speed rotation.
/// The only method to force a low speed rotation from an high speed rotation is to stop the rotation first
/// (command PCB349::StopStarterDevice())
/// @remark in the case of low speed request, the command success even if the speed will remain to high speed.
/// The high speed rotation is a better condition than the low speed rotation so 
/// it is acceptable to have a high speed rotation forced when the low may be succifient.
/// The reason to prevent the low speed activation during an high speed rotation is to save 
/// the Tube bearing life.
/// 
/// + The High speed rotation is automatically set when:
///		+ A 3D exposure should be activated;
///		+ A Small Focus should be activated;
///		+ A 2D manual exposure with mAS greater then 400 mAs.
/// 
/// 
/// ## Starter Activity Monitoring
/// 
/// The current starter activation status is requested by this module 
/// reading the Status Register address = SYSTEM_STATUS_IDX.
/// 
/// The status cab be on of the followings: (see \ref PCB349::_STARTER_STATUS_t)
/// + COMMAND EXECUTING NODE: the starter is executing a command;
/// + STARTER IN STOP: the stop command has been executed;
/// + STARER IN HS: the starter is currently rotating in high speed mode
/// + STARER IN LS: the starter is currently rotating in low speed mode
/// + STARER IN FAULT: the starter is in fault condition
/// 
/// Any internal MCPU module can get the current Starter internal status 
/// calling the PCB349::StarterGetStatus() function.
/// 
/// # mAsmeter Device
/// 
/// ## Overview 
/// 
/// The PCB349 board implements an internal circuit that integrates 
/// the external Anodic current to provide the mAs requested in an exposure.
/// 
/// The Anodic current is sensed by an external 10 ohm resistor hence, actually,
/// the circuit transorms the voltage sensed input to pulses: the microcontroller 
/// of the PCB349 board will count the pulses in a given time to calculate the 
/// effective mAs.
/// 
/// The module implements an internal voltage reference of 2.04V equivalent to 204mA of anodic current:
/// this reference is used to monitor and calibrate the performances of the mAsmeter during the idle time.
/// 
/// @remark the board is initialized with typical calibration values: the System should 
/// fine calibrate the mAsmeter almost ones after installation and constantly monitor the 
/// current calibrated values to prevent the performances derating during the time. 
/// 
/// ## Calibration Procedure
/// 
/// ### Basic Concepts
/// 
/// The masmeter is calibrated comparing the apparent anodic current with the effective flowing anodic current.
/// 
/// The apparent anodic current is the one calculated by the masmeter, Dividing the integrated pulses with the integration 
/// time period. 
/// 
/// The Calibration process will stores the Pulses, the time period and the nominal current used to calibrate the masmeter. 
/// Out of the calibration process, the masmeter will use those parameters to evaluate the anodic current flowing and to calculate 
/// the pulses to be counted for an exposure requiring a given mAs.
/// 
/// ### Manual Calibration Procedure (most accurate calibration)
/// 
/// In the manual calibration procedure, an external known anodic current (or equivalent voltage on the mAsmeter input)
/// is applied. When the manual calibration commmand is sent to the PCB349 board, the board integrates the 
/// pulses in a predefined time period. The calibration parameters then will be stored.
/// 
/// This process is the most accurate method because calibrates all the input chain. 
/// 
/// @note the most accurate solution is to let the anodic reference current flowing on the masmeter sensing resistor (on the generator tank assembly):
/// this actually calibrates also the resistor tollerances.
/// 
/// This Module provides a dedicate function to execute such calibration:
/// + PCB349::ActivateManualMasmeterCalibration().
/// 
/// The result of the calibrated data will be download from the board locally in the 
/// proper module parameter. See the Module Can Bus register for details
/// 
/// @remark the operator shall apply the external reference voltage (or current) 
/// before to start the command execution.
/// 
/// ### Auto Calibration Procedure
/// 
/// The Auto calibration procedure is the most reliable and faster calibration method.
/// In the auto calibration mode, an internal votage reference of 2.04 volt is applied 
/// to the masmeter input path, simulating a 204mA of external anodic current.
/// 
/// @note to execute this calibration there is no need of any manual intervention hence 
/// it can be operated in every moment without interacting with the Gantry internal devices.
/// 
/// @remark this calibration is more accurate in term of precision voltage reference. However, 
/// the reference voltage is applied internally in the input path and it cannot take in care the tollerance of the 
/// sensing input resistor (10 ohm external).
/// 
/// This Module provides a dedicate function to execute such calibration:
/// + PCB349::ActivateAutoMasmeterCalibration().
/// 
/// The result of the calibrated data will be downloaded from the board locally in the 
/// proper module parameter. See the Module Can Bus register for details
///
/// ## Masmeter monitoring
/// 
/// The Module implements two type of masmeter performance monitoring:
/// + the monitoring with internal voltage reference (default method);
/// + the monitoring with external reference (for service or debug);
/// 
/// The Module activates the monitoring with the internal Voltage reference 
/// always in operating mode. However, for service and test purposes,
/// it allows to activate the monitoring with an external reference.
/// 
/// The Module provides the following activating methods:
/// + PCB349::DisableMasmeterMonitor(): this function disables the monitoring;
/// + PCB349::ActivateMasmeterMonitorInternalVref(): this function enables the monitoring with the internal vref;
/// + PCB349::ActivateMasmeterMonitorExternalVref(): this function enables the monitoring with the external vref;
/// 
/// The monitoring results can be accessed with the following methods:
/// + PCB349::GetMasmeterMonitorError() : this method returns the calculated error in percentage respect the reference current (204mA)
/// + PCB349::GetMasmeterMonitorCurrent() : this method returns the detected current (either internal or externally generated)
/// 
/// @remark Disabling the Monitoring or activating the External reference monitoring will activate a  System Warning: Notify::messages::WARNING_MASSMETER_MONITORING_MOMENTARY_DISABLED.
/// This message will prevent the activation of any Exposure sequence!
/// 
/// 
/// @note activating the monitoring with internal voltage reference, the module 
/// may generate warnings or alarms that may prevent the exposure sequence activation. 
/// 
/// ### Monitoring with internal voltage reference 
/// 
/// The module periodically controls the calibration accuracy, activating the internal reference voltage 
/// of the masmeter device and reading back the monitored anodic current. 
/// 
/// If the monitored anodic current should equals to 204mA (equivalent to the 2.04 Vref)  
/// it means that the masmeter is properly working.
/// 
/// The module calculates the error in percentage respect the nominal anodic current. 
/// + In case the calculated error should exceeds 2%, a system Notify::messages::INFO_MASSMETER_NOT_ACCURATE is activated;
/// + In case the calculated error should exceeds 5%, a system Notify::messages::WARNING_MASSMETER_NOT_ACCURATE is activated;
/// + In case the calculated error should exceeds 10%, a system Notify::messages::ERROR_MASSMETER_MALFUNCTION is activated;
/// 
/// @remark In case of Warning or Error activated messages, the exposure sequence will not be enabled.
/// 
/// @warning the error in percentage of the calculated anodic current will correspond 
/// to the error in the mAs computing and hence in the released dose to the patient!
///
/// ### Monitoring with external voltage reference 
/// 
/// This monitoring should be reserved for service purpose.
/// 
/// The module activates the monitoring of the anodic current but without activating 
/// the voltage reference. 
/// 
/// The service operator may connect an external voltage reference to the masmeter input or 
/// may let flow a current in the masmeter sens resistor. 
/// 
/// The detected anodic current will be available for evaluation.
/// 
/// @remark A System Warning message will be activated: Notify::messages::WARNING_MASSMETER_MONITORING_MOMENTARY_DISABLED. 
/// This message will prevent the activation of any Exposure sequence!
///  
/// ## Integrator 
/// 
/// The mAsmeter device handles an Integrator unit that is used to integrate the mAs during the exposure sequence.
/// 
/// The integrator is mainly used by the PCB349 board directly and is not strictly necessary to interact externally with it.
/// 
/// However, as a test purpose, this module implements a special command to activate the integratore in standalone mode,
/// to test the correct functioning:
/// + PCB349::ActivateIntegrator();
/// 
/// This function activate the integrator with a target mAs and a timeout. The command can 
/// activate the internal Vref or not, In the latter case the integrator will integrate an external applied 
/// current (or equivalent voltage).
/// 
/// @remark when the command completes automatically the monitoring with the use of the vref will be activated.
/// 
/// 
/// # Exposure Activation
/// 
/// # Diagnostic Control
/// 
/// 
/// 
/// </summary>
ref class PCB349 : public CanDeviceProtocol
{

public:
	
	literal  unsigned char mAsMonitorIReference = 204; //!< This is the equivalent anodic current (mA) of the internal voltage reference
	literal  float mas_monitor_error_level_1 = 3; //!< This is the mas monitor INFO activation level
	literal  float mas_monitor_error_level_2 = 5; //!< This is the mas monitor WARNING activation level
	literal  float mas_monitor_error_level_3 = 10; //!< This is the mas monitor ERROR activation level


	/// <summary>
	/// \ingroup PCB349_Module_Data_Interface
	/// This is the Starter Current Status enumeration structure.
	/// 
	/// The Protocol Status Register (SYSTEM_STATUS_IDX) 
	/// provides the current Starter Activation Status in the PCB349 board.
	/// 
	/// </summary>
	enum class _STARTER_STATUS_t {
		STARTER_COMMAND_EXECUTION_STATUS = 0, //!< A command is executing (not yet completed))
		STARTER_STOP_STATUS = 1,    //!< A Stop command is successfully completed
		STARTER_RUN_HS_STATUS = 2,  //!< A High Speed rotation command is successfully completed
		STARTER_RUN_LS_STATUS = 3,  //!< A Low Speed rotation command is successfully completed
		STARTER_FAULT_STATUS = 4,   //!< The Module is in Fault condition.
	};


	enum class _EXPOSURE_MODE_t {
		EXPOSURE_2D_MANUAL = 0,
		EXPOSURE_2D_AEC = 1,
		EXPOSURE_3D_MANUAL = 2,
		EXPOSURE_3D_AEC = 3,
		EXPOSURE_INVALID,

	};

	enum class _EXPOSURE_OPTIONS_t {
		EXPOPT_USE_GRID = 0x1,//!< The Exposure uses the Grid device
		EXPOPT_USE_DETECTOR = 0x2,//!< The Exposure uses the Detector sichronization signals
		EXPOPT_USE_HS_STARTER = 0x4, //!< The Exposure activates the High Speed rotation
		EXPOPT_USE_FILAMENT_SYNC = 0x8, //!< The Exposure module uses the SYNC digital signals to activate the Filament current
		EXPOPT_TIMEOUT_ADMITTED = 0x10, //!< This option allows the exposure to terminates in timeout without generating an error condition
	};

	enum class  _EXPOSURE_PULSE_TYPE_t {
		EXPOSURE_PRE_PULSE = 0, //!< Definition of the PRE PULSE code in the sequence
		EXPOSURE_MAIN_PULSE = 1, //!< Definition of the MAIN PULSE code in the sequence
		EXPOSURE_TOMO_PULSE = 2,//!< Definition of the TOMO PULSE code in the sequence
	};

	enum class _EXPOSURE_ERRORS_t {
		
		// Sezione errori di protocollo
		EXPERR_NONE = 0,
		EXPERR_BUTTON_RELEASE,  //!< The X-Ray enable input signal is early released
		EXPERR_STARTER_BUSY,    //!< The Starer cannot complete a previous execution command
		EXPERR_STARTER_FAULT,   //!< The Starer is in Fault condition
		EXPERR_STARTER_CMD_FAULT,   //!< The Starter Command Call failed 
		EXPERR_STARTER_TMO,     //!< The Starer cannot reach the expected speed in the expected time
		EXPERR_FILAMENT_TMO,    //!< The Filament didn't activated the focus in the expected time
		EXPERR_EXPWIN_TMO,      //!< Timeout waiting the Exposure Window from the Detector
		EXPERR_INTEGRATOR_TMO,  //!< Timeout Integrator 

		// In coda si aggiungono gli errori interni nella gestione della sequenza
		EXPERR_COMMAND_PREPARATION, //!< Error during command preparation (upload data)
		EXPERR_COMMAND_REJECTED,    //!< The Device has rejected a command of the seqeunce (see the application log)
		EXPERR_COMMAND_TIMEOUT,		//!< Error waiting the command execution
		EXPERR_UNHANDLED_SEQUENCE,		//!< Bug software: a sequence number not handled !

	};


	/// <summary>
	/// This class implement the protocol data structure as described in the protocol specification.
	/// </summary>
	ref class ProtocolStructure {
	public:

		ref class StatusRegister {
		public:

			enum class register_index {
				SYSTEM_STATUS_IDX = 0, //!< This is the System general data status register 
				MAS_MONITOR_STATUS_IDX = 1, //!< This is the mAs test related status register
				MAS_INTEGRATOR_STATUS_IDX = 2, //!< This register provides the last integration result
				EXPOSURE_RESULT_INFO_IDX = 3, //!< This register provides the last exposure resulting iinformation
				EXPOSURE_RESULT_PRE_IDX = 4, //!< This register provides the last exposed pre pulse (if present)  (time and mAs)
				EXPOSURE_RESULT_PULSE_IDX = 5, //!< This register provides the last exposed pulse data (if present) (time and mAs)  
				EXPOSURE_RESULT_TOMO_PULSE_IDX = 6, //!< This register provides the last exposed tomo pulse data (if present) (time and mAs)            
				NUM_REGISTERS
			};


			static bool decodeSystemStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;

				// mAsmeter related bits
				mas_monitor_activated = (sys->d0 & 0x1) ? true : false;
				mas_vref_activated = (sys->d0 & 0x2) ? true : false;
				mas_auto_calibration_activated = (sys->d0 & 0x4) ? true : false;
				mas_manual_calibration_activated = (sys->d0 & 0x8) ? true : false;
				mas_integrator_activated = (sys->d0 & 0x10) ? true : false;

				// Starter Related Bits
				starter_status = (sys->d1 & 0x7);
				starter_fault_input = (sys->d1 & 0x8) ? true : false;
				starter_speed_ok_input = (sys->d1 & 0x10) ? true : false;
				starter_free_mode_output = (sys->d1 & 0x20) ? true : false;
				starter_speed_mode_output = (sys->d1 & 0x40) ? true : false;
				starter_run_mode_output = (sys->d1 & 0x80) ? true : false;

				// Exposure related bits
				exposure_activated = (sys->d2 & 0x01) ? true : false;
				exposure_request_aec = (sys->d2 & 0x2) ? true : false;
				exposure_completed = (sys->d2 & 0x4) ? true : false;

				return true;
			}

			Register^ encodeSystemStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				// Byte 0 of the register
				sys->d0 = 0;
				if (mas_monitor_activated) sys->d0 |= 1;
				if (mas_vref_activated) sys->d0 |= 2;
				if (mas_auto_calibration_activated) sys->d0 |= 4;
				if (mas_manual_calibration_activated) sys->d0 |= 8;
				if (mas_integrator_activated) sys->d0 |= 10;
				

				sys->d1 = starter_status & 0x7;
				if (starter_fault_input) sys->d1 |= 0x8;
				if (starter_speed_ok_input) sys->d1 |= 0x10;
				if (starter_free_mode_output) sys->d1 |= 0x20;
				if (starter_speed_mode_output) sys->d1 |= 0x40;
				if (starter_run_mode_output) sys->d1 |= 0x80;

				sys->d2 = 0;
				if (exposure_activated) sys->d2 |= 0x1;
				if (exposure_request_aec) sys->d2 |= 0x2;
				if (exposure_completed) sys->d2 |= 0x4;

				sys->d3 = 0;

				// Returns the formatted register
				return sys;
			}


			static bool decodeMasMonitorStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;
				mas_anodic_current = (unsigned short)sys->d0 + (unsigned short)256 * sys->d1;
				mas_counts = (unsigned short)sys->d2 + (unsigned short)256 * sys->d3;

				return true;
			}

			Register^ encodeMasMonitorStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;


				sys->d0 = mas_anodic_current;
				sys->d1 = mas_anodic_current >> 8;

				sys->d2 = mas_counts;
				sys->d3 = mas_counts >> 8;


				// Returns the formatted register
				return sys;
			}


			static bool decodeMasIntegratorStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;
				dmas_integrated = (unsigned short)sys->d0 + (unsigned short)256 * sys->d1;
				mas_integrated_time = (unsigned short)sys->d2 + (unsigned short)256 * sys->d3;

				return true;
			}

			Register^ encodeMasIntegratorStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;


				sys->d0 = dmas_integrated;
				sys->d1 = dmas_integrated >> 8;

				sys->d2 = mas_integrated_time;
				sys->d3 = mas_integrated_time >> 8;


				// Returns the formatted register
				return sys;
			}


			static bool decodeExposureResultInfoRegister(Register^ sys) {
				if (sys == nullptr) return false;

				exposure_info_executed_mode = (unsigned char)sys->d0;
				exposure_info_executed_code = (unsigned char)sys->d1;

				exposure_info_pre_pulse = (sys->d2 & 0x1);
				exposure_info_main_pulse = (sys->d2 & 0x2);
				exposure_info_tomo_pulse = (sys->d2 & 0x4);
				return true;
			}

			Register^ encodeExposureResultInfoRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;


				sys->d0 = exposure_info_executed_mode;
				sys->d1 = exposure_info_executed_code;

				sys->d2 = 0;
				if (exposure_info_pre_pulse) sys->d2 |= 0x1;
				if (exposure_info_main_pulse) sys->d2 |= 0x2;
				if (exposure_info_tomo_pulse) sys->d2 |= 0x4;


				// Returns the formatted register
				return sys;
			}


			static bool decodeExposureResultPreRegister(Register^ sys) {
				if (sys == nullptr) return false;

				integrated_dmas_pre = ((unsigned short)sys->d0 + 256 * (unsigned short)sys->d1);
				integrated_time_pre = ((unsigned short)sys->d2 + 256 * (unsigned short)sys->d3);

				return true;
			}

			Register^ encodeExposureResultPreRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;


				sys->d0 = (unsigned char)(integrated_dmas_pre);
				sys->d1 = (unsigned char)(integrated_dmas_pre >> 8);

				sys->d2 = (unsigned char)(integrated_time_pre);
				sys->d3 = (unsigned char)(integrated_time_pre >> 8);

				// Returns the formatted register
				return sys;
			}


			static bool decodeExposureResultMainRegister(Register^ sys) {
				if (sys == nullptr) return false;

				integrated_dmas_main_pulse = ((unsigned short)sys->d0 + 256 * (unsigned short)sys->d1);
				integrated_time_main_pulse = ((unsigned short)sys->d2 + 256 * (unsigned short)sys->d3);

				return true;
			}

			Register^ encodeExposureResultMainRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;


				sys->d0 = (unsigned char)(integrated_dmas_main_pulse);
				sys->d1 = (unsigned char)(integrated_dmas_main_pulse >> 8);

				sys->d2 = (unsigned char)(integrated_time_main_pulse);
				sys->d3 = (unsigned char)(integrated_time_main_pulse >> 8);

				// Returns the formatted register
				return sys;
			}


			static bool decodeExposureResultTomoRegister(Register^ sys) {
				if (sys == nullptr) return false;

				integrated_dmas_tomo = ((unsigned short)sys->d0 + 256 * (unsigned short)sys->d1);
				integrated_time_tomo = ((unsigned short)sys->d2 + 256 * (unsigned short)sys->d3);

				return true;
			}

			Register^ encodeExposureResultTomoRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;


				sys->d0 = (unsigned char)(integrated_dmas_tomo);
				sys->d1 = (unsigned char)(integrated_dmas_tomo >> 8);

				sys->d2 = (unsigned char)(integrated_time_tomo);
				sys->d3 = (unsigned char)(integrated_time_tomo >> 8);

				// Returns the formatted register
				return sys;
			}


			// mAsmeter related parameters
			static bool	mas_monitor_activated = false;
			static bool	mas_vref_activated = false;
			static bool	mas_auto_calibration_activated = false;
			static bool	mas_manual_calibration_activated = false;
			static bool	mas_integrator_activated = false;
			static unsigned short  mas_anodic_current = 0;
			static unsigned short  mas_counts = 0;
			static unsigned short  dmas_integrated = 0;
			static unsigned short  mas_integrated_time = 0;

			// Starter related parametrs
			static unsigned char starter_status;             //!< This is the current status of the Starter module (see \ref _STARTER_STATUS)
			static bool starter_fault_input;                 //!< This is the status of the starter hardware fault input
			static bool starter_speed_ok_input;              //!< This is the status of the starter hardware speed ok input
			static bool starter_free_mode_output;            //!< This is the status of the starter hardware free mode output
			static bool starter_speed_mode_output;           //!< This is the status of the starter hardware speed mode output
			static bool starter_run_mode_output;             //!< This is the status of the starter hardware run mode output

			// Exposure Related fields
			static bool exposure_activated;                  //!< The Exposure sequence is running
			static bool exposure_request_aec;                         //!< Waiting for the AEC data
			static bool exposure_completed;                  //!< The whole Exposure sequence is completed

			// Exposure Result Info Data
			static unsigned char exposure_info_executed_mode;       //!< This is the exposure mode
			static unsigned char exposure_info_executed_code;       //!< This is the resulting code
			static bool exposure_info_pre_pulse;			 //!< The Pre pulse has been executed in this exposure
			static bool exposure_info_main_pulse;			 //!< The 2D Main pulse has been executed in this exposure
			static bool exposure_info_tomo_pulse;			 //!< The 3D Pulses have been executed in this exposure

			// Exposure Result Pre Pulse
			static unsigned short integrated_dmas_pre;    //!< This is the total integrated mAs in 0.1 mAs units
			static unsigned short  integrated_time_pre;    //!< This is the time measured for the integration in ms 

			// Exposure Result Main Pulse
			static unsigned short integrated_dmas_main_pulse;    //!< This is the total integrated mAs in 0.1 mAs units
			static unsigned short  integrated_time_main_pulse;    //!< This is the time measured for the integration in ms 

			// Exposure Result Tomo Pulse
			static unsigned short integrated_dmas_tomo;    //!< This is the total integrated mAs in 0.1 mAs units
			static unsigned short  integrated_time_tomo;    //!< This is the (mean) pulse time measured for the integration in ms 

		};


		ref class DataRegister {
		public:

			enum class register_index {
				SYSTEM_DATA_IDX = 0,
				NUM_REGISTERS = 0,
			};

			Register^ encodeSystemDataRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;


				if (mas_internal_monitor) sys->d0 |= 0x1;
				if (mas_monitor_with_vref) sys->d0 |= 0x2;


				return sys;
			}

			static bool decodeSystemDataRegister(Register^ sys) {
				if (sys == nullptr) return false;

				mas_internal_monitor = (sys->d0 & 0x1) ? true : false;
				mas_monitor_with_vref = (sys->d0 & 0x2) ? true : false;

				return true;
			}

			static bool mas_internal_monitor = false;
			static bool mas_monitor_with_vref = false;

		};

		ref class ParameterRegister {
		public:

			enum class register_index {

				MAS_PARAM_IDX = 0,
				STARTER_PARAM_IDX = 1, //!< Starter parameter for timouts
			};


			Register^ encodeMasParamRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				sys->d0 = calibrated_pulses;
				sys->d1 = calibrated_pulses >> 8;
				sys->d2 = calibrated_anodic_current;
				sys->d3 = calibrated_integration_time_10ms;

				return sys;
			}

			static bool decodeMasParamRegister(Register^ sys) {
				if (sys == nullptr) return false;

				calibrated_pulses = (unsigned short)sys->d0 + (unsigned short)256 * sys->d1;
				calibrated_anodic_current = sys->d2;
				calibrated_integration_time_10ms = sys->d3;
				return true;
			}

			Register^ encodeStarterParamRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				sys->d0 = Starter_HS_Tmo & 0xFF;
				sys->d1 = Starter_HS_Tmo >> 8;
				sys->d2 = Starter_LS_Tmo & 0xFF;
				sys->d3 = Starter_LS_Tmo >> 8;

				return sys;
			}

			static bool decodeStarterParamRegister(Register^ sys) {
				if (sys == nullptr) return false;

				Starter_HS_Tmo = (unsigned short)sys->d0 + (unsigned short)256 * sys->d1;
				Starter_LS_Tmo = (unsigned short)sys->d2 + (unsigned short)256 * sys->d3;

				return true;
			}

			static unsigned short calibrated_pulses;
			static unsigned char  calibrated_integration_time_10ms;
			static unsigned char  calibrated_anodic_current;

			static unsigned short  Starter_HS_Tmo;
			static unsigned short  Starter_LS_Tmo;

		};

		/// <summary>
		/// This is the Prototcol command implementation section.
		/// </summary>
		/// 
		/// The \ref command_index enumeration defines the implemented command codes.
		/// 
		/// Every command is provided with the encoding function to fill the \ref CanDeviceCommand structure
		/// with the data to execute the related command.
		/// 
		/// \**Usage Example**\
		/// 
		/// + device->commandNoWaitCompletion(protocol.command.encode_xxx(parameters), 30));
		/// + device->commandWaitCompletion(protocol.command.encode_xxx(parameters), 30));
		/// 
		/// + The first call version sends the command without waiting the command execution event.
		/// + The second call version sends the command waiting for the command completion. 
		/// 
		/// Note: The secnd version can only be used by a different thread than the this device thread.
		/// 		
		ref class Commands {
		public:

			enum class command_index {
				ABORT_COMMAND = 0,			//!< Abort Command (mandatory as for device protocol)
				CMD_MAS_AUTO_CALIBRATION = 1,	//!< Automatic Masmeter calibration 
				CMD_MAS_MANUAL_CALIBRATION = 2,	//!< Manual Masmeter calibration 
				CMD_MAS_START_INTEGRATOR = 3,   //!< Execute an Integration session
				CMD_STARTER = 4,                 //!< Starter Device activation commands
				CMD_EXPOSURE_GEN_DATA = 5,       //!< UPLOAD THE GENERATOR DATA FOR THE EXPOSURE 
				CMD_EXPOSURE_MAS_DATA = 6,       //!< UPLOAD THE INTEGRATION DATA FOR THE EXPOSURE 
				CMD_EXPOSURE_START = 7,          //!< ACTIVATE THE EXPOSURE SEQUENCE WITH THE MODE AND OPTIONS
			};

			enum class starter_commands {
				CMD_STARTER_STOP = 0,  //!< STOP ROTATING. The High Speed Switch Off the anode rotation.
				CMD_STARTER_HS_MODE = 1, //!< START HIGH SPEED MODE. The Starter executes an High Speed Activation.
				CMD_STARTER_LS_MODE = 2, //!< START LOW SPEED MODE. The Starter executes an High Speed Activation.
				CMD_STARTER_RST_TMO = 3, //!< RESET TIMEOUT. The activation timeout is reset to 0
				CMD_STARTER_RST_FAULT = 4, //!< RESET FAULT CONDITION. In case of an active fault this command try to reset it.
			};

			/// <summary>
			/// This is the Command encoding function to build the Auto Calibration Command execution
			/// </summary>
			/// <param name=""></param>
			/// <returns></returns>
			CanDeviceCommand^ encodeActivateAutocalibration(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_MAS_AUTO_CALIBRATION, 0, 0, 0, 0);
			}

			CanDeviceCommand^ encodeActivateManualcalibration(unsigned char val) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_MAS_MANUAL_CALIBRATION, (BYTE)val, 0, 0, 0);
			}

			CanDeviceCommand^ encodeActivateIntegration(unsigned short dmas, unsigned short timeout_ms) {
				BYTE mas_l = (dmas & 0xff);
				BYTE mas_h = ((dmas >> 8) & 0xff);
				BYTE t_l = (timeout_ms & 0xff);
				BYTE t_h = ((timeout_ms >> 8) & 0xff);

				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_MAS_START_INTEGRATOR, mas_l, mas_h, t_l, t_h);
			}

			CanDeviceCommand^ encodStarterStopCommand(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_STARTER, (BYTE)starter_commands::CMD_STARTER_STOP, 0, 0, 0);
			}
			CanDeviceCommand^ encodStarterHsCommand(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_STARTER, (BYTE)starter_commands::CMD_STARTER_HS_MODE, 0, 0, 0);
			}
			CanDeviceCommand^ encodStarterLsCommand(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_STARTER, (BYTE)starter_commands::CMD_STARTER_LS_MODE, 0, 0, 0);
			}
			CanDeviceCommand^ encodStarterResetTmoCommand(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_STARTER, (BYTE)starter_commands::CMD_STARTER_RST_TMO, 0, 0, 0);
			}

			CanDeviceCommand^ encodStarterResetFaultCommand(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_STARTER, (BYTE)starter_commands::CMD_STARTER_RST_FAULT, 0, 0, 0);
			}

			CanDeviceCommand^ encodUploadGeneratorDataCommand(_EXPOSURE_PULSE_TYPE_t target_pulse, unsigned short dkv) {
				BYTE options = 0;
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_EXPOSURE_GEN_DATA, (BYTE)target_pulse, (BYTE)dkv, (BYTE)(dkv >> 8), options);
			}

			CanDeviceCommand^ encodUploadIntegratorDataCommand(_EXPOSURE_PULSE_TYPE_t target_pulse, unsigned short dmas, unsigned char tmo_cms) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_EXPOSURE_MAS_DATA, (BYTE)target_pulse, (BYTE)dmas, (BYTE)(dmas >> 8), tmo_cms);
			}
			CanDeviceCommand^ encodStartExposureCommand(_EXPOSURE_MODE_t mode, _EXPOSURE_OPTIONS_t options) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_EXPOSURE_START, (BYTE)mode, (BYTE)options, 0, 0);
			}

		};

		static StatusRegister status_register;
		static DataRegister data_register;
		static ParameterRegister parameter_register;
		static Commands command;
	};
	

	ref class CommandsExecution {
	public:

		/// <summary>
		/// \ingroup PCB349_Module_Details
		/// This is the enumeration class for the command sequences.
		/// 
		/// </summary>
		enum class command_request_index {
			NO_COMMAND = 0,					//!< No command are executing
			
			ACTIVATE_STARTER,				//!< This sequence command executes the Starter Activation procedure

			ACTIVATE_MANUAL_MAS_CALIBRATION,//!< This sequence command executes the Manual Masmeter Calibration Procedure
			ACTIVATE_AUTO_MAS_CALIBRATION,	//!< This sequence command executes the Automatic Masmeter Calibration Procedure
			ACTIVATE_INTEGRATOR,			//!< This sequence command executes the manual Integrator activation
			ACTIVATE_2D_MANUAL_EXPOSURE,	//!< This sequence command executes the 2D Manual Exposure Procedure
			ACTIVATE_2D_AEC_EXPOSURE,
			ACTIVATE_3D_MANUAL_EXPOSURE,
			ACTIVATE_3D_AEC_EXPOSURE,
		};

		/// <summary>
		/// \ingroup PCB349_Module_Data_Interface
		/// \ingroup PCB349_Module_Details
		/// This is the enumeration class of the current procedure status
		/// </summary>
		enum class sequence_activation_status {
			SEQUENCE_NONE = 0,				//!< No sequence running
			SEQUENCE_SUCCESS = 1,			//!< The sequence is terminated with success
			SEQUENCE_ERROR = 2,				//!< The sequence is terminated with an error condition
			SEQUENCE_RUNNING = 3,			//!< The sequence is running
		};

	
		ref class Pulse {
		public:
			static unsigned short	dmas = 0;
			static unsigned short	dkv = 0;
			static unsigned char	tmo_ms = 0;
		};

		ref class Result {
		public:
			static bool ready;		//!< The result of the last sequence is ready
			static _EXPOSURE_ERRORS_t result_code; //!< The result code of the last sequence
			static bool pre_pulse_executed; //!< The pre pulse has been executed
			static bool main_pulse_executed;//!< The main pulse has been executed
			static bool tomo_pulse_executed;//!< The tomo pulses have been executed

			static unsigned short	dmas_pre = 0; //!< The executed mAs pre (0.1 mas units)
			static unsigned short	time_pre_ms = 0;//!< The time of the pre pulse in ms
			static unsigned short	dmas_pulse = 0;//!< The executed mAs pulse (0.1 mas units)
			static unsigned short	time_pulse_ms = 0;//!< The time of the main pulse in ms
			static unsigned short	dmas_tomo = 0;//!< The executed mean mAs tomo pulses (0.1 mas units)
			static unsigned short	time_tomo_ms = 0;//!< The mean time of the tomo pulses in ms

			/**
			* This function clears th result content
			*/
			static void clear(void) {
				ready = false;
				result_code = _EXPOSURE_ERRORS_t::EXPERR_NONE;
				pre_pulse_executed = false;
				main_pulse_executed = false;
				tomo_pulse_executed = false;
				dmas_pre = 0;
				time_pre_ms = 0;
				dmas_pulse = 0;
				time_pulse_ms = 0;
				dmas_tomo = 0;
				time_tomo_ms = 0;

			}
		};

		

		// GEstione della sequenza
		static command_request_index command_request = command_request_index::NO_COMMAND;
		static sequence_activation_status command_status = sequence_activation_status::SEQUENCE_NONE; //!< This is the status of the execution command
		static bool busy = false;
		static unsigned char sequence = 0;
		
		// Dati Starter 
		static bool HSMODE; //!< This is the Starter Activation Mode: true = HS, false = LS

		// Dati mAsmetro
		static unsigned char ANODE_CALIB_CURRENT;	//!< This is the anodic current used to calibrate the mAsmeter in Manual mode
		static unsigned short manual_integrator_dmas;//!< This is the mAs to be integrated during the manual integration procedure
		static unsigned short manual_integrator_tmo;//!< This is the integration timeout
		static bool manual_integrator_use_vref;		//!< The Manual Integrator will use the Vref

		// Dati di esposizione		
		static _EXPOSURE_MODE_t mode = _EXPOSURE_MODE_t::EXPOSURE_INVALID;
		static _EXPOSURE_OPTIONS_t options = (_EXPOSURE_OPTIONS_t)0;
		static Pulse pre_pulse;
		static Pulse main_pulse;
		static Result result;

		static void CommandExecution2DManualExposureSequence(void);
		static void CommandExecutionActivateStarterSequence(void);
		static void CommandExecutionActivateManualMasmeterCalibrationSequence(void);
		static void CommandExecutionActivateAutoMasmeterCalibrationSequence(void);
		static void CommandExecutionManualIntegratorSequence(void);

	
		// Funzioni di gestione dlla sequenza
		static void CommandExecutionLoop(void) {
			switch (command_request) {
			case command_request_index::NO_COMMAND:
				CommandsExecution::busy = false;
				break;

			case command_request_index::ACTIVATE_STARTER:
				CommandExecutionActivateStarterSequence();
				break;

			case command_request_index::ACTIVATE_MANUAL_MAS_CALIBRATION:
				CommandExecutionActivateManualMasmeterCalibrationSequence();
				break;

			case command_request_index::ACTIVATE_AUTO_MAS_CALIBRATION:
				CommandExecutionActivateAutoMasmeterCalibrationSequence();
				break;
				
			case command_request_index::ACTIVATE_INTEGRATOR:
				CommandExecutionManualIntegratorSequence();
				break;

			case command_request_index::ACTIVATE_2D_MANUAL_EXPOSURE:
				CommandExecution2DManualExposureSequence();
				break;

				// Reset di un comando non valido
			default:
				CommandsExecution::command_request = command_request_index::NO_COMMAND;
				CommandsExecution::busy = false;
				break;

			}
		}
		static command_request_index getCommandExecution(void) { return command_request; }
	

	};
	
	PCB349() : CanDeviceProtocol(0x19, L"Generator")
	{
		// Data initializtion
		
	}
	static PCB349^ device = gcnew PCB349();

	literal int max_num_error_resets = 5; //!< Maximum number of attempts to reset a pending error condition

protected: 
	void resetLoop(void) override;//!< This is the Base class resetLoop override function
	void runningLoop(void) override;//!< This is the Base Class override function to handle the normal operation workflow 
	bool configurationLoop(void) override;//!< This is the Base Class override function to handle the device configuration

	

private:
	static ProtocolStructure protocol; //!< This is the structure with the Status register info
	static int  error_count = 0;
	
	// Monitoraggio della corrente anodica del masmetro
	static bool mas_monitoring_enable = false; //!< This flag in general enables the monitor operations
	static bool mas_monitoring_with_vref = true; //!< This flag activats the use of the internal voltage reference
	static unsigned char mas_monitor_detected_current = 0; //!< This is the actual monitored anodic current
	static float mas_monitor_error_perc = 0; //!< This is the last measured error of the masmeter monitor current
	

public:
	
	
	/// <summary>
	///  \ingroup PCB349_Module_Function_Interface
	/// This function allows to know what is the execution status of a pending seqeunce.
	/// 
	/// </summary>
	/// 
	/// This function should be used by internal modules to control the status of the requested 
	/// procedure.
	/// 
	/// <param name=""></param>
	/// <returns>
	/// See the CommandsExecution::sequence_activation_status for details.
	/// </returns>
	static CommandsExecution::sequence_activation_status GetCommandSequenceStatus(void) { return CommandsExecution::command_status; }
	

	static bool Activate2DManualExposure(unsigned short dKv, unsigned short dmAs, unsigned short tmo_ms, _EXPOSURE_OPTIONS_t options) {
		// VErifica se un comando è in corso di esecuzione
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: Activate2DManualExposure - Procedure Busy.");
			return false;
		}

		// Prepara i dati relativi alla sequenza da realizzare
		CommandsExecution::result.clear();

		CommandsExecution::main_pulse.dkv = dKv;
		CommandsExecution::main_pulse.dmas = dmAs;
		CommandsExecution::main_pulse.tmo_ms = tmo_ms;
		CommandsExecution::options = (_EXPOSURE_OPTIONS_t)options;
		CommandsExecution::mode = _EXPOSURE_MODE_t::EXPOSURE_2D_MANUAL;

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_2D_MANUAL_EXPOSURE;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;

		return true;
	}

	
	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function activates the Startr device to Low or High speed mode. 
	/// </summary>
	/// 
	/// @remark When starting the low speed rotation mode, in case an high speed rotation should be already 
	/// activated the command will success but the rotation will remain to the high speed. The only method 
	/// to start a low speed from an high speed condition is to Stop the rotation first. See PCB349::StopStarterDevice()
	/// 
	/// <param name="hs">
	/// + TRUE: starts the High Speed rotation mode.
	/// + FALSE: starts the Low Speed rotation mode.
	/// 
	/// 
	/// </param>
	/// <returns></returns>
	static bool ActivateStarterDevice(bool hs) {
		// VErifica se un comando è in corso di esecuzione
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: ActivateStarterDevice - Procedure Busy.");
			return false;
		}

		// Imposta la modalità di lancio dello starter
		CommandsExecution::HSMODE = hs;

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_STARTER;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;
		return true;
	}

	
	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function forces the Starter device to early stop the current rotation.
	/// 
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	static bool StopStarterDevice(void) { 

		
		_STARTER_STATUS_t status = StarterGetStatus();
		
		// Se lo starter è busy non esegue il comando
		if (status == _STARTER_STATUS_t::STARTER_COMMAND_EXECUTION_STATUS) {
			LogClass::logInFile("PCB349: StopStarterDevice - Starter Command Busy.");
			return false;
		}

		// Se c'è una sequenza in corso non procede
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: StopStarterDevice - Procedure Busy.");
			return false;
		}

		// Invia il comando di reset fault
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_NONE;
		return device->commandNoWaitCompletion(protocol.command.encodStarterStopCommand(), 30);
	}

	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function activates the reset starter device fault procedure.
	/// 
	/// This procedure executes the reset fault procedure in case a fault conditon
	/// should be present.
	/// 
	/// @note the ActivateStarterDevice()  command try to reset the fault 
	/// condition before to execute the activation itself. This procedure 
	/// should be used by internal modules when the Fault should be removed 
	/// from mthe current System status or by a service procedure.
	/// 
	/// </summary>
	/// <param name=""></param>
	/// <returns>
	/// + FALSE: if a command sequence is pending or the send command should fail.
	/// + TRUE: the command is successullky sent to the board.
	/// </returns>
	static bool ResetStarterDeviceFault(void) {
		
		// Se lo starter non è in fault non procede
		_STARTER_STATUS_t status = StarterGetStatus();
		if (status != _STARTER_STATUS_t::STARTER_FAULT_STATUS) return true;

		// Se c'è una sequenza in corso non procede
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: ResetStarterDeviceFault - Procedure Busy.");
			return false;
		}

		// Invia il comando di reset fault
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_NONE;
		return device->commandNoWaitCompletion(protocol.command.encodStarterResetFaultCommand(), 30);

	}

	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function executes the reset of the Keeping Timer  in the PCB349 board.
	/// </summary>
	/// 
	/// The Anode Starer rotation remains alive until a 3 minutes timer expires.
	/// 
	/// This command may be used to extend the rotation of the Anode behiond 3 minutes.
	/// 
	/// @note every starter activation command or exposure activation command will automatically extend the timer.
	/// 
	/// <param name=""></param>
	/// <returns></returns>
	static bool ResetStarterTimeout(void) {

		
		// Se c'è una sequenza in corso non procede
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: ResetStarterTimeout - Procedure Busy.");
			return false;
		}

		// Invia il comando di reset fault
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_NONE;
		return device->commandNoWaitCompletion(protocol.command.encodStarterResetTmoCommand(), 30);

	}

	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function returns the current starter status.
	/// </summary>
	/// <param name=""></param>
	/// <returns>
	/// The current starter status is returned of _STARTER_STATUS_t type.
	/// See the description of the data type for details.
	/// </returns>
	static _STARTER_STATUS_t StarterGetStatus(void) { return (_STARTER_STATUS_t)  protocol.status_register.starter_status; }



	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function activates the manual calibration process of the mAsmeter device.
	/// </summary>
	/// 
	/// The operator shall apply a known value of anodic current on the input 
	/// of the masmeter device (or the equivalent voltage = Ia * 10).
	/// 
	/// The Module will activate an internal procedure to start the procedure and wait the completion. 
	/// 
	/// @remark during the manual calibration process the inernal voltage reference 
	/// will be momentary disabled. It will be activated (if requested) at the command completion.
	/// 
	/// <param name="anode_current_ma">
	///  this is the calibration currrent in mA. The value cannot exceed 255!
	/// </param>
	/// 
	/// <returns>
	/// + False: a procedure is already running (see the Software Log).
	/// + True: the procedure is correctly started.
	/// </returns>
	static bool ActivateManualMasmeterCalibration(unsigned char anode_current_ma) {

		// Se c'è una sequenza in corso non procede
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: ActivateManualMasmeterCalibration - Procedure Busy.");
			return false;
		}

		// Imposta la corrente di calibrazione
		CommandsExecution::ANODE_CALIB_CURRENT = anode_current_ma;

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_MANUAL_MAS_CALIBRATION;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;

		return true;


	}

	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function activates the automatic calibration process of the mAsmeter device.
	/// </summary>
	/// 
	/// 
	/// The Module will activate an internal procedure to start the procedure and wait the completion. 
	/// 
	/// @remark during the auto calibration process the inernal voltage reference 
	/// will be momentary activated. It will be activated/deactivated (if requested) at the command completion.
	/// 
	/// 
	/// <returns>
	/// + False: a procedure is already running (see the Software Log).
	/// + True: the procedure is correctly started.
	/// </returns>
	static bool ActivateAutoMasmeterCalibration(void) {

		// Se c'è una sequenza in corso non procede
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: ActivateAutoMasmeterCalibration - Procedure Busy.");
			return false;
		}

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_AUTO_MAS_CALIBRATION;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;

		return true;

	}
	
	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function activates the monitoring of the masmeter anodic current with the internal Vref (2.04V)
	/// </summary>
	/// 
	/// @remark calling this function enables the module to generate diagnostic error messages
	/// based on the detected anodic current.
	/// 
	/// <param name=""></param>
	/// <returns></returns>
	static void ActivateMasmeterMonitorInternalVref(void) { mas_monitoring_enable = true; mas_monitoring_with_vref = true; }

	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function activates the monitoring of the masmeter anodic current with the use of an external current or voltage reference.
	/// </summary>
	/// 
	/// @note this function should be used only for service or test purposes.
	/// 
	/// @remark calling this function will activate a System Warning: Notify::messages::WARNING_MASSMETER_MONITORING_MOMENTARY_DISABLED
	/// 
	/// <param name=""></param>
	/// <returns></returns>
	static void ActivateMasmeterMonitorExternalVref(void) { mas_monitoring_enable = true; mas_monitoring_with_vref = false; }
	
	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function disables the monitoring of the masmeter anodic current 
	/// </summary>
	/// 
	/// @note this function should be used only for service or test purposes.
	/// @remark calling this function will activate a System Warning: Notify::messages::WARNING_MASSMETER_MONITORING_MOMENTARY_DISABLED
	/// 
	/// <param name=""></param>
	/// <returns></returns>
	static void DisableMasmeterMonitor(void) { mas_monitoring_enable = false; }

	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function returns the last evaluated error of the monitored current.
	/// </summary>
	/// <param name=""></param>
	/// <returns>
	/// + The error (float) is calculated as (DetectedCurrennt - ReferenceCurrent) * 100 / ReferenceCurrent 
	/// </returns>
	static float GetMasmeterMonitorError(void) { return mas_monitor_error_perc; }

	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function returns the last detected monitor anodic current (in mA)
	/// </summary>
	/// <param name=""></param>
	/// <returns>
	/// + The detected anodic current in mA.
	/// </returns>
	static unsigned char GetMasmeterMonitorCurrent(void) { return mas_monitor_detected_current; }

	
	/// <summary>
	/// \ingroup PCB349_Module_Function_Interface
	/// This function activate the manual integrator sequence
	/// </summary>
	/// 
	/// This function allows to test the IINtegrator performances 
	/// using the internal Vref or an extrnal voltage reference (or current).
	/// 
	/// The result of the Integration will be stored into the following registers:
	/// + protocol.status_register.dmas_integrated;
	/// + protocol.status_register.mas_integrated_time;
	/// 
	/// The command disables the mAsmeter monitoring during the execution 
	/// 
	/// @remark when the procedure terminates the monitoring with the use of the internal 
	/// Vref will be activated. 
	/// 
	/// <param name="dmas">
	/// this is the requested mAs (0.1 unit) to be integrated
	/// </param>
	/// <param name="tmo">
	/// this is the integration timeout in ms
	/// </param>
	/// <param name="use_vref">
	/// true if the internal vref should be used
	/// </param>
	/// <returns></returns>
	static bool ActivateIntegrator(unsigned short dmas, unsigned short tmo, bool use_vref) {

		// Se c'è una sequenza in corso non procede
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB349: ActivateIntegrator - Procedure Busy.");
			return false;
		}

		CommandsExecution::manual_integrator_dmas = dmas;
		CommandsExecution::manual_integrator_tmo = tmo;
		CommandsExecution::manual_integrator_use_vref = use_vref;

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_AUTO_MAS_CALIBRATION;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;

		return true;
	}
};

