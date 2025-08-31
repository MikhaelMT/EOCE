#pragma once

#include "MainFrame.h"

#include "wx/grid.h"

class Database;
class WeaponSystemFrame;

class AmmoFrame : public wxFrame
{
public:
    AmmoFrame(wxWindow* parent, Database* db, std::shared_ptr<Ammo> pAmmo, WeaponSystemFrame* pWSF);

    void OnBackButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnNextButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnAddButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnShowDispersionButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDeleteKeyButtonClicked(wxKeyEvent& WXUNUSED(event));

    void FillGrid();

    void OnClose(wxCloseEvent& event);
private:
    std::shared_ptr<Ammo> pAmmo = std::make_shared<Ammo>();
    WeaponSystemFrame* pWeaponSystemFrame;

    wxStaticText* ammoText;
    wxGrid* ammoTable;
    Database* pDb;
    wxDECLARE_EVENT_TABLE();
};