#pragma once

#include "wx/wx.h"
#include "wx/xrc/xmlres.h"
#include "wx/frame.h"

#include "WeaponSystemFrame.h"
#include "AircraftFrame.h"
#include "InputCoordinatesDialog.h"
#include "InitialData.h"
#include "Database.h"
#include "ADSystem.h"
#include "Scenario.h"

#include <memory>
#include <vector>

class WeaponSystemFrame;
class AircraftFrame;
class InputCoordinatesDialog;
class ADSPWeaponSystem;
class UAV;

struct InitialData;


class EOCEMainFrame : public wxFrame
{
public:
    enum class LeadType {
        Tracking, WithoutTrack
    };
    EOCEMainFrame(wxWindow* parent = nullptr);

    void OnSelectWeaponSystemButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnSelectUAVButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnStartCalculationButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnInputCoordinatesButtonClicked(wxCommandEvent& WXUNUSED(event));
    void OnExit(wxCommandEvent& WXUNUSED(event));
    void OnClose(wxCloseEvent& event);
    std::shared_ptr<InitialData> initData = std::make_shared<InitialData>();
  
private:
    std::shared_ptr<ADSPWeaponSystem> weaponSystem = std::make_shared<ADSPWeaponSystem>();
    std::shared_ptr<UAV> uav = std::make_shared<UAV>();
    LeadType leadType;
    Scenario::ScenarioType scenarioType;

    wxChoice* selectScenarioChoice;
    wxChoice* leadTypeChoice;
    wxTextCtrl* aimPointTextCtrl;
    wxTextCtrl* burstLengthTextCtrl;
    wxTextCtrl* ammoCapacityTextCtrl;
    wxTextCtrl* iterationTextCtrl;
    wxTextCtrl* xTextCtrl;
    wxTextCtrl* yTextCtrl;
    wxTextCtrl* zTextCtrl;

	WeaponSystemFrame* weaponSystemFrame;
	AircraftFrame* aircraftFrame;
    InputCoordinatesDialog* inputCoordinatesDialog;

    Database db;

    wxDECLARE_EVENT_TABLE();
};


template <typename frameClass, typename parentClass>
void showFrame(frameClass*& windowPtr, parentClass* parent, Database* db) {

    if (windowPtr) {
        windowPtr->Show();
    }
    else {
        windowPtr = new frameClass(parent, db);
    }
    parent->Hide();
    windowPtr->Show(true);

}

template <typename frameClass, typename parentClass, typename OutClass>
void showFrameWithOutput(frameClass*& windowPtr, parentClass* parent, Database* db, std::shared_ptr<OutClass> outClass) {

    if (windowPtr) {
        windowPtr->Show();
    }
    else {
        windowPtr = new frameClass(parent, db, outClass);
    }
    parent->Hide();
    windowPtr->Show(true);

}

template <typename frameClass, typename parentClass, typename OutClass, typename parentClass2>
void showFrameWithOutputAndRef(frameClass*& windowPtr, parentClass* parent, Database* db, std::shared_ptr<OutClass> outClass, parentClass2* pC2) {

    if (windowPtr) {
        windowPtr->Show();
    }
    else {
        windowPtr = new frameClass(parent, db, outClass, pC2);
    }
    parent->Hide();
    windowPtr->Show(true);

}

template <typename dialogClass, typename parentClass>
void showDialog(dialogClass*& windowPtr, parentClass* parent, std::shared_ptr<InitialData> initData) {

    if (windowPtr) {
        windowPtr->Show();
    }
    else {
        windowPtr = new dialogClass(parent, initData);
    }
    parent->Hide();
    windowPtr->ShowModal();
}