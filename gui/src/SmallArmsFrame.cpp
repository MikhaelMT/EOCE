#include "SmallArmsFrame.h"

#include "SmallArmsAddDialog.h"
#include "wx/event.h"

#include <set>

wxBEGIN_EVENT_TABLE(SmallArmsFrame, wxFrame)
EVT_BUTTON(XRCID("backButton"), SmallArmsFrame::OnBackButtonClicked)
EVT_BUTTON(XRCID("nextButton"), SmallArmsFrame::OnNextButtonClicked)
EVT_BUTTON(XRCID("addButton"), SmallArmsFrame::OnAddButtonClicked)
EVT_BUTTON(XRCID("deleteButton"), SmallArmsFrame::OnDeleteButtonClicked)
EVT_KEY_DOWN(SmallArmsFrame::OnDeleteKeyButtonClicked)
EVT_CLOSE(SmallArmsFrame::OnClose)
wxEND_EVENT_TABLE()

SmallArmsFrame::SmallArmsFrame(wxWindow* parent, Database* db, std::shared_ptr<SmallArms> pSmallArms, WeaponSystemFrame* pWSF)
{
    
    wxXmlResource::Get()->LoadFrame(this, parent, "SmallArmsWindow");
    pDb = db;
	this->pSmallArms = pSmallArms;
	this->pWeaponSystemFrame = pWSF;

	this->SetSizeHints(wxSize(800, 600), wxDefaultSize);

	//Инициализация таблицы
    smallArmsTable = XRCCTRL(*this, "SmallArmsTable", wxGrid);

	smallArmsTable->CreateGrid(0, 3, wxGrid::wxGridSelectionModes::wxGridSelectCells);

	smallArmsTable->EnableEditing(false);
	smallArmsTable->EnableGridLines(true);
	smallArmsTable->EnableDragGridSize(false);
	smallArmsTable->SetClientSize(500,400);

	// Columns
	smallArmsTable->SetColSize(0, 80);
	smallArmsTable->SetColSize(1, 80);
	smallArmsTable->SetColSize(2, 232);
	smallArmsTable->EnableDragColMove(false);
	smallArmsTable->EnableDragColSize(true);
	smallArmsTable->SetColLabelValue(0, wxString::FromUTF8("id"));
	smallArmsTable->SetColLabelValue(1, wxString::FromUTF8("Название"));
	smallArmsTable->SetColLabelValue(2, wxString::FromUTF8("Темп стрельбы"));
	smallArmsTable->SetColLabelValue(3, wxEmptyString);
	smallArmsTable->SetColLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

	// Rows
	smallArmsTable->EnableDragRowSize(true);
	smallArmsTable->SetRowLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

	// Label Appearance

	//Sizer

	/////////////

	// Cell Defaults
	smallArmsTable->SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_TOP);
	
	FillGrid();
}

void SmallArmsFrame::OnBackButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    this->GetParent()->Show();
    Hide();

}

void SmallArmsFrame::OnAddButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    SmallArmsAddDialog* smallArmsAddDialog = new SmallArmsAddDialog(this, this, pDb);
    smallArmsAddDialog->ShowModal();

}

void SmallArmsFrame::OnNextButtonClicked(wxCommandEvent& WXUNUSED(event))
{
	wxGridCellCoordsArray cells = smallArmsTable->GetSelectedCells();
	if (cells.IsEmpty()) {
		wxString dispersionText = "Выберите ячейку. Перед нажатием на ячейку, зажмите ctrl";
		wxMessageDialog* messageDialog = new wxMessageDialog(NULL,
			dispersionText, wxT("Exclamation"),
			wxOK | wxICON_INFORMATION);
		messageDialog->ShowModal();
	}
	else {
		int id;
		smallArmsTable->GetCellValue(cells[0].GetRow(), 0).ToInt(&id);

		pDb->GetSmallArmsData(id, *pSmallArms);
		barrelText = XRCCTRL(*pWeaponSystemFrame, "barrelStaticText", wxStaticText);
		barrelText->SetLabelText(pSmallArms->GetName());

		this->GetParent()->Show();
		Hide();
	}
}

