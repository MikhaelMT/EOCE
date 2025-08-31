#include "MainFrame.h"

#include <wx/wxprec.h>
#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif // !WX_PRECOMP
#include "wx/xrc/xmlres.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include "logger.h"
#include "Geometry.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <map>



class EOCE : public wxApp
{
public:
    bool OnInit() override;
    int OnExit() override;
};

wxIMPLEMENT_APP(EOCE);

bool EOCE::OnInit()
{
    wxXmlResource::Get()->InitAllHandlers();
    wxXmlResource::Get()->SetFlags(wxXRC_USE_LOCALE | wxXRC_USE_ENVVARS);

    if (!wxXmlResource::Get()->LoadAllFiles("gui/xrc")) {
        Logger::writeLogData("GUI resources could not be loaded", spdlog::level::err);
        return false;
    }

    EOCEMainFrame* mainFrame = new EOCEMainFrame();
    mainFrame->Show(true);
    SetTopWindow(mainFrame);
    Logger::writeLogData("The application is running", spdlog::level::info);
    return true;

}

int EOCE::OnExit() {
    Logger::writeLogData("The application is ending", spdlog::level::info);
    return 0;
}