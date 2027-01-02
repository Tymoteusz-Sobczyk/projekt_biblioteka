module;
#include "wx/grid.h"
#include <pqxx/pqxx>
#include <iostream>

export module table;
import defines;

// Function defines
std::vector<std::vector<std::string>> getData(wxString const &query, std::optional<pqxx::connection> &database)
{
    try{
        pqxx::work transaction(*database);

        pqxx::result result = transaction.exec(query.ToStdString(wxConvUTF8));
        auto amount_of_rows = result.size();
        auto amount_of_columns = result.columns();

        std::vector<std::vector<std::string>> rows(amount_of_rows, std::vector<std::string>(amount_of_columns));
        transaction.commit();
        for (int row = 0; row < amount_of_rows; ++row)
        {
            for (int column = 0; column < amount_of_columns; ++column)
            {
                rows[row][column] = result[row][column].as<std::string>();
            }
        }
        return rows;
    }catch (std::exception const &e){
        std::cerr << e.what() << "\n";
        return {};
    }
}

export wxGrid *createTable(wxWindow *parent, int const &rows, int const &columns, std::optional<pqxx::connection> &database, wxString query, wxString const column_labels[])
{
    if (columns == sizeof(*column_labels) / sizeof(column_labels[0]))
    {
        std::cerr << "Columns_labels do not match amount of columns" << std::endl;
        throw 1;
    };

    std::vector<std::vector<std::string>> data = getData(query.ToStdString(), database);
    wxGrid *grid = new wxGrid(parent, wxID_ANY, wxDefaultPosition, wxSize(400, 300));

    grid->CreateGrid(rows, columns);
    grid->EnableEditing(false);

    grid->BeginBatch();
    grid->SetDefaultRowSize(60, true);
    grid->SetDefaultColSize(120, true);

    for (int i = 0; i < data.size() && i < rows; i++)
    {
        for (int j = 0; j < data[i].size() && j < columns; j++)
        {
            grid->SetCellValue(i, j, data[i][j]);
        }
    }
    for (int row = 0; row < rows; row++)
    {
        grid->SetRowSize(row, 25);
    }
    for (int column = 0; column < columns; column++)
    {
        grid->SetColSize(column, 60);
        grid->SetColLabelValue(column, column_labels[column]);
    }

    grid->EndBatch();

    grid->SetRowLabelSize(0); // removes the duplicate 1..10 column
    grid->AutoSizeColumns();

    int totalW = grid->GetRowLabelSize();
    for (int c = 0; c < columns; ++c) totalW += grid->GetColSize(c);

    int totalH = grid->GetColLabelSize();
    for (int r = 0; r < rows; ++r) totalH += grid->GetRowSize(r);

    grid->SetMinClientSize(wxSize(totalW + 2, totalH + 2));

    grid->DisableDragRowSize();
    grid->DisableDragColSize();
    grid->DisableDragGridSize();
    grid->ForceRefresh();

    return grid;
}

// Returns the amount of rows of actual data
export int repopulateTable(wxString const &query, wxGrid *grid, std::optional<pqxx::connection> &database)
{

    std::vector<std::vector<std::string>> data = getData(query.ToStdString(), database);
    grid->BeginBatch();
    int columns = data[0].size();
    int current_row_count = data.size();
    for (int i = 0; i < current_row_count; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            grid->SetCellValue(i, j, data[i][j]);
        }
    }
    if (current_row_count < 10)
    {
        for (int i = current_row_count; i < grid->GetNumberRows(); i++)
        {
            for (int j = 0; j < columns; j++)
            grid->SetCellValue(i, j, wxEmptyString);
        }
    }
    grid->EndBatch();
    grid->ForceRefresh();
    return current_row_count;
}

