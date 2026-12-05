module;
#include <pqxx/pqxx>
#include <wx/wx.h>

export module connection;
import defines;
import main_program;

export class LoginFrame : public wxFrame
{
public:
    LoginFrame(const wxString &title, std::optional<pqxx::connection> &database);

private:
    std::optional<pqxx::connection> &database;
    wxButton *login_button;
    wxTextCtrl *text_input_address;
    wxTextCtrl *text_input_login;
    wxTextCtrl *text_input_password;
    void OnLogin(wxCommandEvent &event);

    // This class handles events

    DECLARE_EVENT_TABLE()
};

// Event table
BEGIN_EVENT_TABLE(LoginFrame, wxFrame)

EVT_BUTTON(ID_LOGIN, LoginFrame::OnLogin)

END_EVENT_TABLE()

LoginFrame::LoginFrame(const wxString &title, std::optional<pqxx::connection> &database)
    : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(400, 250)), database(database)
{
    wxPanel *panel = new wxPanel(this, wxID_ANY);

    wxStaticText *address_label = new wxStaticText(panel, wxID_ANY, "Enter your database address: ", wxPoint(10, 0), wxSize(250, -1));

    text_input_address = new wxTextCtrl(panel, wxID_ANY, "127.0.0.1", wxPoint(10, 20), wxSize(250, -1));
    text_input_address->SetHint("e.g. 127.0.0.1");

    wxStaticText *login_label = new wxStaticText(panel, wxID_ANY, "Enter your database account login: ", wxPoint(10, 50), wxSize(250, -1));

    text_input_login = new wxTextCtrl(panel, wxID_ANY, "student", wxPoint(10, 70), wxSize(250, -1));
    text_input_login->SetHint("login...");

    wxStaticText *password_label = new wxStaticText(panel, wxID_ANY, "Enter your database account password: ", wxPoint(10, 100), wxSize(250, -1));

    text_input_password = new wxTextCtrl(panel, wxID_ANY, "student", wxPoint(10, 120), wxSize(250, -1), wxTE_PASSWORD);
    text_input_password->SetHint("password...");

    login_button = new wxButton(panel, ID::ID_LOGIN, wxT("Connect"), wxPoint(10, 150));
    // SetIcon(wxIcon(wxT("web.xpm")));

    Centre();
};

void LoginFrame::OnLogin(wxCommandEvent &event)
{
    wxString database_name_input = "cwiczenia";
    // placeholder db name
    wxString address_input = text_input_address->GetValue();
    wxString login_input = text_input_login->GetValue();
    wxString password_input = text_input_password->GetValue();

    wxString connection_string = "host=" + address_input + " port=5432 dbname=" + database_name_input + " user=" + login_input + " password=" + password_input;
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

    mainFrame *main = new mainFrame(login_input, database);
    main->Show(true);

    wxTheApp->SetTopWindow(main);

    Close();
};