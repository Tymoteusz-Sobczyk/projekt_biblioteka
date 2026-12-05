module;
#include <pqxx/pqxx>
#include <wx/wx.h>

export module main_program;
import defines;

export class mainFrame : public wxFrame
{
public:
    mainFrame(const wxString &title, std::optional<pqxx::connection> &database);

private:
    std::optional<pqxx::connection> &database;

    // DECLARE_EVENT_TABLE();
};

mainFrame::mainFrame(const wxString &title, std::optional<pqxx::connection> &database)
    : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(400, 250)), database(database)
{
    wxPanel *panel = new wxPanel(this, wxID_ANY);

    wxStaticText *address_label = new wxStaticText(panel, wxID_ANY, "Welcome to my app!", wxPoint(10, 0), wxSize(250, -1));
};
