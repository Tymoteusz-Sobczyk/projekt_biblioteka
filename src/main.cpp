#include <wx/wx.h>

import connection;
class MyApp : public wxApp
{
public:
    bool OnInit() override;
};

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit()
{
    LoginFrame *simple = new LoginFrame(wxT("Simple App"));
    simple->Show(true);

    return true;
};
