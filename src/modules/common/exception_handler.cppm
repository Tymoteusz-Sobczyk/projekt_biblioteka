module;
#include <exception>
#include <iostream>
#include <pqxx/pqxx>
#include <wx/wx.h>
#include "wx/richmsgdlg.h"
export module exception_handler;

typedef struct exception_log_t
{
    // User friendly message
    std::string user_message;
    //Set only if exception is of SQL nature
    std::string query;
    std::string sqlstate;
    //Data for debugging
    std::string technical_message;
    //Should the app close?
    bool critical {false};

    bool sql_error {false};
}exception_log;

// Private function -----------------------------------------------------
exception_log inspectException(std::exception_ptr exception);

export void exceptionMessage(std::exception_ptr exception, wxWindow* parent)
{
    exception_log info = inspectException(exception);
    wxRichMessageDialog dialog_box(parent, wxString::FromUTF8(info.user_message), "Komunikat", wxOK | (info.critical ? wxICON_ERROR : wxICON_WARNING));

    std::string details = info.technical_message;
    if (info.sql_error)
    {
        details += "\nSQLSTATE: " + info.sqlstate;
        details += "\nQUERY: " + info.query;
    }

    if (!details.empty())
    {
        dialog_box.ShowDetailedText(wxString::FromUTF8(details));
    }

    dialog_box.ShowModal();
}

exception_log inspectException(std::exception_ptr exception)
{
    exception_log info;
    info.user_message = "Wystąpił nieoczekiwany błąd.";

    if (!exception)
    {
        info.technical_message = "No exception to handle";
        return info;
    }

    try
    {
        std::rethrow_exception(exception);
    } catch (const pqxx::foreign_key_violation& e){
        info.user_message = "Nie mozna wykonać tej operacji, ponieważ rekord jest powiązany z innymi danymi";
        info.sql_error = true;
        info.sqlstate = e.sqlstate();
        info.query = e.query();
        info.technical_message = e.what();
    } catch (const pqxx::unique_violation& e)
    {
        info.user_message = "Taki rekord już istnieje w bazie danych";
        info.sql_error = true;
        info.sqlstate = e.sqlstate();
        info.query = e.query();
        info.technical_message = e.what();
    }
    return info;
};