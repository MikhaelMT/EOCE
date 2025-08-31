#pragma once

#include "MainFrame.h"

class AmmoAddDialog : public wxDialog
{
public:
    AmmoAddDialog(wxWindow* parent, AmmoFrame* ammoFrame, Database* db);

    void OnAddToTableButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnAddDispersionButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnAddEtaButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnAddAnglesButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteDispersionButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteEtaButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteAngleButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event));

    void OnClose(wxCloseEvent& event);
private:
    wxString GetDispCellContentsString(long row_number, int column);
    wxString GetEtaCellContentsString(long row_number, int column);
    wxString GetAngleCellContentsString(long row_number, int column);

    wxTextCtrl* nameTextCtrl;
    wxTextCtrl* caliberTextCtrl;
    wxTextCtrl* maxRangeTextCtrl;
    wxTextCtrl* massTextCtrl;
    wxTextCtrl* velocityTextCtrl;
    wxTextCtrl* rangeDispTextCtrl;
    wxTextCtrl* svTextCtrl;
    wxTextCtrl* sbTextCtrl;
    wxListCtrl* dispersionListCtrl;
    wxTextCtrl* rangeEtaTextCtrl;
    wxTextCtrl* etaTextCtrl;
    wxListCtrl* etaListCtrl;
    wxTextCtrl* rangeAngleTextCtrl;
    wxTextCtrl* anglesTextCtrl;
    wxListCtrl* anglesListCtrl;

    AmmoFrame* ammoFrame;
    Database* pDb;
    wxDECLARE_EVENT_TABLE();
};