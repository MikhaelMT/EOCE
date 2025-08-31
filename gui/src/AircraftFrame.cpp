#include "AircraftFrame.h"

#include "AircraftAddDialog.h"

#include <set>

wxBEGIN_EVENT_TABLE(AircraftFrame, wxFrame)
    EVT_BUTTON(XRCID("backButton"), AircraftFrame::OnBackButtonClicked)
    EVT_BUTTON(XRCID("addButton"), AircraftFrame::OnAddButtonClicked)
    EVT_BUTTON(XRCID("nextButton"), AircraftFrame::OnNextButtonClicked)
	EVT_BUTTON(XRCID("deleteButton"), AircraftFrame::OnDeleteButtonClicked)
	EVT_KEY_DOWN(AircraftFrame::OnDeleteKeyButtonClicked)
    EVT_CLOSE(AircraftFrame::OnClose)
wxEND_EVENT_TABLE()

AircraftFrame::AircraftFrame(wxWindow* parent, Database* db, std::shared_ptr<UAV> pUav, EOCEMainFrame* pMainFrame)
{

    wxXmlResource::Get()->LoadFrame(this, parent, "AircraftWindow");
	pDb = db;
	this->pMainFrame = pMainFrame;
	this->pUav = pUav;

	this->SetSizeHints(wxSize(1000, 800), wxDefaultSize);

	//Инициализация таблицы
	aircraftTable = XRCCTRL(*this, "aircraftTable", wxGrid);

	aircraftTable->CreateGrid(0, 9, wxGrid::wxGridSelectionModes::wxGridSelectCells);

	aircraftTable->EnableEditing(false);
	aircraftTable->EnableGridLines(true);
	aircraftTable->EnableDragGridSize(false);
	aircraftTable->SetClientSize(800, 800);
	aircraftTable->SetSizeHints(800, 500);

	// Columns
	aircraftTable->SetColSize(0, 80);
	aircraftTable->SetColSize(1, 80);
	aircraftTable->SetColSize(2, 80);
	aircraftTable->SetColSize(3, 80);
	aircraftTable->SetColSize(4, 80);
	aircraftTable->SetColSize(5, 80);
	aircraftTable->SetColSize(6, 80);
	aircraftTable->SetColSize(7, 80);
	aircraftTable->SetColSize(8, 80);
	aircraftTable->EnableDragColMove(false);
	aircraftTable->EnableDragColSize(true);
	aircraftTable->SetColLabelValue(0, wxString::FromUTF8("id"));
	aircraftTable->SetColLabelValue(1, wxString::FromUTF8("Название"));
	aircraftTable->SetColLabelValue(2, wxString::FromUTF8("Макс. скорость"));
	aircraftTable->SetColLabelValue(3, wxString::FromUTF8("Ускорение"));
	aircraftTable->SetColLabelValue(4, wxString::FromUTF8("Масса"));
	aircraftTable->SetColLabelValue(5, wxString::FromUTF8("Момент тяги"));
	aircraftTable->SetColLabelValue(6, wxString::FromUTF8("Момент рывка"));
	aircraftTable->SetColLabelValue(7, wxString::FromUTF8("Момент крена"));
	aircraftTable->SetColLabelValue(8, wxEmptyString);
	aircraftTable->SetColLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

	// Rows
	aircraftTable->EnableDragRowSize(true);
	aircraftTable->SetRowLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

	// Label Appearance

	//Sizer

	/////////////

	// Cell Defaults
	aircraftTable->SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_TOP);

	FillGrid();
}

void AircraftFrame::OnBackButtonClicked(wxCommandEvent& WXUNUSED(event))
{

    this->GetParent()->Show();
    Hide();

}

void AircraftFrame::OnNextButtonClicked(wxCommandEvent& WXUNUSED)
{
	wxGridCellCoordsArray cells = aircraftTable->GetSelectedCells();
	if (cells.IsEmpty()) {
		wxString dispersionText = "�������� ������. ����� �������� �� ������, ������� ctrl";
		wxMessageDialog* messageDialog = new wxMessageDialog(NULL,
			dispersionText, wxT("Exclamation"),
			wxOK | wxICON_INFORMATION);
		messageDialog->ShowModal();
	}
	else {
		int id;
		aircraftTable->GetCellValue(cells[0].GetRow(), 0).ToInt(&id);

		pDb->GetUAVData(id, *pUav);
		aircraftText = XRCCTRL(*pMainFrame, "uavStaticText", wxStaticText);
		aircraftText->SetLabelText(pUav->GetName());

		this->GetParent()->Show();
		Hide();
	}
}

void AircraftFrame::OnAddButtonClicked(wxCommandEvent& WXUNUSED)
{
	AircraftAddDialog* aircraftAddDialog = new AircraftAddDialog(this, this, pDb);
	aircraftAddDialog->ShowModal();
}

void AircraftFrame::OnDeleteButtonClicked(wxCommandEvent& WXUNUSED)
{
	// 1. Get the selected blocks
	wxGridBlocks selectedBlocks = aircraftTable->GetSelectedBlocks();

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
		aircraftTable->GetCellValue(rowToDelete, 0).ToInt(&deleteRow);
		pDb->DeleteAircraftTableRow(deleteRow);
		aircraftTable->DeleteRows(rowToDelete, 1, true); // The 'true' argument suppresses the update
	}

	// 5. Refresh the grid
	aircraftTable->ForceRefresh(); // Refresh to update the display
}

void AircraftFrame::OnDeleteKeyButtonClicked(wxKeyEvent& WXUNUSED)
{
	if (WXUNUSED.GetKeyCode() == WXK_DELETE) {
		// 1. Get the selected blocks
		wxGridBlocks selectedBlocks = aircraftTable->GetSelectedBlocks();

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
			aircraftTable->GetCellValue(rowToDelete, 0).ToInt(&deleteRow);
			pDb->DeleteAircraftTableRow(deleteRow);
			aircraftTable->DeleteRows(rowToDelete, 1, true); // The 'true' argument suppresses the update
		}

		// 5. Refresh the grid
		aircraftTable->ForceRefresh(); // Refresh to update the display

	}
}

void AircraftFrame::FillGrid()
{

	if (aircraftTable->GetNumberRows() > 0) {
		aircraftTable->DeleteRows(0, aircraftTable->GetNumberRows());
	}
	std::vector<AircraftTableData> aircraftTableDataV;
	aircraftTableDataV = pDb->ReadAircraftTable();
	for (auto data : aircraftTableDataV) {
		aircraftTable->AppendRows(1);
		double rn = aircraftTable->GetNumberRows();
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 0, std::to_string(data.id));
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 1, data.name);
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 2, std::to_string(data.maxSpeed));
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 3, std::to_string(data.acceleration));
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 4, std::to_string(data.mass));
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 5, std::to_string(data.pitch));
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 6, std::to_string(data.yaw));
		aircraftTable->SetCellValue(aircraftTable->GetNumberRows() - 1, 7, std::to_string(data.roll));
	}
	wxSize size(800, 400);
	aircraftTable->SetMaxSize(size);

}

void AircraftFrame::OnClose(wxCloseEvent& event)
{
    this->GetParent()->Close(true);
}