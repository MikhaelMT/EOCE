#pragma once

#include "MainFrame.h"

#include "wx/grid.h"

#include "WeaponSystemFrame.h"

class Database;
class WeaponSystemFrame;

class SmallArmsFrame : public wxFrame
{
public:
    SmallArmsFrame(wxWindow* parent, Database* db, std::shared_ptr<SmallArms> pSmallArms, WeaponSystemFrame* pWSF);

    void OnBackButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnAddButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnNextButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteKeyButtonClicked(wxKeyEvent& WXUNUSED(event));

    void FillGrid();

    void OnClose(wxCloseEvent& event);
private:
    std::shared_ptr<SmallArms> pSmallArms = std::make_shared<SmallArms>();
    WeaponSystemFrame* pWeaponSystemFrame;

    wxStaticText* barrelText;
    wxGrid* smallArmsTable;
    Database* pDb;
    wxDECLARE_EVENT_TABLE();
};