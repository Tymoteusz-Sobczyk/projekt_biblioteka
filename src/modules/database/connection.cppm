module;
#include <wx/wx.h>

export module connection;
import defines;

// --------------------------------------------------------
// Test login
#define PASS "1"

// --------------------------------------------------------

export class LoginFrame : public wxFrame
{
public:
    LoginFrame(const wxString &title);

private:
    wxButton *login_button;
    wxTextCtrl *text_input_address;
    wxTextCtrl *text_input_login;
    wxTextCtrl *text_input_password;
    void OnLogin(wxCommandEvent &event);
};

LoginFrame::LoginFrame(const wxString &title) : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(400, 250))
{
    wxPanel *panel = new wxPanel(this, wxID_ANY);

    wxStaticText *address_label = new wxStaticText(panel, wxID_ANY, "Enter your database address: ", wxPoint(10, 0), wxSize(250, -1));

    text_input_address = new wxTextCtrl(panel, ID::ID_INPUT, "", wxPoint(10, 20), wxSize(250, -1));
    text_input_address->SetHint("e.g. 127.0.0.1");

    wxStaticText *login_label = new wxStaticText(panel, wxID_ANY, "Enter your database account login: ", wxPoint(10, 50), wxSize(250, -1));

    text_input_login = new wxTextCtrl(panel, ID::ID_INPUT, "", wxPoint(10, 70), wxSize(250, -1));
    text_input_login->SetHint("e.g. login@example.com");

    wxStaticText *password_label = new wxStaticText(panel, wxID_ANY, "Enter your database account password: ", wxPoint(10, 100), wxSize(250, -1));

    text_input_password = new wxTextCtrl(panel, ID::ID_INPUT, "", wxPoint(10, 120), wxSize(250, -1));
    text_input_password->SetHint("e.g. password123");

    login_button = new wxButton(panel, ID::ID_LOGIN, wxT("Connect"), wxPoint(10, 150));
    login_button->Bind(wxEVT_BUTTON, &LoginFrame::OnLogin, this);
    // SetIcon(wxIcon(wxT("web.xpm")));

    Centre();
};

void LoginFrame::OnLogin(wxCommandEvent &event)
{
    wxString address_input = text_input_address->GetValue();
    wxString login_input = text_input_login->GetValue();
    wxString password_input = text_input_password->GetValue();
    wxMessageBox("address: " + address_input + "\nlogin: " + login_input + "\npassword: " + password_input, "Input values");
};