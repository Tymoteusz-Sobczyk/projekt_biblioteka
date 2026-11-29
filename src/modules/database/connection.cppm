module;
#include <wx/wx.h>

export module connection;
import defines;

// --------------------------------------------------------
// Test login
#define PASS "1"

// --------------------------------------------------------

export class MyFrame : public wxFrame
{
public:
    MyFrame(const wxString &title);

private:
    wxButton *login_button;
    wxTextCtrl *text_input;
    void OnLogin(wxCommandEvent &event);
};

MyFrame::MyFrame(const wxString &title) : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(400, 150))
{
    wxPanel *panel = new wxPanel(this, wxID_ANY);

    text_input = new wxTextCtrl(panel, ID::ID_INPUT, "", wxDefaultPosition, wxSize(250, -1));
    text_input->SetHint("Enter database address");

    login_button = new wxButton(panel, ID::ID_LOGIN, wxT("Login"), wxPoint(5, 30));
    login_button->Bind(wxEVT_BUTTON, &MyFrame::OnLogin, this);

    // SetIcon(wxIcon(wxT("web.xpm")));

    login_button->SetFocus();
    Centre();
};

void MyFrame::OnLogin(wxCommandEvent &event)
{
    wxString input = text_input->GetValue();
    if (input != "")
    {
    }
    wxMessageBox("Entered value: " + input, "Input value");
};