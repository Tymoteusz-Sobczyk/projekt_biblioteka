module;
#include <pqxx/pqxx>
#include <wx/wx.h>

export module connection;
import defines;
import table;
import main_program;
import stream_handle;

session_info_t session_info = getSessionInfo();
export class LoginFrame : public wxFrame
{
public:
    LoginFrame(const wxString &title, std::optional<pqxx::connection> &database);

private:
    std::optional<pqxx::connection> &database;
    wxButton *login_button;
    wxTextCtrl *text_input_address;
    wxTextCtrl *text_input_database_name;
    wxTextCtrl *text_input_login;
    wxTextCtrl *text_input_password;
    void OnLogin(wxCommandEvent &event);
    // Loads default values
    session_info_t session_info = getSessionInfo();

    // This class handles events

    DECLARE_EVENT_TABLE()
};

// Event table
BEGIN_EVENT_TABLE(LoginFrame, wxFrame)

EVT_BUTTON(ID_LOGIN, LoginFrame::OnLogin)

END_EVENT_TABLE()

LoginFrame::LoginFrame(const wxString &title, std::optional<pqxx::connection> &database)
    : wxFrame(NULL, wxID_ANY, title, wxPoint(0, 0), wxSize(400, 500)), database(database)
{

    wxPanel *panel = new wxPanel(this, wxID_ANY);

    wxStaticText *address_label = new wxStaticText(panel, wxID_ANY, "Enter your database address: ", wxPoint(10, 0), wxSize(250, -1));

    text_input_address = new wxTextCtrl(panel, wxID_ANY, session_info.server_addr, wxPoint(10, 20), wxSize(250, -1));
    text_input_address->SetHint("e.g. 127.0.0.1");

    wxStaticText *database_name_label = new wxStaticText(panel, wxID_ANY, "Enter your database name: ", wxPoint(10, 50), wxSize(250, -1));

    text_input_database_name = new wxTextCtrl(panel, wxID_ANY, session_info.database_name, wxPoint(10, 70), wxSize(250, -1));
    text_input_database_name->SetHint("database...");

    wxStaticText *login_label = new wxStaticText(panel, wxID_ANY, "Enter your database account login: ", wxPoint(10, 100), wxSize(250, -1));

    text_input_login = new wxTextCtrl(panel, wxID_ANY, session_info.login, wxPoint(10, 120), wxSize(250, -1));
    text_input_login->SetHint("login...");

    wxStaticText *password_label = new wxStaticText(panel, wxID_ANY, "Enter your database account password: ", wxPoint(10, 150), wxSize(250, -1));

    text_input_password = new wxTextCtrl(panel, wxID_ANY, session_info.password, wxPoint(10, 170), wxSize(250, -1), wxTE_PASSWORD);
    text_input_password->SetHint("password...");

    login_button = new wxButton(panel, ID::ID_LOGIN, wxT("Connect"), wxPoint(10, 200));
    // SetIcon(wxIcon(wxT("web.xpm")));

    Centre();
};

void LoginFrame::OnLogin(wxCommandEvent &event)
{
    wxString address_input = text_input_address->GetValue();
    wxString login_input = text_input_login->GetValue();
    wxString password_input = text_input_password->GetValue();

    wxString connection_string = "host=" + session_info.server_addr + " port=5432 dbname=" + session_info.database_name + " user=" + session_info.login + " password=" + password_input;
    try
    {
        database.emplace(connection_string.ToStdString());
        wxMessageBox("Connected Succesfully!");
    }
    catch (const std::exception &e)
    {
        wxMessageBox(e.what(), "Connection Error!", wxOK | wxICON_ERROR, this);
        return;
    }

    mainFrame *main = new mainFrame(login_input, database, session_info);
    main->Show(true);

    wxTheApp->SetTopWindow(main);

    Close();
};