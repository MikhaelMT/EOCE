#include "AmmoAddDialog.h"

wxBEGIN_EVENT_TABLE(AmmoAddDialog, wxDialog)
EVT_BUTTON(XRCID("addToTableButton"), AmmoAddDialog::OnAddToTableButtonClicked)
EVT_BUTTON(XRCID("addDispButton"), AmmoAddDialog::OnAddDispersionButtonClicked)
EVT_BUTTON(XRCID("addEtaButton"), AmmoAddDialog::OnAddEtaButtonClicked)
EVT_BUTTON(XRCID("addAnglesButton"), AmmoAddDialog::OnAddAnglesButtonClicked)
EVT_BUTTON(XRCID("deleteDispButton"), AmmoAddDialog::OnDeleteDispersionButtonClicked)
EVT_BUTTON(XRCID("deleteEtaButton"), AmmoAddDialog::OnDeleteEtaButtonClicked)
EVT_BUTTON(XRCID("deleteAnglesButton"), AmmoAddDialog::OnDeleteAngleButtonClicked)
EVT_BUTTON(XRCID("cancelButton"), AmmoAddDialog::OnCancelButtonClicked)
EVT_CLOSE(AmmoAddDialog::OnClose)
wxEND_EVENT_TABLE()

AmmoAddDialog::AmmoAddDialog(wxWindow* parent, AmmoFrame* ammoFrame, Database* db)
{

    wxXmlResource::Get()->LoadDialog(this, parent, "AmmoAddDialog");
    pDb = db;
    this->ammoFrame = ammoFrame;

    dispersionListCtrl = XRCCTRL(*this, "dispersionListCtrl", wxListCtrl);

    wxListItem rangeColumn;
    rangeColumn.SetId(0);
    rangeColumn.SetText(wxString::FromUTF8("Дальность"));
    rangeColumn.SetWidth(100);
    rangeColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    dispersionListCtrl->InsertColumn(0, rangeColumn);

    wxListItem svColumn;
    svColumn.SetId(1);
    svColumn.SetText(wxString::FromUTF8("Св"));
    svColumn.SetWidth(50);
    svColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    dispersionListCtrl->InsertColumn(1, svColumn);

    wxListItem sbColumn;
    sbColumn.SetId(2);
    sbColumn.SetText(wxString::FromUTF8("Сб"));
    sbColumn.SetWidth(50);
    sbColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    dispersionListCtrl->InsertColumn(2, sbColumn);


    etaListCtrl = XRCCTRL(*this, "etaListCtrl", wxListCtrl);

    wxListItem rangeEtaColumn;
    rangeEtaColumn.SetId(0);
    rangeEtaColumn.SetText(wxString::FromUTF8("Дальность"));
    rangeEtaColumn.SetWidth(100);
    rangeEtaColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    etaListCtrl->InsertColumn(0, rangeEtaColumn);

    wxListItem etaColumn;
    etaColumn.SetId(1);
    etaColumn.SetText(wxString::FromUTF8("Время полета пули"));
    etaColumn.SetWidth(100);
    etaColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    etaListCtrl->InsertColumn(1, etaColumn);

    anglesListCtrl = XRCCTRL(*this, "anglesListCtrl", wxListCtrl);

    wxListItem rangeAngleColumn;
    rangeAngleColumn.SetId(0);
    rangeAngleColumn.SetText(wxString::FromUTF8("Дальность"));
    rangeAngleColumn.SetWidth(100);
    rangeAngleColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    anglesListCtrl->InsertColumn(0, rangeColumn);

    wxListItem angleColumn;
    angleColumn.SetId(1);
    angleColumn.SetText(wxString::FromUTF8("Угол"));
    angleColumn.SetWidth(100);
    angleColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    anglesListCtrl->InsertColumn(1, angleColumn);

}

