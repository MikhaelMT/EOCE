#include "SmallArmsAddDialog.h"

wxBEGIN_EVENT_TABLE(SmallArmsAddDialog, wxDialog)
EVT_BUTTON(XRCID("addButton"), SmallArmsAddDialog::OnAddButtonClicked)
EVT_BUTTON(XRCID("cancelButton"), SmallArmsAddDialog::OnCancelButtonClicked)
EVT_CLOSE(SmallArmsAddDialog::OnClose)
wxEND_EVENT_TABLE()

SmallArmsAddDialog::SmallArmsAddDialog(wxWindow* parent, SmallArmsFrame* smallArmsFrame, Database* db)
{

    wxXmlResource::Get()->LoadDialog(this, parent, "SmallArmsAddDialog");
    pDb = db;
    this->smallArmsFrame = smallArmsFrame;
    
}

void SmallArmsAddDialog::OnAddButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    nameTextCtrl = XRCCTRL(*this, "nameTextCtrl", wxTextCtrl);
    tempTextCtrl = XRCCTRL(*this, "tempTextCtrl", wxTextCtrl);
    double rateOfFire;
    tempTextCtrl->GetValue().ToDouble(&rateOfFire);
    pDb->InsertSmallArmsTable(nameTextCtrl->GetValue().ToStdString(), rateOfFire);

    smallArmsFrame->FillGrid();
    Hide();
    this->GetParent()->Show();
}

void SmallArmsAddDialog::OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    Hide();
    this->GetParent()->Show();

}

void SmallArmsAddDialog::OnClose(wxCloseEvent& event)
{
    Destroy();
}


