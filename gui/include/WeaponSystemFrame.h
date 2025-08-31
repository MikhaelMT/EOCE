#pragma once

#include "MainFrame.h"

#include "ADSystem.h"
#include "SmallArmsFrame.h"
#include "AmmoFrame.h"

#include <memory>

class Database;
class SmallArmsFrame;
class AmmoFrame;
class EOCEMainFrame;

class ADSPWeaponSystem;
class Ammo;
class SmallArms;

class WeaponSystemFrame : public wxFrame
{
public:
    WeaponSystemFrame(wxWindow* parent, Database* db, std::shared_ptr<ADSPWeaponSystem> pWeaponSystem, EOCEMainFrame* mainFrame);

    void OnBackButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnDoneButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnSelectBarrelButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnSelectAmmoButtonClicked(wxCommandEvent& WXUNUSED(event));

    void OnClose(wxCloseEvent& event);
private:
    std::shared_ptr<ADSPWeaponSystem> pWeaponSystem = std::make_shared<ADSPWeaponSystem>();
    std::shared_ptr<Ammo> pAmmo = std::make_shared<Ammo>();
    std::shared_ptr<SmallArms> pSmallArms = std::make_shared<SmallArms>();
    EOCEMainFrame* mainFrame;

    SmallArmsFrame* pSmallArmsFrame;
    AmmoFrame* pAmmoFrame;

    Database* pDb;

    wxStaticText* antiUavText;
    wxStaticText* uavText;
    wxDECLARE_EVENT_TABLE();
};