void AmmoAddDialog::OnAddToTableButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    nameTextCtrl = XRCCTRL(*this, "nameTextCtrl", wxTextCtrl);
    caliberTextCtrl = XRCCTRL(*this, "caliberTextCtrl", wxTextCtrl);
    maxRangeTextCtrl = XRCCTRL(*this, "maxRangeTextCtrl", wxTextCtrl);
    massTextCtrl = XRCCTRL(*this, "massTextCtrl", wxTextCtrl);
    velocityTextCtrl = XRCCTRL(*this, "velocityTextCtrl", wxTextCtrl);
          
    double caliber, maxRange, mass, muzzleVelocity;
    Ammo ammo;

    std::string ammoName = nameTextCtrl->GetValue().ToStdString();
    caliberTextCtrl->GetValue().ToDouble(&caliber);
    maxRangeTextCtrl->GetValue().ToDouble(&maxRange);
    massTextCtrl->GetValue().ToDouble(&mass);
    velocityTextCtrl->GetValue().ToDouble(&muzzleVelocity);

    //Считывание данных из виджета лист для рассеивания
    long indexItem = -1;
    wxArrayInt indexItems;
    while ((indexItem = dispersionListCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_DONTCARE)) != wxNOT_FOUND) {
        indexItems.Add(indexItem);
    }

    std::map<double, MeasuresOfDispersion> measuresOfDispersionMap;
    for (int i = indexItems.GetCount() - 1; i >= 0; --i)
    {
        MeasuresOfDispersion measuresOfDispersion;

        double range;
        GetDispCellContentsString(i, 0).ToDouble(&range);

        double sv;
        GetDispCellContentsString(i, 1).ToDouble(&sv);

        double sb;
        GetDispCellContentsString(i, 2).ToDouble(&sb);
        measuresOfDispersion.dispersionHorizontal = sb;
        measuresOfDispersion.dispersionVertical = sv;
        measuresOfDispersion.meanDeviationX = 0;
        measuresOfDispersion.meanDeviationY = 0;

        measuresOfDispersionMap.insert(std::make_pair(range, measuresOfDispersion));
    }

    for (const auto& [rangeKey, dispStructKey] : measuresOfDispersionMap) {
        ammo.InsertMeasuresOfDispersion(rangeKey,
            dispStructKey.dispersionHorizontal, dispStructKey.dispersionVertical,
            dispStructKey.meanDeviationX, dispStructKey.meanDeviationY);
    }
    indexItems.Clear();
    //-------------------------------------------------------------------------
    
    //Считывание данных из виджета лист для времени полета пули
    indexItem = -1;
    indexItems;
    while ((indexItem = etaListCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_DONTCARE)) != wxNOT_FOUND) {
        indexItems.Add(indexItem);
    }

    std::map<double, double> etaMap;
    for (int i = indexItems.GetCount() - 1; i >= 0; --i)
    {
        double range;
        GetEtaCellContentsString(i, 0).ToDouble(&range);

        double eta;
        GetEtaCellContentsString(i, 1).ToDouble(&eta);

        etaMap.insert(std::make_pair(range, eta));
    }

    for (const auto& [rangeKey, etaStructKey] : etaMap) {
        ammo.InsertEstimatedTimeToArrival(rangeKey, etaStructKey);
    }
    indexItems.Clear();
    //-------------------------------------------------------------------------

     //Считывание данных из виджета лист для углов падения пули
    indexItem = -1;
    indexItems;
    while ((indexItem = anglesListCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_DONTCARE)) != wxNOT_FOUND) {
        indexItems.Add(indexItem);
    }

    std::map<double, double> anglesMap;
    for (int i = indexItems.GetCount() - 1; i >= 0; --i)
    {
        double range;
        GetAngleCellContentsString(i, 0).ToDouble(&range);

        double eta;
        GetAngleCellContentsString(i, 1).ToDouble(&eta);

        anglesMap.insert(std::make_pair(range, eta));
    }

    for (const auto& [rangeKey, angleStructKey] : anglesMap) {
        ammo.InsertEstimatedAngleOfIncidence(rangeKey, angleStructKey);
    }
    indexItems.Clear();
    //-------------------------------------------------------------------------
    
    pDb->InsertAmmoTable(ammoName, caliber, maxRange, mass, muzzleVelocity, ammo);
    ammoFrame->FillGrid();
    Hide();
    this->GetParent()->Show();

}

void AmmoAddDialog::OnAddDispersionButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    rangeDispTextCtrl = XRCCTRL(*this, "rangeDispTextCtrl", wxTextCtrl);
    svTextCtrl = XRCCTRL(*this, "svTextCtrl", wxTextCtrl);
    sbTextCtrl = XRCCTRL(*this, "sbTextCtrl", wxTextCtrl);

    wxString rangeDisp, sv, sb;

    rangeDisp = rangeDispTextCtrl->GetValue();
    sv = svTextCtrl->GetValue();
    sb = sbTextCtrl->GetValue();

    long rowIndex = dispersionListCtrl->GetItemCount();
    long itemIndex = dispersionListCtrl->InsertItem(rowIndex, rowIndex);
    dispersionListCtrl->SetItem(itemIndex, 0, rangeDisp);
    dispersionListCtrl->SetItem(itemIndex, 1, sv);
    dispersionListCtrl->SetItem(itemIndex, 2, sb);

}

void AmmoAddDialog::OnAddEtaButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    rangeEtaTextCtrl = XRCCTRL(*this, "rangeEtaTextCtrl", wxTextCtrl);
    etaTextCtrl = XRCCTRL(*this, "etaTextCtrl", wxTextCtrl);

    wxString rangeEta, eta;

    rangeEta = rangeEtaTextCtrl->GetValue();
    eta = etaTextCtrl->GetValue();

    long rowIndex = etaListCtrl->GetItemCount();
    long itemIndex = etaListCtrl->InsertItem(rowIndex, rowIndex);
    etaListCtrl->SetItem(itemIndex, 0, rangeEta);
    etaListCtrl->SetItem(itemIndex, 1, eta);

}

