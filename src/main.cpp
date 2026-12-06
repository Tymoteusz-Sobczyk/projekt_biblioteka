#include <pqxx/pqxx>
#include <wx/wx.h>

import connection;
class MyApp : public wxApp
{
public:
    std::optional<pqxx::connection> database;
    bool OnInit() override;
};

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit()
{

    LoginFrame *simple = new LoginFrame(wxT("Simple App"), database);
    simple->Show(true);

    return true;
};
