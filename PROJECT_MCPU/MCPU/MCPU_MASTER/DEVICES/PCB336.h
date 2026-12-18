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

/// <summary>
/// \defgroup PCB336_Module PCB336 Module Description
///
/// This module implements the data structures and functions to control the PCB336 board,
/// in charg of the tube filament control.
/// </summary>
/// 
/// # Overview
/// 
/// The PB336 board controls the X-RAY Tube filaments current.
/// The module is capable to select up to four different focuses:
/// + Small focus A;
/// + Large focus A;
/// + Small focus B;
/// + Large focus B;
/// 
/// Only one focus at a time can be selected for the exposure.
/// 
/// The selected filament will be automatically heated with a keping current
/// by the PCB336 board.
/// 
/// The module provides command to activate to a target current the selected filament
/// in two modes:
/// + Direct mode: the filament is set to the target current;
/// + Synch mode: the filament will be activated at the target current with external digital hardware line.
/// 
/// 
/// The Module monitors the actual status of the PCB336 board and possible detected faults .
/// 
/// # Module Initialization Procedure
/// 
/// The PCB336 board is capable to auto detect the presence of the X-RAY tubes.
/// 
/// The module, after the board initialization, automatically activate the filament detection procedure.
/// The current detected focuses will be set into the proper filament diagnostic Status register.
/// See ProtocolStructure::register_index::FILAMENT_DGN_IDX.
/// 
/// The Module will compare the detected filaments with the expected filament that should be active
/// that are set into the Generator.cnf configuration file. 
/// See the Generator configuration file section for details.
/// 
/// In case the detected focuses should not match with the configured focuses a 
/// System Error Message will be set:
/// + Notify::messages::ERROR_FILAMENT_MISSING
/// 
/// @remark in case the error should be activated, see the Gantry log for filament details.
/// 
/// The module implements an internal method to be called by a service module to 
/// manually activate such detection procedure:
/// + PCB336::ActivateFilamentDetectionProcedure();
/// 
/// @note in case the filaments should be properly detected, the Error condition will be cleared.   
/// 
/// See the Service section for details.
/// 
/// # Focus Selection Procedure
/// 
/// The module after initialization (and auto detection) will select a default focus. 
/// The default focus is selected based on a dedicated parameter in the Generator.cnf configuration file.
/// The selected focus will be automatically heated with a default current (usually set to 2A).
/// 
/// The module implements an internal method to select a given focus: this method will be used, 
/// other than this module, by the Exposure Module during the exposure preparation and eventually by any service module.
/// 
/// The selection method is the following: PCB336::SelectFilamentProcedure().
/// 
/// @remark this is a procedure that will take time to complete. The module using this method 
/// shall monitor the procedure completion befor to set the target filament current on this focus. 
/// 
/// # Target Current Selection
/// 
/// The module implements a method to activate a target current on the selected filament.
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
/// The module implements the following method to activate the target current: 
/// + PCB336:ActivateTargetCurrent();
/// 
/// ## Direct Mode
/// 
/// The target activation with the "Direct" mode simply set target current 
/// immediatelly after the setting command is send to the PCB336 board.
/// 
/// This command can be used in those case where the activation time 
/// can be immediate and should not be synchroonized with other events.
/// 
/// ## Sync Mode 
/// 
/// The target activation with the "Sync" mode provides the requested filament current to the 
/// PCB336 board. The board will activate the filament only when the synch digital signals 
/// coing from the PCB349 board will enable it. This feature allows to synchronize the filament 
/// generation with the generator timings. 
///  
/// 
/// # Filament Diagnostic Monitoring
/// 
/// 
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
		FILSTAT_PROCESSING,     //!< The filament is switching and selcting the focus 
		FILSTAT_KEEPING,		//!< The filament is in keeping mode
		FILSTAT_TARGET,         //!< The filament is at the target current (with timeout))    
	};

	enum class filament_dgn_bitfield {
		DETECTED = 0x1,			//!< The filament is detected connected
		MAX = 0x2,				//!< The filament current is at the maximum admittable level
		HIGH = 0x4,				//!< The filament current is higher than expected
		OPEN = 0x8,				//!< The filament results open
		LOW = 0x10,				//!< The filament current is lower than expected (is in auto calibration
	};


	/// <summary>
	/// This class implement the protocol data structure as described in the protocol specification.
	/// </summary>
	ref class ProtocolStructure {
	public:

		ref class StatusRegister {
		public:

			
			enum class register_index {
				SYSTEM_STATUS_IDX = 0,
				FILAMENT_MONITOR_IDX,       //!< This is the Filament monitor register
				FILAMENT_DGN_IDX,           //!< This is the Filament diagnosys register
				FILAMENT_CALIB_IDX,         //!< Filament Calibration Data
				FILAMENT_RESOLUT_IDX        //!< Filament Resolution Data
			};


			static bool decodeSystemStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;


				activity = (filament_activities)sys->d0;
				selected = (filament_selection)sys->d1;

				
				synch_mode = (sys->d2 & 0x1) ? true : false;
				fault = (sys->d2 & 0x2) ? true : false;
				

				return true;
			}

			Register^ encodeSystemStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				// Byte 0 of the register
				sys->d0 = (unsigned char)activity;
				sys->d1 = (unsigned char)selected;

				sys->d2 = 0;
				if (synch_mode) sys->d2 |= 1;
				if (fault) sys->d2 |= 2;
				sys->d3 = 0;

				// Returns the formatted register
				return sys;
			}

			static bool decodeMonitorStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;

				monitor_ifil = (unsigned short)sys->d0 + 256 * (unsigned short)sys->d1;
				monitor_vfil = (unsigned short)sys->d2 + 256 * (unsigned short)sys->d3;

				return true;
			}

			Register^ encodeMonitorStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				// Byte 0 of the register
				sys->d0 = (unsigned char)monitor_ifil;
				sys->d1 = (unsigned char)(monitor_ifil >> 8);
				sys->d2 = (unsigned char)monitor_vfil;
				sys->d3 = (unsigned char)(monitor_vfil >> 8);

				// Returns the formatted register
				return sys;
			}

			static bool decodeDgnStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;

				filas_dgn = sys->d0;
				filal_dgn = sys->d1;
				filbs_dgn = sys->d2;
				filbl_dgn = sys->d3;

				return true;
			}

			Register^ encodeDgnStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				// Byte 0 of the register
				sys->d0 = (unsigned char)filas_dgn;
				sys->d1 = (unsigned char)filal_dgn;
				sys->d2 = (unsigned char)filbs_dgn;
				sys->d3 = (unsigned char)filbl_dgn;

				// Returns the formatted register
				return sys;
			}

			static bool decodeCalibStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;
				calib_dac = (unsigned short)sys->d0 + 256 * (unsigned short)sys->d1;
				calib_ifil = (unsigned short)sys->d2 + 256 * (unsigned short)sys->d3;
				return true;
			}

			Register^ encodeCalibStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				// Byte 0 of the register
				sys->d0 = (unsigned char)calib_dac;
				sys->d1 = (unsigned char)(calib_dac >> 8);
				sys->d2 = (unsigned char)calib_ifil;
				sys->d3 = (unsigned char)(calib_ifil >> 8);


				// Returns the formatted register
				return sys;
			}
			static bool decodeResolutStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;
				calib_max_current = (unsigned short)sys->d0 + 256 * (unsigned short)sys->d1;
				calib_resolution = (unsigned short)sys->d2 + 256 * (unsigned short)sys->d3;
				return true;
			}

			Register^ encodeResolutStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				// Byte 0 of the register
				sys->d0 = (unsigned char)calib_max_current;
				sys->d1 = (unsigned char)(calib_max_current >> 8);
				sys->d2 = (unsigned char)calib_resolution;
				sys->d3 = (unsigned char)(calib_resolution >> 8);


				// Returns the formatted register
				return sys;
			}

			

			
			static filament_activities	activity;
			static filament_selection	selected;
			static bool					synch_mode;
			static bool					fault;

			static unsigned short monitor_ifil;
			static unsigned short monitor_vfil;

			static unsigned char  filas_dgn;
			static unsigned char  filal_dgn;
			static unsigned char  filbs_dgn;
			static unsigned char  filbl_dgn;

			static unsigned short calib_ifil;
			static unsigned short calib_dac;
			static unsigned short calib_max_current;
			static unsigned short calib_resolution;

		};


		ref class DataRegister {
		public:

			enum class register_index {
				SYSTEM_DATA_IDX = 0,
			};

			

		};

		ref class ParameterRegister {
		public:

			enum class register_index {

				PARAM_IDX = 0,
			};


			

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
				CMD_FILAMENT_OFF,			//!< Switches Off he filament
				CMD_FILAMENT_SELECT,		//!< Start the filament in keeping mode
				CMD_FILAMENT_SET_TARGET,	//!< Start the filament with a target current
				CMD_FILAMENT_DETECTION, 	//!< Initialize the filament detection
				CMD_FILAMENT_SYNC,          //!< Set the Sync Mode active
			};

			CanDeviceCommand^ encodeFilamentOff(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_OFF, 0, 0, 0, 0);
			}
			
			CanDeviceCommand^ encodeFilamentSelect(filament_selection focus, bool warmup) {

				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_SELECT, (BYTE)focus, (BYTE) warmup, 0, 0);
			}
			
			CanDeviceCommand^ encodeFilamentSetTargetCurrent(unsigned short ma, unsigned char tmo) {
				BYTE maL = (ma & 0xFF);
				BYTE maH = ((ma >> 8) & 0xFF);
				BYTE tmoL = (tmo & 0xFF);
				BYTE tmoH = ((tmo >> 8) & 0xFF);

				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_SET_TARGET, (BYTE)maL, (BYTE)maH, (BYTE)tmoL, (BYTE) tmoH);
			}


			CanDeviceCommand^ encodeFilamentSetSync(unsigned short ma, unsigned char tmo) {
				BYTE maL = (ma & 0xFF);
				BYTE maH = ((ma >> 8) & 0xFF);
				BYTE tmoL = (tmo & 0xFF);
				BYTE tmoH = ((tmo >> 8) & 0xFF);

				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_SYNC, (BYTE)maL, (BYTE)maH, (BYTE)tmoL, (BYTE)tmoH);
			}

			CanDeviceCommand^ encodeFilamentDetection(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::CMD_FILAMENT_DETECTION, 0, 0, 0, 0);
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

