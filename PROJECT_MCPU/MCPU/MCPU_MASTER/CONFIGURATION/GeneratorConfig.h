#pragma once
#include "ConfigFile.h"


/*
*/

ref class XM1016T_Config
{
public:
    literal System::String^ FILENAME = "XM1016T.cnf"; //!< This is the name of the configuration file
    literal int     FILE_REVISION = 1;

    // Parametro relativo al seriale del tubo calibrato
    literal System::String^ PARAM_SN_CONFIG = "TUBE_SN";
    literal System::String^ PARAM_SN_COMMENT = "This is the name of the Calibrated Tube";
    literal System::String^ PARAM_SN_DEFAULT = "TEMPLATE";

    // Presenza e utilizzo del filamento A Small (AS)
    literal System::String^ PARAM_FILAMENT_AS_CONFIG = "FILAMENT_AS";
    literal System::String^ PARAM_FILAMENT_AS_COMMENT = "This is the filament A Small related data";
    literal System::String^ PARAM_FILAMENT_AS_PRESENCE_DEFAULT = "YES";
    literal System::String^ PARAM_FILAMENT_AS_CURRENT_DEFAULT = "5000";
    literal System::String^ PARAM_FILAMENT_AS_Z_DEFAULT = "3.0";

    // Presenza e utilizzo del filamento A Large (AL)
    literal System::String^ PARAM_FILAMENT_AL_CONFIG = "FILAMENT_AL";
    literal System::String^ PARAM_FILAMENT_AL_COMMENT = "This is the filament A large related data";
    literal System::String^ PARAM_FILAMENT_AL_PRESENCE_DEFAULT = "YES";
    literal System::String^ PARAM_FILAMENT_AL_CURRENT_DEFAULT = "5000";
    literal System::String^ PARAM_FILAMENT_AL_Z_DEFAULT = "3.0";

    // Presenza e utilizzo del filamento B Small (BS)
    literal System::String^ PARAM_FILAMENT_BS_CONFIG = "FILAMENT_BS";
    literal System::String^ PARAM_FILAMENT_BS_COMMENT = "This is the filament B Small related data";
    literal System::String^ PARAM_FILAMENT_BS_PRESENCE_DEFAULT = "NO";
    literal System::String^ PARAM_FILAMENT_BS_CURRENT_DEFAULT = "0";
    literal System::String^ PARAM_FILAMENT_BS_Z_DEFAULT = "0";

    // Presenza e utilizzo del filamento B Large (BL)
    literal System::String^ PARAM_FILAMENT_BL_CONFIG = "FILAMENT_BL";
    literal System::String^ PARAM_FILAMENT_BL_COMMENT = "This is the filament B large related data";
    literal System::String^ PARAM_FILAMENT_BL_PRESENCE_DEFAULT = "NO";
    literal System::String^ PARAM_FILAMENT_BL_CURRENT_DEFAULT = "0";
    literal System::String^ PARAM_FILAMENT_BL_Z_DEFAULT = "0";

    // target corrente anodica fuoco piccolo
    literal System::String^ PARAM_LOAD_SMALL_CONFIG = "LOAD_SMALL";
    literal System::String^ PARAM_LOAD_SMALL_COMMENT = "This is the load curve of the Small focus";
    literal System::String^ PARAM_LOAD_SMALL_20KV_DEFAULT = "40";
    literal System::String^ PARAM_LOAD_SMALL_21KV_DEFAULT = "40";
    literal System::String^ PARAM_LOAD_SMALL_22KV_DEFAULT = "40";
    literal System::String^ PARAM_LOAD_SMALL_23KV_DEFAULT = "40";
    literal System::String^ PARAM_LOAD_SMALL_24KV_DEFAULT = "40";
    literal System::String^ PARAM_LOAD_SMALL_25KV_DEFAULT = "40";
    literal System::String^ PARAM_LOAD_SMALL_26KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_27KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_28KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_29KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_30KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_31KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_32KV_DEFAULT = "65";
    literal System::String^ PARAM_LOAD_SMALL_33KV_DEFAULT = "65";
    literal System::String^ PARAM_LOAD_SMALL_34KV_DEFAULT = "65";
    literal System::String^ PARAM_LOAD_SMALL_35KV_DEFAULT = "65";
    literal System::String^ PARAM_LOAD_SMALL_36KV_DEFAULT = "65";
    literal System::String^ PARAM_LOAD_SMALL_37KV_DEFAULT = "55";
    literal System::String^ PARAM_LOAD_SMALL_38KV_DEFAULT = "55";
    literal System::String^ PARAM_LOAD_SMALL_39KV_DEFAULT = "55";
    literal System::String^ PARAM_LOAD_SMALL_40KV_DEFAULT = "55";
    literal System::String^ PARAM_LOAD_SMALL_41KV_DEFAULT = "55";
    literal System::String^ PARAM_LOAD_SMALL_42KV_DEFAULT = "55";
    literal System::String^ PARAM_LOAD_SMALL_43KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_44KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_45KV_DEFAULT = "50";
    literal System::String^ PARAM_LOAD_SMALL_46KV_DEFAULT = "42";
    literal System::String^ PARAM_LOAD_SMALL_47KV_DEFAULT = "42";
    literal System::String^ PARAM_LOAD_SMALL_48KV_DEFAULT = "42";
    literal System::String^ PARAM_LOAD_SMALL_49KV_DEFAULT = "42";

    // target corrente anodica fuoco grande
    literal System::String^ PARAM_LOAD_LARGE_CONFIG = "LOAD_LARGE";
    literal System::String^ PARAM_LOAD_LARGE_COMMENT = "This is the load curve of the large focus";
    literal System::String^ PARAM_LOAD_LARGE_20KV_DEFAULT = "100";
    literal System::String^ PARAM_LOAD_LARGE_21KV_DEFAULT = "105";
    literal System::String^ PARAM_LOAD_LARGE_22KV_DEFAULT = "105";
    literal System::String^ PARAM_LOAD_LARGE_23KV_DEFAULT = "105";
    literal System::String^ PARAM_LOAD_LARGE_24KV_DEFAULT = "105";
    literal System::String^ PARAM_LOAD_LARGE_25KV_DEFAULT = "120";
    literal System::String^ PARAM_LOAD_LARGE_26KV_DEFAULT = "120";
    literal System::String^ PARAM_LOAD_LARGE_27KV_DEFAULT = "120";
    literal System::String^ PARAM_LOAD_LARGE_28KV_DEFAULT = "145";
    literal System::String^ PARAM_LOAD_LARGE_29KV_DEFAULT = "145";
    literal System::String^ PARAM_LOAD_LARGE_30KV_DEFAULT = "145";
    literal System::String^ PARAM_LOAD_LARGE_31KV_DEFAULT = "145";
    literal System::String^ PARAM_LOAD_LARGE_32KV_DEFAULT = "145";
    literal System::String^ PARAM_LOAD_LARGE_33KV_DEFAULT = "125";
    literal System::String^ PARAM_LOAD_LARGE_34KV_DEFAULT = "125";
    literal System::String^ PARAM_LOAD_LARGE_35KV_DEFAULT = "125";
    literal System::String^ PARAM_LOAD_LARGE_36KV_DEFAULT = "100";
    literal System::String^ PARAM_LOAD_LARGE_37KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_38KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_39KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_40KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_41KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_42KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_43KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_44KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_45KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_46KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_47KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_48KV_DEFAULT = "80";
    literal System::String^ PARAM_LOAD_LARGE_49KV_DEFAULT = "80";

    // target corrente anodica fuoco grande tomo
    literal System::String^ PARAM_LOAD_TOMO_CONFIG = "LOAD_TOMO";
    literal System::String^ PARAM_LOAD_TOMO_COMMENT = "This is the load curve of the tomo";
    literal System::String^ PARAM_LOAD_TOMO_20KV_DEFAULT = "100";
    literal System::String^ PARAM_LOAD_TOMO_21KV_DEFAULT = "110";
    literal System::String^ PARAM_LOAD_TOMO_22KV_DEFAULT = "110";
    literal System::String^ PARAM_LOAD_TOMO_23KV_DEFAULT = "120";
    literal System::String^ PARAM_LOAD_TOMO_24KV_DEFAULT = "130";
    literal System::String^ PARAM_LOAD_TOMO_25KV_DEFAULT = "130";
    literal System::String^ PARAM_LOAD_TOMO_26KV_DEFAULT = "140";
    literal System::String^ PARAM_LOAD_TOMO_27KV_DEFAULT = "150";
    literal System::String^ PARAM_LOAD_TOMO_28KV_DEFAULT = "160";
    literal System::String^ PARAM_LOAD_TOMO_29KV_DEFAULT = "160";
    literal System::String^ PARAM_LOAD_TOMO_30KV_DEFAULT = "170";
    literal System::String^ PARAM_LOAD_TOMO_31KV_DEFAULT = "180";
    literal System::String^ PARAM_LOAD_TOMO_32KV_DEFAULT = "190";
    literal System::String^ PARAM_LOAD_TOMO_33KV_DEFAULT = "190";
    literal System::String^ PARAM_LOAD_TOMO_34KV_DEFAULT = "190";
    literal System::String^ PARAM_LOAD_TOMO_35KV_DEFAULT = "190";
    literal System::String^ PARAM_LOAD_TOMO_36KV_DEFAULT = "190";
    literal System::String^ PARAM_LOAD_TOMO_37KV_DEFAULT = "180";
    literal System::String^ PARAM_LOAD_TOMO_38KV_DEFAULT = "180";
    literal System::String^ PARAM_LOAD_TOMO_39KV_DEFAULT = "180";
    literal System::String^ PARAM_LOAD_TOMO_40KV_DEFAULT = "170";
    literal System::String^ PARAM_LOAD_TOMO_41KV_DEFAULT = "170";
    literal System::String^ PARAM_LOAD_TOMO_42KV_DEFAULT = "160";
    literal System::String^ PARAM_LOAD_TOMO_43KV_DEFAULT = "160";
    literal System::String^ PARAM_LOAD_TOMO_44KV_DEFAULT = "150";
    literal System::String^ PARAM_LOAD_TOMO_45KV_DEFAULT = "150";
    literal System::String^ PARAM_LOAD_TOMO_46KV_DEFAULT = "150";
    literal System::String^ PARAM_LOAD_TOMO_47KV_DEFAULT = "140";
    literal System::String^ PARAM_LOAD_TOMO_48KV_DEFAULT = "140";
    literal System::String^ PARAM_LOAD_TOMO_49KV_DEFAULT = "140";


    // calibrazione corrente anodica fuoco piccolo
    literal System::String^ PARAM_CALIB_SMALL_CONFIG = "CALIB_SMALL";
    literal System::String^ PARAM_CALIB_SMALL_COMMENT = "This is the calibrated filament curve of the Small focus";
    literal System::String^ PARAM_CALIB_SMALL_20KV_DEFAULT = "4";
    literal System::String^ PARAM_CALIB_SMALL_21KV_DEFAULT = "3.95";
    literal System::String^ PARAM_CALIB_SMALL_22KV_DEFAULT = "3.9";
    literal System::String^ PARAM_CALIB_SMALL_23KV_DEFAULT = "3.85";
    literal System::String^ PARAM_CALIB_SMALL_24KV_DEFAULT = "3.8";
    literal System::String^ PARAM_CALIB_SMALL_25KV_DEFAULT = "3.75";
    literal System::String^ PARAM_CALIB_SMALL_26KV_DEFAULT = "4";
    literal System::String^ PARAM_CALIB_SMALL_27KV_DEFAULT = "3.95";
    literal System::String^ PARAM_CALIB_SMALL_28KV_DEFAULT = "3.9";
    literal System::String^ PARAM_CALIB_SMALL_29KV_DEFAULT = "3.85";
    literal System::String^ PARAM_CALIB_SMALL_30KV_DEFAULT = "3.8";
    literal System::String^ PARAM_CALIB_SMALL_31KV_DEFAULT = "3.75";
    literal System::String^ PARAM_CALIB_SMALL_32KV_DEFAULT = "4";
    literal System::String^ PARAM_CALIB_SMALL_33KV_DEFAULT = "3.95";
    literal System::String^ PARAM_CALIB_SMALL_34KV_DEFAULT = "3.9";
    literal System::String^ PARAM_CALIB_SMALL_35KV_DEFAULT = "3.85";
    literal System::String^ PARAM_CALIB_SMALL_36KV_DEFAULT = "3.8";
    literal System::String^ PARAM_CALIB_SMALL_37KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_38KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_39KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_40KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_41KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_42KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_43KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_44KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_45KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_SMALL_46KV_DEFAULT = "3.65";
    literal System::String^ PARAM_CALIB_SMALL_47KV_DEFAULT = "3.65";
    literal System::String^ PARAM_CALIB_SMALL_48KV_DEFAULT = "3.65";
    literal System::String^ PARAM_CALIB_SMALL_49KV_DEFAULT = "3.65";

    // calibrazione corrente anodica fuoco grande
    literal System::String^ PARAM_CALIB_LARGE_CONFIG = "CALIB_LARGE";
    literal System::String^ PARAM_CALIB_LARGE_COMMENT = "This is the calibrated filament curve of the large focus";
    literal System::String^ PARAM_CALIB_LARGE_20KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_LARGE_21KV_DEFAULT = "4.08";
    literal System::String^ PARAM_CALIB_LARGE_22KV_DEFAULT = "4.06";
    literal System::String^ PARAM_CALIB_LARGE_23KV_DEFAULT = "4.04";
    literal System::String^ PARAM_CALIB_LARGE_24KV_DEFAULT = "4.02";
    literal System::String^ PARAM_CALIB_LARGE_25KV_DEFAULT = "4.00";
    literal System::String^ PARAM_CALIB_LARGE_26KV_DEFAULT = "4.05";
    literal System::String^ PARAM_CALIB_LARGE_27KV_DEFAULT = "4.05";
    literal System::String^ PARAM_CALIB_LARGE_28KV_DEFAULT = "4.09";
    literal System::String^ PARAM_CALIB_LARGE_29KV_DEFAULT = "4.07";
    literal System::String^ PARAM_CALIB_LARGE_30KV_DEFAULT = "4.04";
    literal System::String^ PARAM_CALIB_LARGE_31KV_DEFAULT = "4.02";
    literal System::String^ PARAM_CALIB_LARGE_32KV_DEFAULT = "4.00";
    literal System::String^ PARAM_CALIB_LARGE_33KV_DEFAULT = "3.9";
    literal System::String^ PARAM_CALIB_LARGE_34KV_DEFAULT = "3.9";
    literal System::String^ PARAM_CALIB_LARGE_35KV_DEFAULT = "3.9";
    literal System::String^ PARAM_CALIB_LARGE_36KV_DEFAULT = "3.82";
    literal System::String^ PARAM_CALIB_LARGE_37KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_38KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_39KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_40KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_41KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_42KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_43KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_44KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_45KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_46KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_47KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_48KV_DEFAULT = "3.7";
    literal System::String^ PARAM_CALIB_LARGE_49KV_DEFAULT = "3.7";

    // calibrazione corrente anodica tomo
    literal System::String^ PARAM_CALIB_TOMO_CONFIG = "CALIB_TOMO";
    literal System::String^ PARAM_CALIB_TOMO_COMMENT = "This is the calibrated filament curve of the tomo ";
    literal System::String^ PARAM_CALIB_TOMO_20KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_21KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_22KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_23KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_24KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_25KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_26KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_27KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_28KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_29KV_DEFAULT = "4.12";
    literal System::String^ PARAM_CALIB_TOMO_30KV_DEFAULT = "4.15";
    literal System::String^ PARAM_CALIB_TOMO_31KV_DEFAULT = "4.2";
    literal System::String^ PARAM_CALIB_TOMO_32KV_DEFAULT = "4.15";
    literal System::String^ PARAM_CALIB_TOMO_33KV_DEFAULT = "4.14";
    literal System::String^ PARAM_CALIB_TOMO_34KV_DEFAULT = "4.13";
    literal System::String^ PARAM_CALIB_TOMO_35KV_DEFAULT = "4.11";
    literal System::String^ PARAM_CALIB_TOMO_36KV_DEFAULT = "4.1";
    literal System::String^ PARAM_CALIB_TOMO_37KV_DEFAULT = "4.05";
    literal System::String^ PARAM_CALIB_TOMO_38KV_DEFAULT = "4.05";
    literal System::String^ PARAM_CALIB_TOMO_39KV_DEFAULT = "4.05";
    literal System::String^ PARAM_CALIB_TOMO_40KV_DEFAULT = "3.99";
    literal System::String^ PARAM_CALIB_TOMO_41KV_DEFAULT = "3.98";
    literal System::String^ PARAM_CALIB_TOMO_42KV_DEFAULT = "3.97";
    literal System::String^ PARAM_CALIB_TOMO_43KV_DEFAULT = "3.96";
    literal System::String^ PARAM_CALIB_TOMO_44KV_DEFAULT = "3.95";
    literal System::String^ PARAM_CALIB_TOMO_45KV_DEFAULT = "3.94";
    literal System::String^ PARAM_CALIB_TOMO_46KV_DEFAULT = "3.93";
    literal System::String^ PARAM_CALIB_TOMO_47KV_DEFAULT = "3.92";
    literal System::String^ PARAM_CALIB_TOMO_48KV_DEFAULT = "3.91";
    literal System::String^ PARAM_CALIB_TOMO_49KV_DEFAULT = "3.9";

    static ConfigFile^ Configuration = gcnew ConfigFile(FILENAME, FILE_REVISION,
        CONFIG_FILE_DESCRIPTOR
        {
            // Parametro relativo al seriale del tubo calibrato
            CONFIG_FILE_ITEM(PARAM_SN_CONFIG, PARAM_SN_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_SN_DEFAULT
            }),

            // Presenza e utilizzo del filamento A Small
            CONFIG_FILE_ITEM(PARAM_FILAMENT_AS_CONFIG, PARAM_FILAMENT_AS_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_FILAMENT_AS_PRESENCE_DEFAULT,
            PARAM_FILAMENT_AS_CURRENT_DEFAULT,
            PARAM_FILAMENT_AS_Z_DEFAULT            
            }),

            // Presenza e utilizzo del filamento A Large
            CONFIG_FILE_ITEM(PARAM_FILAMENT_AL_CONFIG, PARAM_FILAMENT_AL_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_FILAMENT_AL_PRESENCE_DEFAULT,
            PARAM_FILAMENT_AL_CURRENT_DEFAULT,
            PARAM_FILAMENT_AL_Z_DEFAULT
            }),

            // Presenza e utilizzo del filamento B Small
            CONFIG_FILE_ITEM(PARAM_FILAMENT_BS_CONFIG, PARAM_FILAMENT_BS_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_FILAMENT_BS_PRESENCE_DEFAULT,
            PARAM_FILAMENT_BS_CURRENT_DEFAULT,
            PARAM_FILAMENT_BS_Z_DEFAULT
            }),

            // Presenza e utilizzo del filamento B Large
            CONFIG_FILE_ITEM(PARAM_FILAMENT_BL_CONFIG, PARAM_FILAMENT_BL_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_FILAMENT_BL_PRESENCE_DEFAULT,
            PARAM_FILAMENT_BL_CURRENT_DEFAULT,
            PARAM_FILAMENT_BL_Z_DEFAULT
            }),
           
            // target corrente anodica fuoco piccolo
            CONFIG_FILE_ITEM(PARAM_LOAD_SMALL_CONFIG, PARAM_LOAD_SMALL_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_LOAD_SMALL_20KV_DEFAULT,
            PARAM_LOAD_SMALL_21KV_DEFAULT,
            PARAM_LOAD_SMALL_22KV_DEFAULT,
            PARAM_LOAD_SMALL_23KV_DEFAULT,
            PARAM_LOAD_SMALL_24KV_DEFAULT,
            PARAM_LOAD_SMALL_25KV_DEFAULT,
            PARAM_LOAD_SMALL_26KV_DEFAULT,
            PARAM_LOAD_SMALL_27KV_DEFAULT,
            PARAM_LOAD_SMALL_28KV_DEFAULT,
            PARAM_LOAD_SMALL_29KV_DEFAULT,
            PARAM_LOAD_SMALL_30KV_DEFAULT,
            PARAM_LOAD_SMALL_31KV_DEFAULT,
            PARAM_LOAD_SMALL_32KV_DEFAULT,
            PARAM_LOAD_SMALL_33KV_DEFAULT,
            PARAM_LOAD_SMALL_34KV_DEFAULT,
            PARAM_LOAD_SMALL_35KV_DEFAULT,
            PARAM_LOAD_SMALL_36KV_DEFAULT,
            PARAM_LOAD_SMALL_37KV_DEFAULT,
            PARAM_LOAD_SMALL_38KV_DEFAULT,
            PARAM_LOAD_SMALL_39KV_DEFAULT,
            PARAM_LOAD_SMALL_40KV_DEFAULT,
            PARAM_LOAD_SMALL_41KV_DEFAULT,
            PARAM_LOAD_SMALL_42KV_DEFAULT,
            PARAM_LOAD_SMALL_43KV_DEFAULT,
            PARAM_LOAD_SMALL_44KV_DEFAULT,
            PARAM_LOAD_SMALL_45KV_DEFAULT,
            PARAM_LOAD_SMALL_46KV_DEFAULT,
            PARAM_LOAD_SMALL_47KV_DEFAULT,
            PARAM_LOAD_SMALL_48KV_DEFAULT,
            PARAM_LOAD_SMALL_49KV_DEFAULT
            }),

            // target corrente anodica fuoco grande
            CONFIG_FILE_ITEM(PARAM_LOAD_LARGE_CONFIG, PARAM_LOAD_LARGE_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_LOAD_LARGE_20KV_DEFAULT,
            PARAM_LOAD_LARGE_21KV_DEFAULT,
            PARAM_LOAD_LARGE_22KV_DEFAULT,
            PARAM_LOAD_LARGE_23KV_DEFAULT,
            PARAM_LOAD_LARGE_24KV_DEFAULT,
            PARAM_LOAD_LARGE_25KV_DEFAULT,
            PARAM_LOAD_LARGE_26KV_DEFAULT,
            PARAM_LOAD_LARGE_27KV_DEFAULT,
            PARAM_LOAD_LARGE_28KV_DEFAULT,
            PARAM_LOAD_LARGE_29KV_DEFAULT,
            PARAM_LOAD_LARGE_30KV_DEFAULT,
            PARAM_LOAD_LARGE_31KV_DEFAULT,
            PARAM_LOAD_LARGE_32KV_DEFAULT,
            PARAM_LOAD_LARGE_33KV_DEFAULT,
            PARAM_LOAD_LARGE_34KV_DEFAULT,
            PARAM_LOAD_LARGE_35KV_DEFAULT,
            PARAM_LOAD_LARGE_36KV_DEFAULT,
            PARAM_LOAD_LARGE_37KV_DEFAULT,
            PARAM_LOAD_LARGE_38KV_DEFAULT,
            PARAM_LOAD_LARGE_39KV_DEFAULT,
            PARAM_LOAD_LARGE_40KV_DEFAULT,
            PARAM_LOAD_LARGE_41KV_DEFAULT,
            PARAM_LOAD_LARGE_42KV_DEFAULT,
            PARAM_LOAD_LARGE_43KV_DEFAULT,
            PARAM_LOAD_LARGE_44KV_DEFAULT,
            PARAM_LOAD_LARGE_45KV_DEFAULT,
            PARAM_LOAD_LARGE_46KV_DEFAULT,
            PARAM_LOAD_LARGE_47KV_DEFAULT,
            PARAM_LOAD_LARGE_48KV_DEFAULT,
            PARAM_LOAD_LARGE_49KV_DEFAULT
            }),

            // target corrente anodica fuoco tomo
            CONFIG_FILE_ITEM(PARAM_LOAD_TOMO_CONFIG, PARAM_LOAD_TOMO_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_LOAD_TOMO_20KV_DEFAULT,
            PARAM_LOAD_TOMO_21KV_DEFAULT,
            PARAM_LOAD_TOMO_22KV_DEFAULT,
            PARAM_LOAD_TOMO_23KV_DEFAULT,
            PARAM_LOAD_TOMO_24KV_DEFAULT,
            PARAM_LOAD_TOMO_25KV_DEFAULT,
            PARAM_LOAD_TOMO_26KV_DEFAULT,
            PARAM_LOAD_TOMO_27KV_DEFAULT,
            PARAM_LOAD_TOMO_28KV_DEFAULT,
            PARAM_LOAD_TOMO_29KV_DEFAULT,
            PARAM_LOAD_TOMO_30KV_DEFAULT,
            PARAM_LOAD_TOMO_31KV_DEFAULT,
            PARAM_LOAD_TOMO_32KV_DEFAULT,
            PARAM_LOAD_TOMO_33KV_DEFAULT,
            PARAM_LOAD_TOMO_34KV_DEFAULT,
            PARAM_LOAD_TOMO_35KV_DEFAULT,
            PARAM_LOAD_TOMO_36KV_DEFAULT,
            PARAM_LOAD_TOMO_37KV_DEFAULT,
            PARAM_LOAD_TOMO_38KV_DEFAULT,
            PARAM_LOAD_TOMO_39KV_DEFAULT,
            PARAM_LOAD_TOMO_40KV_DEFAULT,
            PARAM_LOAD_TOMO_41KV_DEFAULT,
            PARAM_LOAD_TOMO_42KV_DEFAULT,
            PARAM_LOAD_TOMO_43KV_DEFAULT,
            PARAM_LOAD_TOMO_44KV_DEFAULT,
            PARAM_LOAD_TOMO_45KV_DEFAULT,
            PARAM_LOAD_TOMO_46KV_DEFAULT,
            PARAM_LOAD_TOMO_47KV_DEFAULT,
            PARAM_LOAD_TOMO_48KV_DEFAULT,
            PARAM_LOAD_TOMO_49KV_DEFAULT
            }),




            // target corrente anodica fuoco piccolo
            CONFIG_FILE_ITEM(PARAM_CALIB_SMALL_CONFIG, PARAM_CALIB_SMALL_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_CALIB_SMALL_20KV_DEFAULT,
            PARAM_CALIB_SMALL_21KV_DEFAULT,
            PARAM_CALIB_SMALL_22KV_DEFAULT,
            PARAM_CALIB_SMALL_23KV_DEFAULT,
            PARAM_CALIB_SMALL_24KV_DEFAULT,
            PARAM_CALIB_SMALL_25KV_DEFAULT,
            PARAM_CALIB_SMALL_26KV_DEFAULT,
            PARAM_CALIB_SMALL_27KV_DEFAULT,
            PARAM_CALIB_SMALL_28KV_DEFAULT,
            PARAM_CALIB_SMALL_29KV_DEFAULT,
            PARAM_CALIB_SMALL_30KV_DEFAULT,
            PARAM_CALIB_SMALL_31KV_DEFAULT,
            PARAM_CALIB_SMALL_32KV_DEFAULT,
            PARAM_CALIB_SMALL_33KV_DEFAULT,
            PARAM_CALIB_SMALL_34KV_DEFAULT,
            PARAM_CALIB_SMALL_35KV_DEFAULT,
            PARAM_CALIB_SMALL_36KV_DEFAULT,
            PARAM_CALIB_SMALL_37KV_DEFAULT,
            PARAM_CALIB_SMALL_38KV_DEFAULT,
            PARAM_CALIB_SMALL_39KV_DEFAULT,
            PARAM_CALIB_SMALL_40KV_DEFAULT,
            PARAM_CALIB_SMALL_41KV_DEFAULT,
            PARAM_CALIB_SMALL_42KV_DEFAULT,
            PARAM_CALIB_SMALL_43KV_DEFAULT,
            PARAM_CALIB_SMALL_44KV_DEFAULT,
            PARAM_CALIB_SMALL_45KV_DEFAULT,
            PARAM_CALIB_SMALL_46KV_DEFAULT,
            PARAM_CALIB_SMALL_47KV_DEFAULT,
            PARAM_CALIB_SMALL_48KV_DEFAULT,
            PARAM_CALIB_SMALL_49KV_DEFAULT
            }),

            // target corrente anodica fuoco grande
            CONFIG_FILE_ITEM(PARAM_CALIB_LARGE_CONFIG, PARAM_CALIB_LARGE_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_CALIB_LARGE_20KV_DEFAULT,
            PARAM_CALIB_LARGE_21KV_DEFAULT,
            PARAM_CALIB_LARGE_22KV_DEFAULT,
            PARAM_CALIB_LARGE_23KV_DEFAULT,
            PARAM_CALIB_LARGE_24KV_DEFAULT,
            PARAM_CALIB_LARGE_25KV_DEFAULT,
            PARAM_CALIB_LARGE_26KV_DEFAULT,
            PARAM_CALIB_LARGE_27KV_DEFAULT,
            PARAM_CALIB_LARGE_28KV_DEFAULT,
            PARAM_CALIB_LARGE_29KV_DEFAULT,
            PARAM_CALIB_LARGE_30KV_DEFAULT,
            PARAM_CALIB_LARGE_31KV_DEFAULT,
            PARAM_CALIB_LARGE_32KV_DEFAULT,
            PARAM_CALIB_LARGE_33KV_DEFAULT,
            PARAM_CALIB_LARGE_34KV_DEFAULT,
            PARAM_CALIB_LARGE_35KV_DEFAULT,
            PARAM_CALIB_LARGE_36KV_DEFAULT,
            PARAM_CALIB_LARGE_37KV_DEFAULT,
            PARAM_CALIB_LARGE_38KV_DEFAULT,
            PARAM_CALIB_LARGE_39KV_DEFAULT,
            PARAM_CALIB_LARGE_40KV_DEFAULT,
            PARAM_CALIB_LARGE_41KV_DEFAULT,
            PARAM_CALIB_LARGE_42KV_DEFAULT,
            PARAM_CALIB_LARGE_43KV_DEFAULT,
            PARAM_CALIB_LARGE_44KV_DEFAULT,
            PARAM_CALIB_LARGE_45KV_DEFAULT,
            PARAM_CALIB_LARGE_46KV_DEFAULT,
            PARAM_CALIB_LARGE_47KV_DEFAULT,
            PARAM_CALIB_LARGE_48KV_DEFAULT,
            PARAM_CALIB_LARGE_49KV_DEFAULT
            }),

            // target corrente anodica fuoco tomo
            CONFIG_FILE_ITEM(PARAM_CALIB_TOMO_CONFIG, PARAM_CALIB_TOMO_COMMENT, CONFIG_FILE_DEFAULT{
            PARAM_CALIB_TOMO_20KV_DEFAULT,
            PARAM_CALIB_TOMO_21KV_DEFAULT,
            PARAM_CALIB_TOMO_22KV_DEFAULT,
            PARAM_CALIB_TOMO_23KV_DEFAULT,
            PARAM_CALIB_TOMO_24KV_DEFAULT,
            PARAM_CALIB_TOMO_25KV_DEFAULT,
            PARAM_CALIB_TOMO_26KV_DEFAULT,
            PARAM_CALIB_TOMO_27KV_DEFAULT,
            PARAM_CALIB_TOMO_28KV_DEFAULT,
            PARAM_CALIB_TOMO_29KV_DEFAULT,
            PARAM_CALIB_TOMO_30KV_DEFAULT,
            PARAM_CALIB_TOMO_31KV_DEFAULT,
            PARAM_CALIB_TOMO_32KV_DEFAULT,
            PARAM_CALIB_TOMO_33KV_DEFAULT,
            PARAM_CALIB_TOMO_34KV_DEFAULT,
            PARAM_CALIB_TOMO_35KV_DEFAULT,
            PARAM_CALIB_TOMO_36KV_DEFAULT,
            PARAM_CALIB_TOMO_37KV_DEFAULT,
            PARAM_CALIB_TOMO_38KV_DEFAULT,
            PARAM_CALIB_TOMO_39KV_DEFAULT,
            PARAM_CALIB_TOMO_40KV_DEFAULT,
            PARAM_CALIB_TOMO_41KV_DEFAULT,
            PARAM_CALIB_TOMO_42KV_DEFAULT,
            PARAM_CALIB_TOMO_43KV_DEFAULT,
            PARAM_CALIB_TOMO_44KV_DEFAULT,
            PARAM_CALIB_TOMO_45KV_DEFAULT,
            PARAM_CALIB_TOMO_46KV_DEFAULT,
            PARAM_CALIB_TOMO_47KV_DEFAULT,
            PARAM_CALIB_TOMO_48KV_DEFAULT,
            PARAM_CALIB_TOMO_49KV_DEFAULT
            }),

        }
    );
};
