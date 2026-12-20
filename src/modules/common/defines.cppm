module;
#include <wx/wx.h>

export module defines;

export enum ID : int
{
    ID_LOGIN = 6001,
    ID_INPUT = 6002,
};

export typedef struct session_info_t
{
    wxString login;
    wxString password;
    wxString database_name;
    wxString server_addr;
    wxString server_port;
} session_info_t;
