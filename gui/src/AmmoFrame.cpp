#include "AmmoFrame.h"

#include "AmmoAddDialog.h"

#include "wx/string.h"

#include <set>

wxBEGIN_EVENT_TABLE(AmmoFrame, wxFrame)
EVT_BUTTON(XRCID("backButton"), AmmoFrame::OnBackButtonClicked)
EVT_BUTTON(XRCID("nextButton"), AmmoFrame::OnNextButtonClicked)
EVT_BUTTON(XRCID("showDispersionButton"), AmmoFrame::OnShowDispersionButtonClicked)
EVT_BUTTON(XRCID("addButton"), AmmoFrame::OnAddButtonClicked)
EVT_BUTTON(XRCID("deleteButton"), AmmoFrame::OnDeleteButtonClicked)
EVT_KEY_DOWN(AmmoFrame::OnDeleteKeyButtonClicked)
EVT_CLOSE(AmmoFrame::OnClose)
wxEND_EVENT_TABLE()

AmmoFrame::AmmoFrame(wxWindow* parent, Database* db, std::shared_ptr<Ammo> pAmmo, WeaponSystemFrame* pWSF)
{

    wxXmlResource::Get()->LoadFrame(this, parent, "AmmoWindow");
	pDb = db;
	this->pAmmo = pAmmo;
	this->pWeaponSystemFrame = pWSF;

	this->SetSizeHints(wxSize(800, 600), wxDefaultSize);

	//Инициализация таблицы
	ammoTable = XRCCTRL(*this, "AmmoTable", wxGrid);

	ammoTable->CreateGrid(0, 7, wxGrid::wxGridSelectionModes::wxGridSelectCells);

	ammoTable->EnableEditing(false);
	ammoTable->EnableGridLines(true);
	ammoTable->EnableDragGridSize(false);
	ammoTable->SetClientSize(800, 800);

	// Columns
	ammoTable->SetColSize(0, 80);
	ammoTable->SetColSize(1, 80);
	ammoTable->SetColSize(2, 80);
	ammoTable->SetColSize(3, 80);
	ammoTable->SetColSize(4, 80);
	ammoTable->SetColSize(5, 80);
	ammoTable->SetColSize(6, 80);
	ammoTable->EnableDragColMove(false);
	ammoTable->EnableDragColSize(true);
	ammoTable->SetColLabelValue(0, wxString::FromUTF8("id"));
 	ammoTable->SetColLabelValue(1, wxString::FromUTF8("Название"));
	ammoTable->SetColLabelValue(2, wxString::FromUTF8("Калибр"));
	ammoTable->SetColLabelValue(3, wxString::FromUTF8("Максимальная дальность"));
	ammoTable->SetColLabelValue(4, wxString::FromUTF8("Масса"));
	ammoTable->SetColLabelValue(5, wxString::FromUTF8("Начальная скорость"));
	ammoTable->SetColLabelValue(6, wxString::FromUTF8("Рассеивание и время полета"));
	ammoTable->SetColLabelValue(7, wxEmptyString);
	ammoTable->SetColLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

	// Rows
	ammoTable->EnableDragRowSize(true);
	ammoTable->SetRowLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

	// Label Appearance

	//Sizer

	/////////////

	// Cell Defaults
	ammoTable->SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_TOP);

	FillGrid();

}

void AmmoFrame::OnAddButtonClicked(wxCommandEvent& WXUNUSED(event))
{

	AmmoAddDialog* ammoAddDialog = new AmmoAddDialog(this, this, pDb);
	ammoAddDialog->ShowModal();

}

void AmmoFrame::OnShowDispersionButtonClicked(wxCommandEvent& WXUNUSED(event))
{
	wxGridCellCoordsArray cells = ammoTable->GetSelectedCells();
	
	if (!cells.IsEmpty()) {


		wxString dispersionText = ammoTable->GetCellValue(cells[0]);
		wxMessageDialog* messageDialog = new wxMessageDialog(NULL,
			dispersionText, wxT("Exclamation"),
			wxOK | wxICON_INFORMATION);
		messageDialog->ShowModal();
	}
	else {
		wxString dispersionText = "����� �������� �� ������, ������� ctrl";
		wxMessageDialog* messageDialog = new wxMessageDialog(NULL,
			dispersionText, wxT("Exclamation"),
			wxOK | wxICON_INFORMATION);
		messageDialog->ShowModal();
	}

}

