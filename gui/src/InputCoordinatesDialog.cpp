#include "InputCoordinatesDialog.h"

#include <wx/listctrl.h>
#include <wx/utils.h> 

wxBEGIN_EVENT_TABLE(InputCoordinatesDialog, wxDialog)
EVT_BUTTON(XRCID("addButton"), InputCoordinatesDialog::OnAddButtonClicked)
EVT_BUTTON(XRCID("deleteButton"), InputCoordinatesDialog::OnDeleteButtonClicked)
EVT_BUTTON(XRCID("doneButton"), InputCoordinatesDialog::OnDoneButtonClicked)
EVT_BUTTON(XRCID("cancelButton"), InputCoordinatesDialog::OnCancelButtonClicked)
EVT_CLOSE(InputCoordinatesDialog::OnClose)
wxEND_EVENT_TABLE()

InputCoordinatesDialog::InputCoordinatesDialog(wxWindow* parent, std::shared_ptr<InitialData> initData)
{
    this->initData = initData;

    wxXmlResource::Get()->LoadDialog(this, parent, "InputStartingCoordsDialog");
    listCtrl = XRCCTRL(*this, "listCtrl", wxListCtrl);
    checkBox = XRCCTRL(*this, "initialArrayCheckBox", wxCheckBox);

    wxListItem xColumn;
    xColumn.SetId(0);
    xColumn.SetText(wxT("x"));
    xColumn.SetWidth(100);
    xColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    listCtrl->InsertColumn(0, xColumn);

    wxListItem yColumn;
    yColumn.SetId(1);
    yColumn.SetText(wxT("y"));
    yColumn.SetWidth(100);
    yColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    listCtrl->InsertColumn(1, yColumn);

    wxListItem zColumn;
    zColumn.SetId(2);
    zColumn.SetText(wxT("z"));
    zColumn.SetWidth(100);
    zColumn.SetAlign(wxLIST_FORMAT_CENTRE);

    listCtrl->InsertColumn(2, zColumn);
}

void InputCoordinatesDialog::OnAddButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    wxString x = XRCCTRL(*this, "xTextCtrl", wxTextCtrl)->GetValue();
    wxString y = XRCCTRL(*this, "yTextCtrl", wxTextCtrl)->GetValue();
    wxString z = XRCCTRL(*this, "zTextCtrl", wxTextCtrl)->GetValue();

    long rowIndex = listCtrl->GetItemCount();
    long itemIndex = listCtrl->InsertItem(rowIndex, rowIndex);
    listCtrl->SetItem(itemIndex, 0, x);
    listCtrl->SetItem(itemIndex, 1, y);
    listCtrl->SetItem(itemIndex, 2, z);

}

void InputCoordinatesDialog::OnDeleteButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    long indexItem = -1;

    wxArrayInt indexItems;
    while ((indexItem = listCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED)) != wxNOT_FOUND) {
        indexItems.Add(indexItem);
    }
    // Remember to delete from bottom to top
    for (int i = indexItems.GetCount() - 1; i >= 0; i--)
    {
        listCtrl->DeleteItem(indexItems[i]);
    }
    indexItems.Clear();

}

void InputCoordinatesDialog::OnDoneButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    if (!initData->initVector.empty()) initData->initVector.clear();
    
    long indexItem = -1;
    
    bool check = checkBox->IsChecked();
    if (!check) {
        wxArrayInt indexItems;
        while ((indexItem = listCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_DONTCARE)) != wxNOT_FOUND) {
            indexItems.Add(indexItem);
        }
        for (int i = indexItems.GetCount() - 1; i >= 0; --i)
        {
            InitialData::Coordinates coords;

            GetCellContentsString(i, 0).ToDouble(&coords.range);

            GetCellContentsString(i, 1).ToDouble(&coords.height);

            GetCellContentsString(i, 2).ToDouble(&coords.parameter);

            initData->initVector.push_back(coords);
        }
        indexItems.Clear();
    }
    else
    {
        wxArrayInt indexItems;
        while ((indexItem = listCtrl->GetNextItem(indexItem, wxLIST_NEXT_ALL, wxLIST_STATE_DONTCARE)) != wxNOT_FOUND) {
            indexItems.Add(indexItem);
        }

        std::vector<InitialData::Coordinates> tempInitArray;

        for (int i = indexItems.GetCount() - 1; i >= 0; --i)
        {
            InitialData::Coordinates coords;


            GetCellContentsString(i, 0).ToDouble(&coords.range);

            GetCellContentsString(i, 1).ToDouble(&coords.height);

            GetCellContentsString(i, 2).ToDouble(&coords.parameter);

           

            tempInitArray.push_back(coords);
        }

        indexItems.Clear();

        std::vector<double> xCoords;
        std::vector<double> yCoords;
        std::vector<double> zCoords;

        std::unordered_set<double> seenRanges;
        std::unordered_set<double> seenParameters;
        std::unordered_set<double> seenHeights;

        for (const auto& coord : tempInitArray) {
            // Check and add unique range (x)
            if (seenRanges.insert(coord.range).second) {
               xCoords.push_back(coord.range);
            }

            // Check and add unique height (y)
            if (seenHeights.insert(coord.height).second) {
                yCoords.push_back(coord.height);
            }

            // Check and add unique parameter (z)
            if (seenParameters.insert(coord.parameter).second) {
                zCoords.push_back(coord.parameter);
            }
        }

        for (auto xCoordElem : xCoords) 
        {
            for (auto yCoordElem : yCoords)
            {
                for (auto zCoordElem : zCoords)
                {
                    InitialData::Coordinates tempCoords;
                    tempCoords.range = xCoordElem;
                    tempCoords.height = yCoordElem;
                    tempCoords.parameter = zCoordElem;
                    initData->initVector.push_back(tempCoords);
                }
            }
        }

    }

    Hide();
    this->GetParent()->Show();
}

void InputCoordinatesDialog::OnCancelButtonClicked(wxCommandEvent& WXUNUSED(event))
{
    Hide();
    this->GetParent()->Show();
}

void InputCoordinatesDialog::OnClose(wxCloseEvent& event)
{
    initData->initVector.clear();
    listCtrl->DeleteAllItems();
    Hide();
    this->GetParent()->Show();
}

wxString InputCoordinatesDialog::GetCellContentsString(long row_number, int column)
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
    listCtrl->GetItem(row_info);

    // Extract the text out that cell
    cell_contents_string = row_info.m_text;
    if (cell_contents_string.empty()) {
        return "0";
    }
    else {
        return cell_contents_string;
    }

}