void SmallArmsFrame::OnDeleteButtonClicked(wxCommandEvent& WXUNUSED(event))
{
	
	// 1. Get the selected blocks
	wxGridBlocks selectedBlocks = smallArmsTable->GetSelectedBlocks();

	// 2. Get the rows to delete (make sure they are unique)
	std::set<int> rowsToDelete;  // Using a set to guarantee unique row numbers

	for (const auto block : selectedBlocks)
	{
		for (int row = block.GetTopRow(); row <= block.GetBottomRow(); ++row)
		{
			rowsToDelete.insert(row);  // Add each row from the block to the set
		}
	}

	// 3. Confirm deletion with the user (optional, but recommended)
	wxString confirmationMessage = wxString::Format(
		"Are you sure you want to delete %d rows?", (int)rowsToDelete.size());
	if (wxMessageBox(confirmationMessage, "Confirm Deletion", wxYES_NO | wxICON_QUESTION) != wxYES)
	{
		return; // User cancelled
	}

	// 4. Delete the rows (Iterate in reverse order to avoid re-indexing issues)
	// Important: Delete from the *bottom* row up. Otherwise,
	// deleting the first row will shift all subsequent rows up one,
	// and you'll end up deleting the wrong rows.

	std::vector<int> sortedRowsToDelete(rowsToDelete.begin(), rowsToDelete.end());
	std::sort(sortedRowsToDelete.begin(), sortedRowsToDelete.end(), std::greater<int>()); // Sort in descending order


	for (int rowToDelete : sortedRowsToDelete)
	{
		int deleteRow;
		smallArmsTable->GetCellValue(rowToDelete, 0).ToInt(&deleteRow);
		pDb->DeleteSmallArmsTableRow(deleteRow);
		smallArmsTable->DeleteRows(rowToDelete, 1, true); // The 'true' argument suppresses the update
	}

	// 5. Refresh the grid
	smallArmsTable->ForceRefresh(); // Refresh to update the display


}

void SmallArmsFrame::OnDeleteKeyButtonClicked(wxKeyEvent& WXUNUSED)
{
	if (WXUNUSED.GetKeyCode() == WXK_DELETE) {
		// 1. Get the selected blocks
		wxGridBlocks selectedBlocks = smallArmsTable->GetSelectedBlocks();

		// 2. Get the rows to delete (make sure they are unique)
		std::set<int> rowsToDelete;  // Using a set to guarantee unique row numbers

		for (const auto block : selectedBlocks)
		{
			for (int row = block.GetTopRow(); row <= block.GetBottomRow(); ++row)
			{
				rowsToDelete.insert(row);  // Add each row from the block to the set
			}
		}

		// 3. Confirm deletion with the user (optional, but recommended)
		//wxString confirmationMessage = wxString::Format(
		//	"Are you sure you want to delete %d rows?", (int)rowsToDelete.size());
		//if (wxMessageBox(confirmationMessage, "Confirm Deletion", wxYES_NO | wxICON_QUESTION) != wxYES)
		//{
		//	return; // User cancelled
		//}

		// 4. Delete the rows (Iterate in reverse order to avoid re-indexing issues)
		// Important: Delete from the *bottom* row up. Otherwise,
		// deleting the first row will shift all subsequent rows up one,
		// and you'll end up deleting the wrong rows.

		std::vector<int> sortedRowsToDelete(rowsToDelete.begin(), rowsToDelete.end());
		std::sort(sortedRowsToDelete.begin(), sortedRowsToDelete.end(), std::greater<int>()); // Sort in descending order


		for (int rowToDelete : sortedRowsToDelete)
		{
			int deleteRow;
			smallArmsTable->GetCellValue(rowToDelete, 0).ToInt(&deleteRow);
			pDb->DeleteSmallArmsTableRow(deleteRow);
			smallArmsTable->DeleteRows(rowToDelete, 1, true); // The 'true' argument suppresses the update
		}

		// 5. Refresh the grid
		smallArmsTable->ForceRefresh(); // Refresh to update the display

	}
}

void SmallArmsFrame::FillGrid()
{
	if (smallArmsTable->GetNumberRows() > 0) {
		smallArmsTable->DeleteRows(0, smallArmsTable->GetNumberRows());
	}
	std::vector<SmallArmsTableData> smallArmsTableDataV;
	smallArmsTableDataV = pDb->ReadSmallArmsTable();
	for (auto data : smallArmsTableDataV) {
		smallArmsTable->AppendRows(1);
		double rn = smallArmsTable->GetNumberRows();
		smallArmsTable->SetCellValue(smallArmsTable->GetNumberRows() - 1, 0, std::to_string(data.id));
		smallArmsTable->SetCellValue(smallArmsTable->GetNumberRows() - 1, 1, data.name);
		smallArmsTable->SetCellValue(smallArmsTable->GetNumberRows() - 1, 2, std::to_string(data.rateOfFire));
	}
	wxSize size(600, 500);
	smallArmsTable->SetMaxSize(size);
}

void SmallArmsFrame::OnClose(wxCloseEvent& WXUNUSED(event))
{
    this->GetParent()->Close(true);
}