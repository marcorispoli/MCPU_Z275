#pragma once
#include "CanDeviceProtocol.h"

#include "Log.h"

/**
* \defgroup PCB336_Module_Details PCB336 Module Implementation Details
* \ingroup PCB336_Module
*
* This section describes the inner module functionning at the unit level.
*
*/

/**
* \defgroup PCB336_Module_Function_Interface PCB336 Module Function Interface
* \ingroup PCB336_Module
* This section describes the function that can be used internally to the MCPU software from other modules
*
*/

/**
* \defgroup PCB336_Module_Data_Interface PCB336 Module Data Structures
* \ingroup PCB336_Module
*
* This section describes the data structures that can be used internally to the MCPU software from other modules
*/

/**
* \defgroup PCB336_Module_Can_Interface PCB336 Can Registers
* \ingroup PCB336_Module
*
* This section describes the data structures that can be used internally to the MCPU software from other modules
*/

/// <summary>
/// \defgroup PCB336_Module PCB336 Module Description
///
/// This module implements the data structures and functions to control the PCB336 board,
/// in charg of the tube filament control.
/// </summary>
/// 
/// # Device Features Overview
/// 
/// The PB336 board controls the X-RAY Tube filaments current.
/// The module is capable to select up to four different focuses:
/// + Small focus A;
/// + Large focus A;
/// + Small focus B;
/// + Large focus B;
/// 
/// The board executes (on demand) an auto-detection procedure to finde the connected 
/// filaments, excluding the activation of those filaments that shouldn't be detected.
/// 
/// Only one focus at a time can be selected:
/// + The selected filament may be activated with a keeping current that serves as 
/// warmup.
/// 
/// When a selected filament is set in keeping mode, the board executes the following operations:
/// + Diagnostic on the flowing current;
/// + Autocalibration of the flowing current level.
/// 
/// The device provides commands to activate the target current on the selected (and heated) filament:
/// + Direct mode: the filament is set to the target current;
/// + Synch mode: the filament will be activated at the target current with external digital hardware line.
/// + In both methods a timeout set back the filament to Keeping mode.
/// 
/// The board provides several can registers to monitor the current status 
/// of the board:
/// + The calibration data;
/// + The current flowing in the filament;
/// + The filament impedance;
/// + The anomalies.
/// 
/// See the FW336 firmware description for details.
/// 
/// # Module Initialization Procedure
/// 
/// The module, after the connection and revision check (see the Startup Fase Section),
/// will upload the Parameters and Data registers necessary to configure the device 
/// behavior. (see the \ref PCB336_Module_Can_Interface)
/// 
/// When the Register uploading process completes, the module activates the Auto Filament Detection procedure, 
/// waiting the procedure completion. The device will proceed to detect the outputs actually 
/// connected to the X-RAY filaments. The result of the procedure will be downloaded 
/// and compared with the expected connection, stored into the Generator.cnf configuration file.
/// 
/// In case of an unexpected connection should be detected, a system message will be generated:
/// + Notify::messages::ERROR_FILAMENT_CONNECTION
/// 
/// If the autodetection process should succesfully terminate with success, a filament 
/// set in the Generator.cnf configuration file is selected and activated with the Keeping current.
/// 
/// See the Focus Selection for details.
/// 
/// @remark see the Gantry logs for error details.
/// 
/// ## External Detection Procedure 
/// 
/// The module implements a method to let the external module of the MCPU (like the service modules) 
/// + PCB336::ActivateFilamentDetectionProcedure();
/// 
/// When an external module should call this method, the PCB336 board will restart the autodetection 
/// procedure. 
/// 
/// @note when the autodetection process is started, all the pending faults will be cleared.
/// 
/// # Focus Selection Procedure
/// 
/// The module automatically selects and activatate a given filament during the initialization
/// process (see the previous section).
/// 
/// The module implements a command to select and activate a given filament  for the exposure preparation process (or service purpose):
/// +  PCB336::SelectFilamentProcedure()
/// 
/// @remark this is a procedure that will take time to complete. The module using this method 
/// shall monitor the procedure completion befor to set the target filament current on this focus. 
/// 
/// When the filament is activated and heated, it will be autocalibrated internally by the PCB336 board.
/// The filament is then monitored and possible malfunctions will be signalled.
/// See the Diagnostic section for details.
///  
/// The Heating RMS current value in mA (called here Keeping Current) is passed to the Device 
/// during the initialization process. The value is stored into the Generator.cnf configuration
/// file.
/// 
/// @note the Device uses a default value of 2000 mA RMS. This value may be overriden with a different
/// parameter set in the Generator.cnf configuration file.
/// 
/// @remark a filament flagged in Fault condition cannot be selected nor activated. The filament in fault condition
/// can be restored only by activating the autodetection procedure.
/// 
/// 
/// # Target Current Selection
/// 
/// The module implements a method to activate a target current on the selected filament.
/// 
/// The target current is used during the exposure sequence to heat the filament at the expected temperature 
/// to provide the expected anodic current with a given kV applied voltage.
/// 
/// To prevent filament damages, the following restrictions applies:
/// 
/// + the filament can be activated to a target current only for a limited time. When the time should expire
/// the filament is returned to the warming safer current.
/// + A limit value cannot be exceed. The limit is set into the Generator.cnf configuration file 
/// and it depends by the X-RAY tube performances.
/// 
/// The Modul implements two possible activation modes:
/// + Direct Activation: the focus is immediatelly set to the targt current.
/// + Sync Activation: the target current is passed to the device that activate it when the synchronization signal line is activated by the PCB349 board.
/// 
/// @note the target current is always intended as RMS current.
/// 
/// @remark the target current can be activated only to an already selected and activated filament.
/// 
/// @remark when the target current is activation is requested, the device will apply a current ramp 
/// to drive the actual current value to the target current value. 
/// See the device documentation for details.
/// 
/// ## Direct Activation Mode
/// 
/// This activation method requests the device to set the target current to an already selected 
/// filament. 
/// This activation is not synchronous with the activities of the Generator controller
/// device (PCB349) hence can be used for service and debug purposes.
/// 
/// The Exposure sequence should use the sync mode to properly activate the filament during
/// an exposure sequence. 
/// See the Exposure module section for details.
/// 
/// ## Sync Mode 
/// 
/// This activation method enables the Device to activate to a given target current 
/// a selected filament, whenever a dedicated hardware line (controller by the PCB349 board) 
/// should e activated.
/// 
/// See the Synchronization process description on the PCB336 board documentation for details.
/// 
/// @remark when the activated filament timeout should expire or in any case when the selection should change,
/// the Sync mode is automatically disabled on the Device.
/// 
/// # Filament Diagnostic Monitoring
/// 



