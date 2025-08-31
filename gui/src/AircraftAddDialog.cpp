#include "AircraftAddDialog.h"

#include "wx/filepicker.h"

#include "Utilities.h"

wxBEGIN_EVENT_TABLE(AircraftAddDialog, wxDialog)
EVT_BUTTON(XRCID("addButton"), AircraftAddDialog::OnAddToTableButtonClicked)
EVT_BUTTON(XRCID("cancelButton"), AircraftAddDialog::OnCancelButtonClicked)
EVT_CLOSE(AircraftAddDialog::OnClose)
wxEND_EVENT_TABLE()

AircraftAddDialog::AircraftAddDialog(wxWindow* parent, AircraftFrame* aircraftFrame, Database* db)
{
    wxXmlResource::Get()->LoadDialog(this, parent, "AircraftAddDialog");
    pDb = db;
    this->aircraftFrame = aircraftFrame;
}

void AircraftAddDialog::OnAddToTableButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    wxTextCtrl* nameTextCtrl = XRCCTRL(*this, "nameTextCtrl", wxTextCtrl);
    wxTextCtrl* maxSpeedTextCtrl = XRCCTRL(*this, "maxSpeedTextCtrl", wxTextCtrl);
    wxTextCtrl* accelerationTextCtrl = XRCCTRL(*this, "accelerationTextCtrl", wxTextCtrl);
    wxTextCtrl* massTextCtrl = XRCCTRL(*this, "massTextCtrl", wxTextCtrl);
    wxTextCtrl* pitchTextCtrl = XRCCTRL(*this, "pitchTextCtrl", wxTextCtrl);
    wxTextCtrl* rollTextCtrl = XRCCTRL(*this, "rollTextCtrl", wxTextCtrl);
    wxTextCtrl* yawTextCtrl = XRCCTRL(*this, "yawTextCtrl", wxTextCtrl);

    wxFilePickerCtrl* uavFilePicker = XRCCTRL(*this, "uavFilePicker", wxFilePickerCtrl);

    double acceleration, maxSpeed, mass, pitch, roll, yaw;
    Ammo ammo;

    std::string aircraftName = nameTextCtrl->GetValue().ToStdString();
    accelerationTextCtrl->GetValue().ToDouble(&acceleration);
    maxSpeedTextCtrl->GetValue().ToDouble(&maxSpeed);
    massTextCtrl->GetValue().ToDouble(&mass);
    pitchTextCtrl->GetValue().ToDouble(&pitch);
    rollTextCtrl->GetValue().ToDouble(&roll);
    yawTextCtrl->GetValue().ToDouble(&yaw);

    std::string filename = uavFilePicker->GetTextCtrlValue().ToStdString();

    UAV uav;
    uav.SetFileName(filename);
    uav.SetGeometryProperties(Utilities::GetFileType(filename));

    pDb->InsertAircraftTable(aircraftName, maxSpeed, acceleration, mass, pitch, yaw, roll, uav);
    aircraftFrame->FillGrid();
    Hide();
    this->GetParent()->Show();

}

void AircraftAddDialog::OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    Hide();
    this->GetParent()->Show();

}

void AircraftAddDialog::OnClose(wxCloseEvent& event)
{
    Destroy();
}
