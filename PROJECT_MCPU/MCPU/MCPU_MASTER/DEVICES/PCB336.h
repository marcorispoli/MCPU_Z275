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
/// The Module monitors the actual status and possible faults detetcted by the filament board.
/// 
/// # Module Initialization Procedure
/// 
/// # Focus Selection Procedure
/// 
/// # Target Current Selection
/// 
/// # Filament Monitor
/// 
/// 
/// 
/// 
///  
/// 
/// 
/// 
/// # sections
/// 
/// 
ref class PCB336 : public CanDeviceProtocol
{
public:
	/// <summary>
	/// This class implement the protocol data structure as described in the protocol specification.
	/// </summary>
	ref class ProtocolStructure {
	public:

		ref class StatusRegister {
		public:

			/// <summary>
			/// This is the current filament operating mode.
			/// </summary>
			enum class filament_activities {
				FILSTAT_OFF = 0,		//!< The filament is off
				FILSTAT_DETECTING,      //!< The filament is detecting the current configuration
				FILSTAT_WARMING,		//!< The filament is in warming mode
				FILSTAT_SYNC,			//!< The filament is set in SYNCH mode with the PCB349 board
				FILSTAT_TARGET          //!< The filament is in target current
			};

			/// <summary>
			/// This is the current selected filament type
			/// </summary>
			enum class selected_filament {
				FILAMENT_AS = 0,		//!< The A Small is selected
				FILAMENT_AL,			//!< The A Large is selected
				FILAMENT_BS,			//!< The B Small is selected
				FILAMENT_BL				//!< The B Large is selected
			};

			enum class register_index {
				SYSTEM_STATUS_IDX = 0,
				FILAMENT_MONITOR_IDX,       //!< This is the Filament monitor register
				FILAMENT_DGN_IDX,           //!< This is the Filament diagnosys register
			};


			static bool decodeSystemStatusRegister(Register^ sys) {
				if (sys == nullptr) return false;


				activity = (filament_activities)sys->d0;
				selected = (selected_filament)sys->d1;

				target_activated = (sys->d2 & 0x1) ? true : false;
				sync_activated = (sys->d2 & 0x2) ? true : false;
				 

				return true;
			}

			Register^ encodeSystemStatusRegister(void) {

				// Creates a register with all bytes set to 0
				CanDeviceProtocol::Register^ sys = gcnew CanDeviceProtocol::Register;

				// Byte 0 of the register
				sys->d0 = (unsigned char)activity;
				sys->d1 = (unsigned char)selected;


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


			
			static filament_activities	activity;
			static selected_filament	selected;
			static bool					target_activated;
			static bool					sync_activated;

			static unsigned short monitor_ifil;
			static unsigned short monitor_vfil;

			static unsigned char  filas_dgn;
			static unsigned char  filal_dgn;
			static unsigned char  filbs_dgn;
			static unsigned char  filbl_dgn;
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
				FILAMENT_OFF,				//!< Switches Off the filament relay
				SELECT_FILAMENT,			//!< Selects a given filament then actibate the warming current to that filament
				SET_FILAMENT_CURRENT,		//!< Set the target current to the selected filament (synch os direct)				
				FILAMENT_DETECTION,			//!< Initialize the filament detection procedure
			};

			CanDeviceCommand^ encodeFilamentOff(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::FILAMENT_OFF, 0, 0, 0, 0);
			}
			
			CanDeviceCommand^ encodeSelectFilament(StatusRegister::selected_filament focus) {

				return gcnew CanDeviceCommand((unsigned char)command_index::SELECT_FILAMENT, (BYTE)focus, 0, 0, 0);
			}
			
			CanDeviceCommand^ encodeSetFilamentCurrent(unsigned short ma, unsigned char timeout, bool synch_mode) {
				BYTE maL = (ma & 0xFF);
				BYTE maH = ((ma >> 8) & 0xFF);
				return gcnew CanDeviceCommand((unsigned char)command_index::SET_FILAMENT_CURRENT, (BYTE)maL, (BYTE)maH, (BYTE)timeout, (BYTE) synch_mode);
			}

			CanDeviceCommand^ encodeFilamentDetection(void) {
				return gcnew CanDeviceCommand((unsigned char)command_index::FILAMENT_DETECTION, 0, 0, 0, 0);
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



		// Funzioni di gestione dlla sequenza
		static void CommandExecutionLoop(void) {
			switch (command_request) {
			case command_request_index::NO_COMMAND:
				CommandsExecution::busy = false;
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

	
	static ProtocolStructure::StatusRegister::filament_activities getFilamentActivity(void) {
		return protocol.status_register.activity;
	}

	static ProtocolStructure::StatusRegister::selected_filament getFilamentSelected(void) {
		return protocol.status_register.selected;
	}

	static unsigned short getMonitorCurrentMa(void) {
		return protocol.status_register.monitor_ifil;
	}

	static unsigned short getMonitorVoltageMv(void) {
		return protocol.status_register.monitor_vfil;
	}

	static unsigned short getFilASDetected(void) {
		return protocol.status_register.filas_dgn & 0x1;
	}
	static unsigned short getFilALDetected(void) {
		return protocol.status_register.filal_dgn & 0x1;
	}
	static unsigned short getFilBSDetected(void) {
		return protocol.status_register.filbs_dgn & 0x1;
	}
	static unsigned short getFilBLDetected(void) {
		return protocol.status_register.filbl_dgn & 0x1;
	}
};

