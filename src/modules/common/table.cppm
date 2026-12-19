module;
#include "wx/grid.h"

export module table;
import defines;

export void createTable(wxWindow *parent, int rows, int columns)
{
    wxGrid *grid = new wxGrid(parent, wxID_ANY, wxDefaultPosition, wxSize(400, 300));

    grid->CreateGrid(rows, columns);
    grid->EnableEditing(false);

    grid->BeginBatch();
    grid->SetDefaultRowSize(60, true);
    grid->SetDefaultColSize(120, true);

    for (int row = 0; row < rows; ++row)
    {
        grid->SetRowSize(row, 60);
    }
    for (int column = 0; column < columns; ++column)
    {
        grid->SetColSize(column, 120);
    }
    grid->EndBatch();

    grid->SetCellValue(0, 0, wxT("TEST"));
    grid->DisableDragRowSize();
    grid->DisableDragColSize();
    grid->DisableDragGridSize();

    grid->ForceRefresh();
    grid->Fit();
    parent->SetClientSize(grid->GetSize());
    parent->Layout();
}

// To be used for real data
// const wxString rowLabels[] = { wxT("Row A"), wxT("Row B"), wxT("Row C") };
// const wxString colLabels[] = { wxT("Col 1"), wxT("Col 2"), wxT("Col 3") };

// for (int r = 0; r < rows && r < WXSIZEOF(rowLabels); ++r) {
//     grid->SetRowLabelValue(r, rowLabels[r]);
// }
// for (int c = 0; c < columns && c < WXSIZEOF(colLabels); ++c) {
//     grid->SetColLabelValue(c, colLabels[c]);
// }