void AmmoFrame::OnBackButtonClicked(wxCommandEvent& WXUNUSED(event))
{

	this->GetParent()->Show();
	Hide();

}

void AmmoFrame::OnNextButtonClicked(wxCommandEvent& WXUNUSED)
{
	wxGridCellCoordsArray cells = ammoTable->GetSelectedCells();
	if (cells.IsEmpty()) {
		wxString dispersionText = "�������� ������. ����� �������� �� ������, ������� ctrl";
		wxMessageDialog* messageDialog = new wxMessageDialog(NULL,
			dispersionText, wxT("Exclamation"),
			wxOK | wxICON_INFORMATION);
		messageDialog->ShowModal();
	}
	else {
		int id;
		ammoTable->GetCellValue(cells[0].GetRow(), 0).ToInt(&id);

		pDb->GetAmmoData(id, *pAmmo);
		ammoText = XRCCTRL(*pWeaponSystemFrame, "bulletStaticText", wxStaticText);
		ammoText->SetLabelText(pAmmo->GetName());

		this->GetParent()->Show();
		Hide();
	}
}

void AmmoFrame::OnDeleteButtonClicked(wxCommandEvent& WXUNUSED)
{

	// 1. Get the selected blocks
	wxGridBlocks selectedBlocks = ammoTable->GetSelectedBlocks();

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
		ammoTable->GetCellValue(rowToDelete, 0).ToInt(&deleteRow);
		pDb->DeleteAmmoTableRow(deleteRow);
		ammoTable->DeleteRows(rowToDelete, 1, true); // The 'true' argument suppresses the update
	}

	// 5. Refresh the grid
	ammoTable->ForceRefresh(); // Refresh to update the display
}

void AmmoFrame::OnDeleteKeyButtonClicked(wxKeyEvent& WXUNUSED)
{
	if (WXUNUSED.GetKeyCode() == WXK_DELETE) {
		// 1. Get the selected blocks
		wxGridBlocks selectedBlocks = ammoTable->GetSelectedBlocks();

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
			ammoTable->GetCellValue(rowToDelete, 0).ToInt(&deleteRow);
			pDb->DeleteAmmoTableRow(deleteRow);
			ammoTable->DeleteRows(rowToDelete, 1, true); // The 'true' argument suppresses the update
		}

		// 5. Refresh the grid
		ammoTable->ForceRefresh(); // Refresh to update the display

	}
}



void AmmoFrame::FillGrid()
{
	if (ammoTable->GetNumberRows() > 0) {
		ammoTable->DeleteRows(0, ammoTable->GetNumberRows());
	}
	std::vector<AmmoTableData> ammoTableDataV;
	ammoTableDataV = pDb->ReadAmmoTable();
	for (auto data : ammoTableDataV) {
		ammoTable->AppendRows(1);
		double rn = ammoTable->GetNumberRows();
		ammoTable->SetCellValue(ammoTable->GetNumberRows() - 1, 0, std::to_string(data.id));
		ammoTable->SetCellValue(ammoTable->GetNumberRows() - 1, 1, data.name);
		ammoTable->SetCellValue(ammoTable->GetNumberRows() - 1, 2, std::to_string(data.caliber));
		ammoTable->SetCellValue(ammoTable->GetNumberRows() - 1, 3, std::to_string(data.maxRange));
		ammoTable->SetCellValue(ammoTable->GetNumberRows() - 1, 4, std::to_string(data.mass));
		ammoTable->SetCellValue(ammoTable->GetNumberRows() - 1, 5, std::to_string(data.muzzleVelocity));
		ammoTable->SetCellValue(ammoTable->GetNumberRows() - 1, 6, data.dispersionEtaAndAngles);
	}
	wxSize size(800, 400);
	ammoTable->SetMaxSize(size);
}

void AmmoFrame::OnClose(wxCloseEvent& WXUNUSED(event))
{
	this->GetParent()->Close(true);
}