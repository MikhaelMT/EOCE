#pragma once

#include "MainFrame.h"


class AircraftAddDialog : public wxDialog
{
public:
    AircraftAddDialog(wxWindow* parent, AircraftFrame* aircraftFrame, Database* db);

    void OnAddToTableButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event));

    void OnClose(wxCloseEvent& event);
private:
    AircraftFrame* aircraftFrame;
    Database* pDb;
    wxDECLARE_EVENT_TABLE();
};