void AmmoAddDialog::OnAddAnglesButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    wxString range = XRCCTRL(*this, "rangeAngleTextCtrl", wxTextCtrl)->GetValue();
    wxString angle = XRCCTRL(*this, "anglesTextCtrl", wxTextCtrl)->GetValue();

    long rowIndex = anglesListCtrl->GetItemCount();
    long itemIndex = anglesListCtrl->InsertItem(rowIndex, rowIndex);
    anglesListCtrl->SetItem(itemIndex, 0, range);
    anglesListCtrl->SetItem(itemIndex, 1, angle);
}

void AmmoAddDialog::OnDeleteDispersionButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    long indexItem = -1;

    wxArrayInt indexItems;
    while ((indexItem = dispersionListCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED)) != wxNOT_FOUND) {
        indexItems.Add(indexItem);
    }
    // Remember to delete from bottom to top
    for (int i = indexItems.GetCount() - 1; i >= 0; i--)
    {
        dispersionListCtrl->DeleteItem(indexItems[i]);
    }
    indexItems.Clear();
}

void AmmoAddDialog::OnDeleteEtaButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    long indexItem = -1;

    wxArrayInt indexItems;
    while ((indexItem = etaListCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED)) != wxNOT_FOUND) {
        indexItems.Add(indexItem);
    }
    // Remember to delete from bottom to top
    for (int i = indexItems.GetCount() - 1; i >= 0; i--)
    {
        etaListCtrl->DeleteItem(indexItems[i]);
    }

    indexItems.Clear();

}

void AmmoAddDialog::OnDeleteAngleButtonClicked(wxCommandEvent& WXUNUSED)
{
    long indexItem = -1;

    wxArrayInt indexItems;
    while ((indexItem = anglesListCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED)) != wxNOT_FOUND) {
        indexItems.Add(indexItem);
    }
    // Remember to delete from bottom to top
    for (int i = indexItems.GetCount() - 1; i >= 0; i--)
    {
        anglesListCtrl->DeleteItem(indexItems[i]);
    }

    indexItems.Clear();
}

void AmmoAddDialog::OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    Hide();
    this->GetParent()->Show();

}

void AmmoAddDialog::OnClose(wxCloseEvent& event)
{
    Destroy();
}

wxString AmmoAddDialog::GetDispCellContentsString(long row_number, int column)
{
    wxListItem     row_info;
    wxString       cell_contents_string;

    // Set what row it is (m_itemId is a member of the regular wxListCtrl class)
    row_info.m_itemId = row_number;
    // Set what column of that row we want to query for information.
    row_info.m_col = column;
    // Set text mask
    row_info.m_mask = wxLIST_MASK_TEXT;

    // Get the info and store it in row_info variable.   
    dispersionListCtrl->GetItem(row_info);

    // Extract the text out that cell
    cell_contents_string = row_info.m_text;
    if (cell_contents_string.empty()) {
        return "0";
    }
    else {
        return cell_contents_string;
    }

}

wxString AmmoAddDialog::GetEtaCellContentsString(long row_number, int column)
{
    wxListItem     row_info;
    wxString       cell_contents_string;

    // Set what row it is (m_itemId is a member of the regular wxListCtrl class)
    row_info.m_itemId = row_number;
    // Set what column of that row we want to query for information.
    row_info.m_col = column;
    // Set text mask
    row_info.m_mask = wxLIST_MASK_TEXT;

    // Get the info and store it in row_info variable.   
    etaListCtrl->GetItem(row_info);

    // Extract the text out that cell
    cell_contents_string = row_info.m_text;
    if (cell_contents_string.empty()) {
        return "0";
    }
    else {
        return cell_contents_string;
    }
}

wxString AmmoAddDialog::GetAngleCellContentsString(long row_number, int column)
{
    wxListItem     row_info;
    wxString       cell_contents_string;

    // Set what row it is (m_itemId is a member of the regular wxListCtrl class)
    row_info.m_itemId = row_number;
    // Set what column of that row we want to query for information.
    row_info.m_col = column;
    // Set text mask
    row_info.m_mask = wxLIST_MASK_TEXT;

    // Get the info and store it in row_info variable.   
    anglesListCtrl->GetItem(row_info);

    // Extract the text out that cell
    cell_contents_string = row_info.m_text;
    if (cell_contents_string.empty()) {
        return "0";
    }
    else {
        return cell_contents_string;
    }
}
