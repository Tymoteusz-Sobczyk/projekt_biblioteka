module;
#include <fstream>
#include <string>
#include <wx/wx.h>

export module stream_handle;
import defines;

// Length of this array has to be equal to amount of config variables!!
// global variable
std::string config_variables[5];

void getConfig();

export session_info_t getSessionInfo()
{
    getConfig();
    session_info_t session_info;

    session_info.database_name = wxString::FromUTF8(config_variables[0]);
    session_info.server_addr = wxString::FromUTF8(config_variables[1]);
    session_info.server_port = wxString::FromUTF8(config_variables[2]);
    session_info.login = wxString::FromUTF8(config_variables[3]);
    session_info.password = wxString::FromUTF8(config_variables[4]);

    return session_info;
};

void getConfig()
{

    std::string line;
    std::ifstream file("config.txt");

    int i = 0;
    while (std::getline(file, line))
    {
        // Find index of '=', at index + 1 starts the actual variable
        int token_position = line.find("=");
        std::string variable = line.substr(token_position + 1);
        config_variables[i++] = variable;
    }
    file.close();
};