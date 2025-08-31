#pragma once

#include "MainFrame.h"

class SmallArmsAddDialog : public wxDialog
{
public:
    SmallArmsAddDialog(wxWindow* parent, SmallArmsFrame* smallArmsFrame, Database* db);

    void OnAddButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event));
   
    void OnClose(wxCloseEvent& event);
private:
    wxTextCtrl* nameTextCtrl;
    wxTextCtrl* tempTextCtrl;
    SmallArmsFrame* smallArmsFrame;
    Database* pDb;
    wxDECLARE_EVENT_TABLE();
};