ref class PCB336 : public CanDeviceProtocol
{
public:

	/// <summary>
	/// This is the current selected filament type
	/// </summary>
	enum class filament_selection {
		FILAMENT_AS = 0,		//!< The A Small is selected
		FILAMENT_AL,			//!< The A Large is selected
		FILAMENT_BS,			//!< The B Small is selected
		FILAMENT_BL				//!< The B Large is selected
	};

	/// <summary>
	/// This is the current filament operating mode.
	/// </summary>
	enum class filament_activities {
		FILSTAT_OFF = 0,		//!< The filament is off
		FILSTAT_PROCESSING = 1,     //!< The filament is switching and selcting the focus 
		FILSTAT_KEEPING = 2,		//!< The filament is in keeping mode
		FILSTAT_TARGET = 3,         //!< The filament is at the target current (with timeout))    
	};

	enum class filament_dgn_bitfield {
		DETECTED = 0x1,			//!< The filament is detected connected
		MAX = 0x2,				//!< The filament current is at the maximum admittable level
		HIGH = 0x4,				//!< The filament current is higher than expected
		OPEN = 0x8,				//!< The filament results open
		LOW = 0x10,				//!< The filament current is lower than expected (is in auto calibration
	};

	
	
	ref class ProtocolStructure {
	public:

		/// <summary>
		/// \ingroup PCB336_Module_Can_Interface
		/// STATUS REGISTER INDEX DESCRIPTION
		/// </summary>
		enum class status_register_index {
			SYSTEM_STATUS_IDX = 0,		   //!< SystemStatusRegister Address
			FILAMENT_MONITOR_IDX = 1,       //!< FilamentMonitorRegister Address
			FILAMENT_DGN_IDX = 2,           //!< FilamentDgnRegister Address
			FILAMENT_CALIB_IDX = 3,         //!< FilamentCalibRegister Address
			FILAMENT_RESOLUT_IDX = 4        //!< FilamentResolutRegister Address
		};

		/// <summary>
		/// \ingroup PCB336_Module_Can_Interface
		/// This is the principal Status Register used to monitor the genear internal status of the device
		/// 
		/// ADDRESS: status_register_index::SYSTEM_STATUS_IDX
		/// 
		/// |Byte Order|Data Name|Description|
		/// |:--:|:--|:--|
		/// |0|activity|this is the current activity process. see \ref filament_activities|
		/// |1|selected|this is the current filament selected|
		/// |2.0|synch|the synch mode is activate on the device|
		/// |2.1|fault|the device is in fault condition|
		/// |3|-|-|
		/// 
		/// @remark Read this register with read() method.
		/// 
		/// </summary>
		ref class SystemStatusRegister {
		private:
			static StatusRegisterClass^ reg = gcnew StatusRegisterClass((BYTE)status_register_index::SYSTEM_STATUS_IDX, device);
		public:			

			static void read(void) {
				reg->read();
				activity = (filament_activities)reg->d0;
				selected = (filament_selection)reg->d1;
				synch_mode = (reg->d2 & 0x1) ? true : false;
				fault = (reg->d2 & 0x2) ? true : false;
				return;
			}

			static filament_activities	activity;	//!< This is the current device command activity 
			static filament_selection	selected;	//!< This is the actual filament selected
			static bool					synch_mode; //!< Sync Mode activation flag
			static bool					fault;		//!< Fault condition flag
		};

		/// <summary>
		/// \ingroup PCB336_Module_Can_Interface
		/// This status register provides the filament current and voltage currently flowing
		/// 
		/// ADDRESS: status_register_index::FILAMENT_MONITOR_IDX
		/// 
		/// |Byte Order|Data Name|Description|
		/// |:--:|:--|:--|
		/// |0|monitor_ifil (mA)|Low Byte of the filament current in mA|
		/// |1|monitor_ifil (mA)|High Byte of the filament current in mA|
		/// |2|monitor_vfil (mV)|Low Byte of the Filament voltage in mV|
		/// |3|monitor_vfil (mV)|High Byte of the Filament voltage in mV|
		/// 
		/// @remark Read this register with read() method.
		/// 
		/// </summary>
		ref class FilamentMonitorRegister {
		private:
			static StatusRegisterClass^ reg = gcnew StatusRegisterClass((BYTE)status_register_index::FILAMENT_MONITOR_IDX, device);
		public:
			static void read(void) {
				reg->read();
				monitor_ifil = (unsigned short)reg->d0 + 256 * (unsigned short)reg->d1;
				monitor_vfil = (unsigned short)reg->d2 + 256 * (unsigned short)reg->d3;
				return;
			}
			static unsigned short monitor_ifil;
			static unsigned short monitor_vfil;
		};

		/// <summary>
		/// \ingroup PCB336_Module_Can_Interface
		/// This status register provides the diagnostic info of the detected filaments
		/// 
		/// ADDRESS: status_register_index::FILAMENT_DGN_IDX
		/// 
		/// |Byte Order|Data Name|Description|
		/// |:--:|:--|:--|
		/// |0|filas_dgn|Filament A Small Info|
		/// |1|filal_dgn|Filament A Large Info|
		/// |2|filbs_dgn|Filament B Small Info|
		/// |3|filbl_dgn|Filament B Large Info|
		/// 
		/// Every info is a bitfield info structure defined in \ref filament_dgn_bitfield
		/// 
		/// @remark Read this register with read() method.
		/// 
		/// </summary>
		ref class FilamentDgnRegister {
		private:
			static StatusRegisterClass^ reg = gcnew StatusRegisterClass((BYTE)status_register_index::FILAMENT_DGN_IDX, device);
		public:
			static void read(void) {
				reg->read();
				filas_dgn = reg->d0;
				filal_dgn = reg->d1;
				filbs_dgn = reg->d2;
				filbl_dgn = reg->d3;
				return;
			}

			static unsigned char  filas_dgn;
			static unsigned char  filal_dgn;
			static unsigned char  filbs_dgn;
			static unsigned char  filbl_dgn;
		};

		/// <summary>
		/// \ingroup PCB336_Module_Can_Interface
		/// This status register provides the filament calibration data
		/// 
		/// ADDRESS: status_register_index::FILAMENT_CALIB_IDX
		/// 
		/// |Byte Order|Data Name|Description|
		/// |:--:|:--|:--|
		/// |0|calib_dac |Low Byte of the DAC value|
		/// |1|calib_dac |High Byte of the DAC value|
		/// |2|calib_ifil (mA)|Low Byte of the Filament Calibration current in mA|
		/// |3|calib_ifil (mA)|Low Byte of the Filament Calibration current in mA|
		/// 
		/// The Filament calibration current is the measured filament current at the calibration 
		/// execution time. The DAC is the DAC corresponding to the measured current.
		/// 
		/// @remark Read this register with read() method.
		/// 
		/// </summary>
		ref class FilamentCalibRegister {
		private:
			static StatusRegisterClass^ reg = gcnew StatusRegisterClass((BYTE)status_register_index::FILAMENT_CALIB_IDX, device);
		public:
			static void read(void) {
				reg->read();
				calib_dac = (unsigned short)reg->d0 + 256 * (unsigned short)reg->d1;
				calib_ifil = (unsigned short)reg->d2 + 256 * (unsigned short)reg->d3;
				return;
			}

			static unsigned short calib_dac;
			static unsigned short calib_ifil;
		};

		/// <summary>
		/// \ingroup PCB336_Module_Can_Interface
		/// This status register provides the performance of the calibrated filament current
		/// 
		/// ADDRESS: status_register_index::FILAMENT_CALIB_IDX
		/// 
		/// |Byte Order|Data Name|Description|
		/// |:--:|:--|:--|
		/// |0|calib_max_current (mA)|Low Byte of the calib_max_current|
		/// |1|calib_max_current (mA)|High Byte of the calib_max_current|
		/// |2|calib_resolution (mA)|Low Byte of the filament resolution|
		/// |3|calib_resolution (mA)|Low Byte of the filament resolution|
		/// 
		/// The calib_max_current is the maximum current that the board may regulate
		/// with the actual Trimmer setting.
		/// 
		/// The calib_resolution is the DAC unit resolution of a consequence of the current calibration.
		/// 
		/// @note the calibration max current and resolution depends by the trimmer regulation.
		/// he calibration allows to have the expected current, but the limits and the resolution 
		/// may vary according with the current electronic trimmer setting.
		/// 
		/// 
		/// @remark Read this register with read() method.
		/// 
		/// </summary>
		ref class FilamentResolutRegister {
		private:
			static StatusRegisterClass^ reg = gcnew StatusRegisterClass((BYTE)status_register_index::FILAMENT_RESOLUT_IDX, device);
		public:
			static void read(void) {
				reg->read();
				calib_max_current = (unsigned short)reg->d0 + 256 * (unsigned short)reg->d1;
				calib_resolution = (unsigned short)reg->d2 + 256 * (unsigned short)reg->d3;
				return;
			}

			static unsigned short calib_max_current;
			static unsigned short calib_resolution;
		};



		/// <summary>
		/// This is the Protocol command implementation section.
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
				CMD_FILAMENT_OFF,			//!< Switches Off he filament
				CMD_FILAMENT_SELECT,		//!< Start the filament in keeping mode
				CMD_FILAMENT_SET_TARGET,	//!< Start the filament with a target current
				CMD_FILAMENT_DETECTION, 	//!< Initialize the filament detection
				CMD_FILAMENT_SYNC,          //!< Set the Sync Mode active
			};


			static CanDeviceCommand^ encodeFilamentOff(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_OFF, 0, 0, 0, 0);
			}
			
			static CanDeviceCommand^ encodeFilamentSelect(filament_selection focus, bool warmup) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_SELECT, (BYTE)focus, (BYTE) warmup, 0, 0);
			}
			
			static CanDeviceCommand^ encodeFilamentSetTargetCurrent(unsigned short ma, unsigned short tmo) {
				BYTE maL = (ma & 0xFF);
				BYTE maH = ((ma >> 8) & 0xFF);
				BYTE tmoL = (tmo & 0xFF);
				BYTE tmoH = ((tmo >> 8) & 0xFF);

				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_SET_TARGET, (BYTE)maL, (BYTE)maH, (BYTE)tmoL, (BYTE) tmoH);
			}


			static CanDeviceCommand^ encodeFilamentSetSync(unsigned short ma, unsigned short tmo) {
				BYTE maL = (ma & 0xFF);
				BYTE maH = ((ma >> 8) & 0xFF);
				BYTE tmoL = (tmo & 0xFF);
				BYTE tmoH = ((tmo >> 8) & 0xFF);

				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_SYNC, (BYTE)maL, (BYTE)maH, (BYTE)tmoL, (BYTE)tmoH);
			}

			static CanDeviceCommand^ encodeFilamentDetection(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_DETECTION, 0, 0, 0, 0);
			}

		};

	};

	ref class CommandsExecution {
	public:

		/// <summary>
		/// \ingroup PCB336_Module_Details
		/// This is the enumeration class for the command sequences.
		/// 
		/// </summary>
		enum class command_request_index {
			NO_COMMAND = 0,					//!< No command are executing
			ACTIVATE_FILAMENT_DETECTION,    //!< Activates the Filament detection sequence
			ACTIVATE_FILAMENT_SELECTION,    //!< Activates the Filament selection sequence
			ACTIVATE_FILAMENT_TARGET,		//!< Activates the Filament target sequence
			ACTIVATE_FILAMENT_SYNC,			//!< Activates the Filament sync mode
		};

		/// <summary>
		/// \ingroup PCB336_Module_Data_Interface
		/// \ingroup PCB336_Module_Details
		/// This is the enumeration class of the current procedure status
		/// </summary>
		enum class sequence_activation_status {
			SEQUENCE_NONE = 0,				//!< No sequence running
			SEQUENCE_SUCCESS = 1,			//!< The sequence is terminated with success
			SEQUENCE_ERROR = 2,				//!< The sequence is terminated with an error condition
			SEQUENCE_RUNNING = 3,			//!< The sequence is running
		};


		ref class Result {
		public:
			static bool ready;		//!< The result of the last sequence is ready
			
			/**
			* This function clears th result content
			*/
			static void clear(void) {
				ready = false;
				
			}
		};



		// GEstione della sequenza
		static command_request_index command_request = command_request_index::NO_COMMAND;
		static sequence_activation_status command_status = sequence_activation_status::SEQUENCE_NONE; //!< This is the status of the execution command
		static bool busy = false;
		static unsigned char sequence = 0;
		static Result result;



		static void CommandExecutionActivateFilamentDetectionSequence(void);
		static void CommandExecutionActivateFilamentSelectionSequence(void);
		static void CommandExecutionActivateFilamentTargetSequence(void);
		static void CommandExecutionActivateFilamentSyncSequence(void);
		

		// Funzioni di gestione dlla sequenza
		static void CommandExecutionLoop(void) {
			switch (command_request) {
			case command_request_index::NO_COMMAND:
				CommandsExecution::busy = false;
				break;

			case command_request_index::ACTIVATE_FILAMENT_DETECTION:
				CommandExecutionActivateFilamentDetectionSequence();
				break;

			case command_request_index::ACTIVATE_FILAMENT_SELECTION:
				CommandExecutionActivateFilamentSelectionSequence();
				break;

			case command_request_index::ACTIVATE_FILAMENT_TARGET:
				CommandExecutionActivateFilamentTargetSequence();
				break;

			case command_request_index::ACTIVATE_FILAMENT_SYNC:
				CommandExecutionActivateFilamentSyncSequence();
				break;

		
				// Reset di un comando non valido
			default:
				CommandsExecution::command_request = command_request_index::NO_COMMAND;
				CommandsExecution::busy = false;
				break;

			}
		}

		static command_request_index getCommandExecution(void) { return command_request; }

		// Parameteri dei comandi della sequenza
		static filament_selection focus;
		static bool warmup;
		static unsigned short current_ma;
		static unsigned short tmo_ms;
	};

	PCB336() : CanDeviceProtocol(0x18, L"Filament")
	{
		// Data initializtion
		
	}
	static PCB336^ device = gcnew PCB336();

	literal int max_num_error_resets = 5; //!< Maximum number of attempts to reset a pending error condition

