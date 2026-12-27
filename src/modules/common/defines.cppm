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

export wxString books_query = wxT("SELECT k.id, k.tytuł, a.imie || ' ' || a.nazwisko as autor, g.nazwa, k.wydawnictwo, k.rok_wydania FROM książki as k LEFT JOIN gatunki g ON k.gatunek_id=g.id LEFT JOIN autorzy a ON k.autor_id=a.id;");
export wxString books_cols_labels[] = {"id", "tytuł", "autor", "gatunek", "wydawnictwo", "rok_wydania"};