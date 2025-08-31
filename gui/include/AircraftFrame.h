#pragma once

#include "MainFrame.h"

#include "wx/grid.h"

class Database;
class UAV;
class EOCEMainFrame;

class AircraftFrame : public wxFrame
{
public:
    AircraftFrame(wxWindow* parent, Database* db, std::shared_ptr<UAV> pUav, EOCEMainFrame* pMainFrame);

    void OnBackButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnNextButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnAddButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteKeyButtonClicked(wxKeyEvent& WXUNUSED(event));

    void FillGrid();

    void OnClose(wxCloseEvent& event);
private:
    std::shared_ptr<UAV> pUav = std::make_shared<UAV>();
    EOCEMainFrame* pMainFrame;

    wxStaticText* aircraftText;
    wxGrid* aircraftTable;

    Database* pDb;
    wxDECLARE_EVENT_TABLE();
};