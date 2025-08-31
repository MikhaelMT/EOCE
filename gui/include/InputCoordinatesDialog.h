#pragma once

#include "MainFrame.h"

#include "wx/listctrl.h"

class EOCEMainFrame;
struct InitialData;

class InputCoordinatesDialog : public wxDialog
{
public:
    InputCoordinatesDialog(wxWindow* parent = nullptr, std::shared_ptr<InitialData> initData=nullptr);

    void OnAddButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDoneButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event));

    wxString GetCellContentsString(long row_number, int column);

    void OnClose(wxCloseEvent& event);
private:
    std::shared_ptr<InitialData>initData;
    wxCheckBox* checkBox;
    wxListCtrl* listCtrl;
    wxDECLARE_EVENT_TABLE();
};