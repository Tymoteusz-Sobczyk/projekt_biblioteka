#include <wx/wx.h>

enum class Event_id
{
    ID_HELLO = 1
};

class MyFrame : public wxFrame
{
public:
    MyFrame();

private:
    void onHello(wxCommandEvent &event);
    void onAbout(wxCommandEvent &event);
    void onExit(wxCommandEvent &event);
};

class MyApp : public wxApp
{
public:
    bool OnInit() override;
};

MyFrame::MyFrame() : wxFrame(nullptr, wxID_ANY, "Hello World")
{
    wxMenu *menuFile = new wxMenu();
    menuFile->Append(Event_id::ID_HELLO, "&Hello...\tctrl+H", "Help string shown in status bar for this menu item");

    menuFile->AppendSeparator();
    menuFile->Append(wxID_EXIT);

    wxMenu *menuHelp = new wxMenu();
    menuHelp->Append(wxID_ABOUT);

    wxMenuBar *menuBar = new wxMenuBar();

    menuBar->Append(menuFile, "&File");
    menuBar->Append(menuHelp, "&Help");

    SetMenuBar(menuBar);

    CreateStatusBar();
    SetStatusText("Welcome to wxWidgets!");

    Bind(wxEVT_MENU, &MyFrame::onHello, this, Event_id::ID_HELLO);
    Bind(wxEVT_MENU, &MyFrame::onAbout, this, wxID_ABOUT);
    Bind(wxEVT_MENU, &MyFrame::onExit, this, wxID_EXIT);
};

void MyFrame::onExit(wxCommandEvent &event)
{
    Close(true);
}

void MyFrame::onAbout(wxCommandEvent &event)
{
    wxMessageBox("This is a wxWidgets Hello World example",
                 "About Hello World", wxOK | wxICON_INFORMATION);
}

void MyFrame::onHello(wxCommandEvent &event)
{
    wxLogMessage("Hello world from wxWidgets!");
}

bool MyApp::OnInit()
{
    MyFrame *frame = new MyFrame();
    frame->Show();
    return true;
};

wxIMPLEMENT_APP(MyApp);
