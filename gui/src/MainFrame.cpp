#include "MainFrame.h"

#include "Database.h"
#include "Utilities.h"
#include "SmallArms.h"
#include "ShootingModel.h"
#include "ADSystem.h"
#include "FCS.h"
#include "OutputData.h"
#include "RWS.h"

#include <omp.h>
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/vector_angle.hpp"

#include "wx/xrc/xmlres.h"
#include <wx/log.h> 
#include <wx/progdlg.h>

#include <thread>
#include <memory>

wxBEGIN_EVENT_TABLE(EOCEMainFrame, wxFrame)
    EVT_MENU(wxID_EXIT, EOCEMainFrame::OnExit)
    EVT_BUTTON(XRCID("selectWSButton"), EOCEMainFrame::OnSelectWeaponSystemButtonClicked)
    EVT_BUTTON(XRCID("selectUAVButton"), EOCEMainFrame::OnSelectUAVButtonClicked)
    EVT_BUTTON(XRCID("inputCoordinatesButton"), EOCEMainFrame::OnInputCoordinatesButtonClicked)
    EVT_BUTTON(XRCID("startCalculationButton"), EOCEMainFrame::OnStartCalculationButtonClicked)
    EVT_BUTTON(XRCID("exitButton"), EOCEMainFrame::OnExit)
    EVT_CLOSE(EOCEMainFrame::OnClose)
wxEND_EVENT_TABLE()



EOCEMainFrame::EOCEMainFrame(wxWindow* parent)
{

    wxXmlResource::Get()->LoadFrame(this, parent, "EOCEMainWindow");
    weaponSystemFrame = nullptr;
    aircraftFrame = nullptr;
    inputCoordinatesDialog = nullptr;
}

void EOCEMainFrame::OnSelectWeaponSystemButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    showFrameWithOutputAndRef(weaponSystemFrame, this, &db, weaponSystem, this);

}

void EOCEMainFrame::OnSelectUAVButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    showFrameWithOutputAndRef(aircraftFrame, this, &db, uav, this);

}

void EOCEMainFrame::OnStartCalculationButtonClicked(wxCommandEvent& WXUNUSED)
{

    //TODO:Добавить работное время

    initData->workTime = 1.0;

    /////////////////////////////////////////////
    aimPointTextCtrl = XRCCTRL(*this, "aimPointTextCtrl", wxTextCtrl);
    burstLengthTextCtrl = XRCCTRL(*this, "burstLengthTextCtrl", wxTextCtrl);
    ammoCapacityTextCtrl = XRCCTRL(*this, "ammoCapacityTextCtrl", wxTextCtrl);
    iterationTextCtrl = XRCCTRL(*this, "iterationsNumberTextCtrl", wxTextCtrl);

    xTextCtrl = XRCCTRL(*this, "xVelTextCtrl", wxTextCtrl);
    yTextCtrl = XRCCTRL(*this, "yVelTextCtrl", wxTextCtrl);
    zTextCtrl = XRCCTRL(*this, "zVelTextCtrl", wxTextCtrl);
    selectScenarioChoice = XRCCTRL(*this, "selectScenarioChoice", wxChoice);
    leadTypeChoice = XRCCTRL(*this, "leadTypeChoice", wxChoice);

    int burstLInt;
    burstLengthTextCtrl->GetValue().ToInt(&burstLInt);
    initData->burstLength = static_cast<int>(burstLInt);

    int ammoCapacityInt;
    ammoCapacityTextCtrl->GetValue().ToInt(&ammoCapacityInt);
    initData->ammoCapacity = static_cast<int>(ammoCapacityInt);

    int iterationNumberInt=0;
    iterationTextCtrl->GetValue().ToInt(&iterationNumberInt);
    if (iterationNumberInt == NULL) {
        iterationNumberInt = 1000;
    }
    initData->simulationCount = static_cast<int>(iterationNumberInt);

    int aimPointInt;
    aimPointTextCtrl->GetValue().ToInt(&aimPointInt);
    initData->aimPoint = static_cast<int>(aimPointInt);

    int xVelInt;
    xTextCtrl->GetValue().ToInt(&xVelInt);
    int yVelInt;
    yTextCtrl->GetValue().ToInt(&yVelInt);
    int zVelInt;
    zTextCtrl->GetValue().ToInt(&zVelInt);
    initData->linearVelocity = glm::dvec3(static_cast<int>(xVelInt), static_cast<int>(yVelInt), static_cast<int>(zVelInt));

    switch (selectScenarioChoice->GetCurrentSelection()) {
    case 0:
        scenarioType = Scenario::ScenarioType::NozeDive;
        break;
    case 1:
        scenarioType = Scenario::ScenarioType::FlyPast;
        break;
    case 2:
        scenarioType = Scenario::ScenarioType::Static;
        break;
    default:
        break;
    }

    switch (leadTypeChoice->GetCurrentSelection()) {
    case 0:
        leadType = LeadType::Tracking;
        weaponSystem->fireControl.SetTypeOfLead(FireControlSystem::TypeOfLead::tracking);
        initData->aimPoint = 1;
        break;
    case 1:
        leadType = LeadType::WithoutTrack;
        weaponSystem->fireControl.SetTypeOfLead(FireControlSystem::TypeOfLead::withoutTracking);
        break;
    default:
        break;
    }

    wxProgressDialog progressDlg(wxString::FromUTF8("Пожалуйста подождите"), wxString::FromUTF8("Проводим расчет..."),
        0, this, wxPD_APP_MODAL);
	std::thread guiThread([this]() {
        Scenario scenario;
        switch (scenarioType) {
        case Scenario::ScenarioType::Static:
            scenario.StaticTarget(*weaponSystem, *uav, *initData);
            break;
        case Scenario::ScenarioType::NozeDive:
            scenario.NoseDive(*weaponSystem, *uav, *initData);
            break;
        case Scenario::ScenarioType::FlyPast:
            scenario.FlyPast(*weaponSystem, *uav, *initData);
            break;
        }
    });

    guiThread.join();
    progressDlg.Destroy();
}

void EOCEMainFrame::OnInputCoordinatesButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    showDialog(inputCoordinatesDialog, this, initData);
}

void EOCEMainFrame::OnExit(wxCommandEvent& WXUNUSED(event))
{
    Close(true);
}

void EOCEMainFrame::OnClose(wxCloseEvent& event)
{
    Destroy();
}

