module;
#include <pqxx/pqxx>
#include <wx/listbook.h>
#include <wx/statusbr.h>
#include <wx/wx.h>

export module main_program;
import defines;
import table;

export class mainFrame : public wxFrame
{
public:
    mainFrame(const wxString &title, std::optional<pqxx::connection> &database, session_info_t session_info);

private:
    std::optional<pqxx::connection> &database;
    session_info_t session_info;

    // DECLARE_EVENT_TABLE();
};

mainFrame::mainFrame(const wxString &title, std::optional<pqxx::connection> &database, session_info_t session_info)
    : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(800, 640)), database(database), session_info(session_info)
{
    wxListbook *notebook = new wxListbook(this, wxID_ANY, wxDefaultPosition, wxSize(300, 200));

    wxPanel *window1 = new wxPanel(notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSIMPLE_BORDER | wxTAB_TRAVERSAL);
    wxStaticText *window1_label = new wxStaticText(window1, wxID_ANY, "Okieno1", wxDefaultPosition, wxDefaultSize);
    createTable(window1, 10, 5);

    wxPanel *window2 = new wxPanel(notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSIMPLE_BORDER | wxTAB_TRAVERSAL);
    wxStaticText *window2_label = new wxStaticText(window2, wxID_ANY, "Okieno2", wxDefaultPosition, wxDefaultSize);

    wxPanel *window3 = new wxPanel(notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSIMPLE_BORDER | wxTAB_TRAVERSAL);
    wxStaticText *window3_label = new wxStaticText(window3, wxID_ANY, "Okieno3", wxDefaultPosition, wxDefaultSize);

    notebook->AddPage(window1, wxT("Okienko1"), true);
    notebook->AddPage(window2, wxT("Okienko2"), true);
    notebook->AddPage(window3, wxT("Okienko3"), true);

    wxStatusBar *statusBar = new wxStatusBar(this, wxID_ANY);
    this->SetStatusBar(statusBar);

    int widths[]{-2, -1, -1};
    statusBar->SetFieldsCount(WXSIZEOF(widths), widths);
    statusBar->SetStatusText(wxT("Hello, ") + session_info.user_name + wxT("!") wxT("\tserver: ") + session_info.database_name + wxT("\taddress: ") + session_info.server_addr, 0);
    statusBar->SetStatusText(wxT("Placeholder"), 1);

    Centre();
};