protected: 
	void resetLoop(void) override;//!< This is the Base class resetLoop override function
	void runningLoop(void) override;//!< This is the Base Class override function to handle the normal operation workflow 
	bool configurationLoop(void) override;//!< This is the Base Class override function to handle the device configuration


private:
	static ProtocolStructure protocol; // This is the structure with the Status register info
	static int  error_count = 0;

public:
	static CommandsExecution::sequence_activation_status GetCommandSequenceStatus(void) { return CommandsExecution::command_status; }
	
	static bool ActivateFilamentDetection(void) {
		// VErifica se un comando è in corso di esecuzione
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB336: ActivateFilamentDetection - Procedure Busy.");
			return false;
		}

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_FILAMENT_DETECTION;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;
		return true;
	}

	static bool ActivateFilamentSelection(filament_selection focus, bool warmup) {
		// VErifica se un comando è in corso di esecuzione
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB336: ActivateFilamentSelection - Procedure Busy.");
			return false;
		}

		// Imposta i parametri della sequenzq
		CommandsExecution::focus = focus;
		CommandsExecution::warmup = warmup;

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_FILAMENT_SELECTION;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;
		return true;
	}

	static bool ActivateFilamentTarget(unsigned short current_ma, unsigned short tmo_ms) {
		// VErifica se un comando è in corso di esecuzione
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB336: ActivateFilamentTarget - Procedure Busy.");
			return false;
		}

		// Imposta i parametri della sequenzq
		CommandsExecution::current_ma = current_ma;
		CommandsExecution::tmo_ms = tmo_ms;

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_FILAMENT_TARGET;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;
		return true;
	}

	static bool ActivateFilamentSync(unsigned short current_ma, unsigned short tmo_ms) {
		// VErifica se un comando è in corso di esecuzione
		if (CommandsExecution::busy) {
			LogClass::logInFile("PCB336: ActivateFilamentSync - Procedure Busy.");
			return false;
		}

		// Imposta i parametri della sequenzq
		CommandsExecution::current_ma = current_ma;
		CommandsExecution::tmo_ms = tmo_ms;

		// Inizializzazione sequenze
		CommandsExecution::command_request = CommandsExecution::command_request_index::ACTIVATE_FILAMENT_SYNC;
		CommandsExecution::sequence = 0;
		CommandsExecution::busy = true;
		CommandsExecution::command_status = CommandsExecution::sequence_activation_status::SEQUENCE_RUNNING;
		return true;
	}

	
};

