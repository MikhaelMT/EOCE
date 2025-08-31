#include "WeaponSystemFrame.h"


wxBEGIN_EVENT_TABLE(WeaponSystemFrame, wxFrame)
    EVT_BUTTON(XRCID("backButton"), WeaponSystemFrame::OnBackButtonClicked)
    EVT_BUTTON(XRCID("doneButton"), WeaponSystemFrame::OnDoneButtonClicked)
    EVT_BUTTON(XRCID("selectBarrelButton"), WeaponSystemFrame::OnSelectBarrelButtonClicked) 
    EVT_BUTTON(XRCID("selectBulletButton"), WeaponSystemFrame::OnSelectAmmoButtonClicked) 
    EVT_CLOSE(WeaponSystemFrame::OnClose)
wxEND_EVENT_TABLE()

WeaponSystemFrame::WeaponSystemFrame(wxWindow* parent, Database* db, std::shared_ptr<ADSPWeaponSystem> pWeaponSystem, EOCEMainFrame* mainFrame)
{

    wxXmlResource::Get()->LoadFrame(this, parent, "WeaponSystemWindow");
    pDb = db;
    this->pWeaponSystem = pWeaponSystem;
    pSmallArmsFrame = nullptr;
    pAmmoFrame = nullptr;
    this->mainFrame = mainFrame;

}

void WeaponSystemFrame::OnBackButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    Hide();
    this->GetParent()->Show();
}

void WeaponSystemFrame::OnDoneButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    pWeaponSystem->smallArms = *pSmallArms;
    pWeaponSystem->ammo = *pAmmo;

    antiUavText = XRCCTRL(*mainFrame, "antiUavStaticText", wxStaticText);
    std::string antiUavName = pSmallArms->GetName() + "_" + pAmmo->GetName();
    antiUavText->SetLabelText(antiUavName);

    Hide();
    this->GetParent()->Show();
}

void WeaponSystemFrame::OnSelectBarrelButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    showFrameWithOutputAndRef(pSmallArmsFrame, this, pDb, pSmallArms, this);
}

void WeaponSystemFrame::OnSelectAmmoButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    showFrameWithOutputAndRef(pAmmoFrame, this, pDb, pAmmo, this);
}

void WeaponSystemFrame::OnClose(wxCloseEvent& event)
{
    this->GetParent()->Close(true);
}