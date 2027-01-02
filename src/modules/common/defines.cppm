module;
#include <wx/wx.h>

export module defines;

export enum ID : int
{
    ID_LOGIN = 6001,
    ID_INPUT = 6002,
    ID_PREVIOUS = 6003,
    ID_NEXT = 6004,
    ID_CLEAR = 6005,
    ID_COMMIT = 6006,
    ID_SELECT = 6007,
    ID_DELETE1 = 6008,
    ID_DELETE2 = 6009,
    ID_DELETE3 = 6010,
    ID_DELETE4 = 6011,
    ID_DELETE5 = 6012,
    ID_DELETE6 = 6013,
    ID_DELETE7 = 6014,
    ID_DELETE8 = 6015,
    ID_DELETE9 = 6016,
    ID_DELETE10 = 6017,
};

export typedef struct session_info_t
{
    wxString login;
    wxString password;
    wxString database_name;
    wxString server_addr;
    wxString server_port;
} session_info_t;

export wxString books_query = wxT("SELECT k.id, k.tytuł, a.imie || ' ' || a.nazwisko as autor, g.nazwa, k.wydawnictwo, k.rok_wydania FROM książki as k LEFT JOIN gatunki g ON k.gatunek_id=g.id LEFT JOIN autorzy a ON k.autor_id=a.id LIMIT 10;");
export wxString books_cols_labels[] = {"id", "tytuł", "autor", "gatunek", "wydawnictwo", "rok_wydania"};