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


	
	ref class ProtocolStructure {
	public:

		
		ref class StatusRegister {
		public:

			/// <summary>
			/// \ingroup PCB336_Module_Can_Interface
			/// STATUS REGISTER INDEX DESCRIPTION
			/// </summary>
			enum class register_index {
				SYSTEM_STATUS_IDX = 0,		  //!< SystemStatusRegister Address
				FILAMENT_MONITOR_IDX=1,       //!< FilamentMonitorRegister Address
				FILAMENT_DGN_IDX=2,           //!< FilamentDgnRegister Address
				FILAMENT_CALIB_IDX=3,         //!< FilamentCalibRegister Address
				FILAMENT_RESOLUT_IDX=4        //!< FilamentResolutRegister Address
			};

			/// <summary>
			/// \ingroup PCB336_Module_Can_Interface
			/// This is the principal Status Register used to monitor the genear internal status of the device
			/// 
			/// |Byte Order|Data Name|Description|
			/// |:--:|:--:|:--:|
			/// |0|activity|this is the current activity process. see \ref filament_activities|
			/// |1|selected|this is the current filament selected|
			/// |2.0|synch|the synch mode is activate on the device|
			/// |2.1|fault|the device is in fault condition|
			/// |3|-|-|
			/// 
			/// Read this register with read() method.
			/// 
			/// </summary>
			ref class SystemStatusRegister {				
			private:
				static bool decode(Register^ sys) {
					if (sys == nullptr) return false;
					activity = (filament_activities)sys->d0;
					selected = (filament_selection)sys->d1;
					synch_mode = (sys->d2 & 0x1) ? true : false;
					fault = (sys->d2 & 0x2) ? true : false;
					return true;
				}

				static Register^ encode(void) {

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
			public:
				static bool read(void) {
					decode(device->readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_DGN_IDX));
				}
				
				static filament_activities	activity;
				static filament_selection	selected;
				static bool					synch_mode;
				static bool					fault;
			};			
			
			ref class FilamentMonitorRegister {
			private:
				static bool decode(Register^ sys) {
					if (sys == nullptr) return false;
					monitor_ifil = (unsigned short)sys->d0 + 256 * (unsigned short)sys->d1;
					monitor_vfil = (unsigned short)sys->d2 + 256 * (unsigned short)sys->d3;
					return true;
				}

				static Register^ encode(void) {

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
			public:
				static bool read(void) {
					decode(device->readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_MONITOR_IDX));
				}

				static unsigned short monitor_ifil;
				static unsigned short monitor_vfil;
			};
			
			ref class FilamentDgnRegister {
			private:
				static bool decode(Register^ sys) {
					if (sys == nullptr) return false;
					filas_dgn = sys->d0;
					filal_dgn = sys->d1;
					filbs_dgn = sys->d2;
					filbl_dgn = sys->d3;
					return true;
				}

				static Register^ encode(void) {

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
			public:
				static bool read(void) {
					decode(device->readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_DGN_IDX));
				}

				static unsigned char  filas_dgn;
				static unsigned char  filal_dgn;
				static unsigned char  filbs_dgn;
				static unsigned char  filbl_dgn;
			};
			
			ref class FilamentCalibRegister {
			private:
				static bool decode(Register^ sys) {
					if (sys == nullptr) return false;
					calib_dac = (unsigned short)sys->d0 + 256 * (unsigned short)sys->d1;
					calib_ifil = (unsigned short)sys->d2 + 256 * (unsigned short)sys->d3;
					return true;
				}

				static Register^ encode(void) {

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
			public:
				static bool read(void) {
					decode(device->readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_CALIB_IDX));
				}

				static unsigned short calib_ifil;
				static unsigned short calib_dac;
			};
			
			ref class FilamentResolutRegister {
			private:
				static bool decode(Register^ sys) {
					if (sys == nullptr) return false;
					calib_max_current = (unsigned short)sys->d0 + 256 * (unsigned short)sys->d1;
					calib_resolution = (unsigned short)sys->d2 + 256 * (unsigned short)sys->d3;
					return true;
				}

				static Register^ encode(void) {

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
			public:
				static bool read(void) {
					decode(device->readStatusRegister((unsigned char)ProtocolStructure::StatusRegister::register_index::FILAMENT_RESOLUT_IDX));
				}

				static unsigned short calib_max_current;
				static unsigned short calib_resolution;
			};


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

