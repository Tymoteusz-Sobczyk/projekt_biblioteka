module;
#include <wx/listbook.h>
#include <wx/generic/grid.h>
#include <pqxx/pqxx>
#include <wx/wx.h>
#include <string>



export module booksNote;
import table;
import defines;
import exception_handler;

export class booksNote : public wxPanel
{
public:
    booksNote(wxListbook *notebook, std::optional<pqxx::connection> &database);

private:
    wxGrid* table;
    // Simple variable for dynamically changing shown rows in table
    // initially 0, because we show rows from starting point = 1
    int offset = 0;
    int total_rows_count;

    int current_rows_count;
    // Magic numbers needed for accept_edit_button
    int INTERACTION_MODE = 0;
    #define EDIT_MODE 1
    #define ADD_MODE 0

    wxListbook *notebook;
    std::optional<pqxx::connection> &database;
    wxButton *previous_button;
    wxButton *next_button;
    wxTextCtrl *title_input;
    wxTextCtrl *publisher_input;
    wxTextCtrl *year_input;
    wxChoice *authors_list;
    wxChoice *genres_list;
    wxChoice *book_indices_list;
    // Needed for checking author foreign key
    wxArrayString author_indices;
    wxArrayString author_options;
    // Needed for checking genre foreign key
    wxArrayString genre_indices;
    wxArrayString genre_options;
    // Editing existing book
    wxArrayString book_indices;
    wxButton *clear_selection;
    wxButton *accept_edit_button;

    // Functions and methods

    // Repetitive tasks
    wxChoice *createList(wxString query, wxArrayString &indices, wxArrayString &options);
    wxChoice *createList(wxString query, wxArrayString &indices, int EVENT_ID);
    int getTotalRows();
    bool isInt(std::string const &string) const;
    int const matchNameToId(wxArrayString const &names, wxArrayString const &indices, std::string const &string) const;
    void updateList(wxString const query, wxArrayString &options, wxChoice *list);
    void onDelete(int id);

    // Event handling
    void onPrevious(wxCommandEvent &event);
    void onNext(wxCommandEvent &event);
    void onSelect(wxCommandEvent &event);
    void onClearSelection(wxCommandEvent &event);
    void onCommit(wxCommandEvent &event);
    void onDelete1(wxCommandEvent &event);
    void onDelete2(wxCommandEvent &event);
    void onDelete3(wxCommandEvent &event);
    void onDelete4(wxCommandEvent &event);
    void onDelete5(wxCommandEvent &event);
    void onDelete6(wxCommandEvent &event);
    void onDelete7(wxCommandEvent &event);
    void onDelete8(wxCommandEvent &event);
    void onDelete9(wxCommandEvent &event);
    void onDelete10(wxCommandEvent &event);
    DECLARE_EVENT_TABLE();
};

BEGIN_EVENT_TABLE(booksNote, wxPanel)

EVT_BUTTON(ID::ID_PREVIOUS, booksNote::onPrevious)
EVT_BUTTON(ID::ID_NEXT, booksNote::onNext)
EVT_CHOICE(ID::ID_SELECT, booksNote::onSelect)
EVT_BUTTON(ID::ID_CLEAR, booksNote::onClearSelection)
EVT_BUTTON(ID::ID_COMMIT, booksNote::onCommit)

EVT_BUTTON(ID::ID_DELETE1, booksNote::onDelete1)
EVT_BUTTON(ID::ID_DELETE2, booksNote::onDelete2)
EVT_BUTTON(ID::ID_DELETE3, booksNote::onDelete3)
EVT_BUTTON(ID::ID_DELETE4, booksNote::onDelete4)
EVT_BUTTON(ID::ID_DELETE5, booksNote::onDelete5)
EVT_BUTTON(ID::ID_DELETE6, booksNote::onDelete6)
EVT_BUTTON(ID::ID_DELETE7, booksNote::onDelete7)
EVT_BUTTON(ID::ID_DELETE8, booksNote::onDelete8)
EVT_BUTTON(ID::ID_DELETE9, booksNote::onDelete9)
EVT_BUTTON(ID::ID_DELETE10, booksNote::onDelete10)
END_EVENT_TABLE()

booksNote::booksNote(wxListbook *notebook, std::optional<pqxx::connection> &database) : notebook(notebook), database(database){
    Create(notebook, wxID_ANY);
    total_rows_count = getTotalRows();


    wxStaticText *note_label = new wxStaticText(this, wxID_ANY, wxT("Wszystkie książki"), wxDefaultPosition, wxDefaultSize);

    table = createTable(this, 10, 6, database, books_query, books_cols_labels);
    current_rows_count = table->GetNumberRows();
    wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer *table_and_delete_buttons = new wxBoxSizer(wxHORIZONTAL);

    sizer->Add(note_label, 0,  wxTOP, 8);
    table_and_delete_buttons->Add(table, 0, wxEXPAND | wxALL, 10);

    wxBoxSizer *delete_buttons_sizer = new wxBoxSizer(wxVERTICAL);
    // wxStaticText *delete_buttons_label = new wxStaticText(this, wxID_ANY, wxT("Usuwanie"), wxDefaultPosition, wxDefaultSize);
    // delete_buttons_label->SetMinSize(wxSize(-1, 20));
    // delete_buttons_sizer->Add(delete_buttons_label, 0,  wxALL, 5);

    delete_buttons_sizer->AddSpacer(table->GetColLabelSize());
    // Create 10 buttons with 10 next ID_DELETE's
    for (int i = 0; i < 10; i++)
    {
        int row_height = table->GetRowSize(i);
        wxButton *delete_button = new wxButton(this, ID_DELETE1 + i, wxT("X " + std::to_string(i + 1)),wxDefaultPosition,wxSize(24, 22), wxBU_EXACTFIT);
        delete_button->SetMinSize(wxSize(24, row_height));
        delete_buttons_sizer->Add(delete_button, 0,  wxLEFT | wxRIGHT, 2);
    }

    table_and_delete_buttons->Add(delete_buttons_sizer, 0 ,  wxALL, 5);

    sizer->Add(table_and_delete_buttons, 0, wxALL, 8);

    // Buttons for navigating books table
    previous_button = new wxButton(this, ID::ID_PREVIOUS, wxT("<--"));
    next_button = new wxButton(this, ID::ID_NEXT, wxT("-->"));

    wxBoxSizer *buttons_sizer = new wxBoxSizer(wxHORIZONTAL);
    buttons_sizer->Add(previous_button, 0, wxALIGN_LEFT | wxALL, 5);
    buttons_sizer->Add(next_button, 0, wxALIGN_LEFT | wxALL, 5);

    sizer->Add(buttons_sizer, 0, wxLEFT | wxALL, 8);

    // "Form" for adding or editing an entry in table
    // -----------------------------------------------------------------------------
    wxBoxSizer *inputs_sizer = new wxBoxSizer(wxHORIZONTAL);

    // Title inputs
    wxBoxSizer *title_input_sizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText *title_label = new wxStaticText(this, wxID_ANY, wxT("Nowy tytuł:"));
    title_input = new wxTextCtrl(this, wxID_ANY, wxT(""));
    title_input->SetHint(wxT("...."));
    title_input_sizer->Add(title_label, 0,  wxALL, 5);
    title_input_sizer->Add(title_input, 0, wxALL, 5);

    inputs_sizer->Add(title_input_sizer, 0, wxALIGN_LEFT | wxALL, 5);

    // Publisher inputs
    wxBoxSizer *publisher_input_sizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText *publisher_label = new wxStaticText(this, wxID_ANY, wxT("Wydawnictwo:"));
    publisher_input = new wxTextCtrl(this, wxID_ANY, wxT(""));
    publisher_input->SetHint(wxT("...."));
    publisher_input_sizer->Add(publisher_label, 0, wxALL, 5);
    publisher_input_sizer->Add(publisher_input, 0, wxALL, 5);

    inputs_sizer->Add(publisher_input_sizer, 0, wxALIGN_LEFT | wxALL, 5);

    // Year of release inputs
    wxBoxSizer *year_input_sizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText *year_label = new wxStaticText(this, wxID_ANY, wxT("Rok publikacji:"));
    year_input = new wxTextCtrl(this, wxID_ANY, wxT(""));
    year_input->SetHint(wxT("...."));
    year_input_sizer->Add(year_label, 0, wxALL, 5);
    year_input_sizer->Add(year_input, 0, wxALL, 5);

    inputs_sizer->Add(year_input_sizer, 0, wxALIGN_LEFT | wxALL, 5);

    // "Form" for lists of authors and genres
    wxBoxSizer *lists_sizer = new wxBoxSizer(wxHORIZONTAL);

    // Author's dropdown list
    wxBoxSizer *authors_sizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText *author_label = new wxStaticText(this, wxID_ANY, wxT("Autor:"));
    authors_list = createList("SELECT id, imie || ' ' || nazwisko FROM autorzy ORDER BY nazwisko ASC", author_indices, author_options);
    authors_sizer->Add(author_label, 0, wxALL, 5);
    authors_sizer->Add(authors_list, 0, wxALL, 5);

    lists_sizer->Add(authors_sizer, 0, wxALIGN_LEFT | wxALL, 5);

    // Genre's dropdown list
    wxBoxSizer *genres_sizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText *genre_label = new wxStaticText(this, wxID_ANY, wxT("Gatunek:"));
    genres_list = createList("SELECT id, nazwa FROM gatunki ORDER BY nazwa ASC", genre_indices, genre_options);
    genres_sizer->Add(genre_label, 0, wxALL, 5);
    genres_sizer->Add(genres_list, 0, wxALL, 5);

    lists_sizer->Add(genres_sizer, 0, wxALIGN_LEFT | wxALL, 5);

    // ID dropdown list
    wxBoxSizer *id_sizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText *id_label = new wxStaticText(this, wxID_ANY, wxT("ID"));
    book_indices_list = createList("SELECT id FROM książki ORDER BY id ASC", book_indices, ID::ID_SELECT);
    id_sizer->Add(id_label, 0, wxALL, 5);
    id_sizer->Add(book_indices_list, 0, wxALL, 5);

    lists_sizer->Add(id_sizer, 0, wxALIGN_LEFT | wxALL, 5);
    // Clear id selection button
    clear_selection = new wxButton(this, ID::ID_CLEAR, wxT("X"));
    clear_selection->SetSize(clear_selection->GetBestSize());
    clear_selection->SetMinSize(wxSize(20,20));


    lists_sizer->Add(clear_selection, 0, wxALIGN_LEFT | wxALIGN_BOTTOM | wxALL, 5);

    accept_edit_button = new wxButton(this, ID::ID_COMMIT, wxT("Dodaj książkę"));

    sizer->Add(inputs_sizer, 0, wxALIGN_LEFT | wxALL, 5);
    sizer->Add(lists_sizer, 0, wxALIGN_LEFT | wxALL, 5);
    sizer->Add(accept_edit_button, 0, wxALIGN_LEFT | wxALL, 5);
    SetSizer(sizer);
    Layout();
}

wxChoice *booksNote::createList(wxString const query, wxArrayString &indices, wxArrayString &options)
{
    // Acquiring data
    try{
        pqxx::work transaction(*database);

        pqxx::result result = transaction.exec(query.ToStdString(wxConvUTF8));
        auto amount_of_rows = result.size();

        transaction.commit();
        for (int row = 0; row < amount_of_rows; ++row)
        {
            indices.Add(result[row][0].as<std::string>());
            options.Add(result[row][1].as<std::string>());
        }
    }catch (std::exception const &e){
        exceptionMessage(std::current_exception(), this);
        return {};
    }

    wxChoice *list = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, options);
    return list;
}

wxChoice *booksNote::createList(wxString  const query, wxArrayString &indices, int EVENT_ID)
{
    // Acquiring data
    try{
        pqxx::work transaction(*database);

        pqxx::result result = transaction.exec(query.ToStdString(wxConvUTF8));
        auto amount_of_rows = result.size();

        transaction.commit();
        for (int row = 0; row < amount_of_rows; ++row)
        {
            indices.Add(result[row][0].as<std::string>());
        }
    }catch (std::exception const &e){
        exceptionMessage(std::current_exception(), this);
        return {};
    }

    wxChoice *list = new wxChoice(this, EVENT_ID, wxDefaultPosition, wxDefaultSize, indices);
    return list;
}

void booksNote::updateList(wxString const query, wxArrayString &options, wxChoice *list)
{
    // Acquiring data
    options.Clear();
    try{
        pqxx::work transaction(*database);

        pqxx::result result = transaction.exec(query.ToStdString(wxConvUTF8));
        auto amount_of_rows = result.size();

        transaction.commit();
        for (int row = 0; row < amount_of_rows; ++row)
        {
            options.Add(result[row][0].as<std::string>());
        }
    }catch (std::exception const &e){
        exceptionMessage(std::current_exception(), this);
        return;
    }
    list->Set(options);
}

int booksNote::getTotalRows()
{
    try{
        pqxx::work transaction(*database);
        int count  = transaction.query_value<int>("SELECT COUNT(id) FROM książki;");
        transaction.commit();
        return count;
    }catch (std::exception const &e){
        exceptionMessage(std::current_exception(), this);
        return 0;
    }
}

void booksNote::onPrevious(wxCommandEvent &event)
{
    if (offset == 0)
    {
        return;
    }
    offset -= 10;
    std::string query = "SELECT k.id, k.tytuł, a.imie || ' ' || a.nazwisko as autor, g.nazwa, k.wydawnictwo, k.rok_wydania FROM książki as k LEFT JOIN gatunki g ON k.gatunek_id=g.id LEFT JOIN autorzy a ON k.autor_id=a.id ORDER BY id ASC LIMIT 10";
    query += " OFFSET " + std::to_string(offset) + ";";
    current_rows_count = repopulateTable(query, table, database);
}

void booksNote::onNext(wxCommandEvent &event)
{
    if (offset + 10 >= total_rows_count)
    {
        return;
    }
    offset += 10;
    std::string query = "SELECT k.id, k.tytuł, a.imie || ' ' || a.nazwisko as autor, g.nazwa, k.wydawnictwo, k.rok_wydania FROM książki as k LEFT JOIN gatunki g ON k.gatunek_id=g.id LEFT JOIN autorzy a ON k.autor_id=a.id ORDER BY id ASC LIMIT 10";
    query += " OFFSET " + std::to_string(offset) + ";";
    current_rows_count = repopulateTable(query, table, database);
}

void booksNote::onSelect(wxCommandEvent &event)
{
    if ( INTERACTION_MODE == EDIT_MODE) return;
    accept_edit_button->SetLabel("Edytuj książkę");
    INTERACTION_MODE = EDIT_MODE;
}

void booksNote::onClearSelection(wxCommandEvent &event)
{
    if (INTERACTION_MODE == ADD_MODE) return;
    book_indices_list->SetSelection(wxNOT_FOUND);
    accept_edit_button->SetLabel("Dodaj książkę");
    INTERACTION_MODE = ADD_MODE;
}

// TO DO:
// Handling database SQL errors
void booksNote::onCommit(wxCommandEvent &event)
{
    std::string title = title_input->GetValue().utf8_string();
    if (title.empty())
    {
        wxMessageBox("Tytuł nie może być pusty!", "Tekst", wxOK | wxICON_WARNING, this);
        return;
    }

    std::string genre = genres_list->GetStringSelection().utf8_string();
    int genre_id = matchNameToId(genre_options, genre_indices, genre);
    if (genre_id == wxNOT_FOUND)
    {
        wxMessageBox("Gatunek nie może być pusty!", "Tekst", wxOK | wxICON_WARNING, this);
        return;
    }

    std::string year = year_input->GetValue().utf8_string();
    if (!isInt(year))
    {
        wxMessageBox("Niedozwolone znaki w polu 'Rok publikacji'!", "Tekst", wxOK | wxICON_WARNING, this);
        return;
    }

    std::string publisher = publisher_input->GetValue().utf8_string();
    std::string author = authors_list->GetStringSelection().utf8_string();
    int author_id = matchNameToId(author_options, author_indices, author);

    if (INTERACTION_MODE == EDIT_MODE)
    {
        try
        {
            int id = book_indices_list->GetSelection();
            int book_id = std::stoi(book_indices[id].ToStdString(wxConvUTF8));
            pqxx::work transaction(*database);
                transaction.exec_params(
                "UPDATE książki SET tytuł = $1, gatunek_id = $2, autor_id = $3, wydawnictwo = $4, rok_wydania = $5 WHERE id = $6",
                title,
                genre_id,
                author_id,
                publisher,
                year,
                book_id
                );
            transaction.commit();
        }catch (std::exception const &e)
        {
            exceptionMessage(std::current_exception(), this);
            return;
        }
    }else
    {
        try
        {
            int id = book_indices_list->GetSelection();
            pqxx::work transaction(*database);
            transaction.exec_params(
            "INSERT INTO książki (tytuł, gatunek_id, autor_id, wydawnictwo, rok_wydania) VALUES ($1,$2,$3,$4,$5)",
            title,
            genre_id,
            author_id,
            publisher,
            year
            );
            transaction.commit();
        }catch (std::exception const &e)
        {
            exceptionMessage(std::current_exception(), this);
            return;
        }
    }
    total_rows_count++;
    std::string query = "SELECT k.id, k.tytuł, a.imie || ' ' || a.nazwisko as autor, g.nazwa, k.wydawnictwo, k.rok_wydania FROM książki as k LEFT JOIN gatunki g ON k.gatunek_id=g.id LEFT JOIN autorzy a ON k.autor_id=a.id ORDER BY id ASC LIMIT 10";
    query += " OFFSET " + std::to_string(offset) + ";";
    current_rows_count = repopulateTable(query, table, database);
    updateList("SELECT id FROM książki ORDER BY id ASC", book_indices, book_indices_list);
}

bool booksNote::isInt(std::string const &string) const
{
    // Year is not obligatory in my database
    if (string.empty()) return true;
    try
    {
        size_t pos = 0;
        (void)std::stoi(string, &pos, 10);
        return pos == string.size();
    }catch (std::exception const &e)
    {
        return false;
    }
}

int const booksNote::matchNameToId(wxArrayString const &names, wxArrayString const &indices, std::string const &string) const
{
    for (int i = 0; i < names.size(); i++)
    {
        if (string == names[i])
        {
            return std::stoi(indices[i].ToStdString(wxConvUTF8));
        }
    }
    return wxNOT_FOUND;
}

void booksNote::onDelete(int id)
{
    if (id >= current_rows_count) return;
    try
    {
        int target = std::stoi(book_indices[id + offset].ToStdString(wxConvUTF8));
        pqxx::work transaction(*database);
        transaction.exec_params(
        "DELETE FROM książki WHERE id = $1",
        target
        );
        transaction.commit();
        total_rows_count--;
        if (offset >= total_rows_count && offset > 0)
        {
            offset = std::max(0, offset - 10);
        }
        updateList("SELECT id FROM książki ORDER BY id ASC", book_indices, book_indices_list);
        std::string query = "SELECT k.id, k.tytuł, a.imie || ' ' || a.nazwisko as autor, g.nazwa, k.wydawnictwo, k.rok_wydania FROM książki as k LEFT JOIN gatunki g ON k.gatunek_id=g.id LEFT JOIN autorzy a ON k.autor_id=a.id ORDER BY id ASC LIMIT 10";
        query += " OFFSET " + std::to_string(offset) + ";";
        current_rows_count = repopulateTable(query, table, database);
        if (current_rows_count == 0)
        {
            wxCommandEvent dummyEvent(wxEVT_BUTTON);
            onPrevious(dummyEvent);
        };
    }catch (std::exception const &e)
    {
        exceptionMessage(std::current_exception(), this);
    }
}

void booksNote::onDelete1(wxCommandEvent &event) { onDelete(0); }
void booksNote::onDelete2(wxCommandEvent &event) { onDelete(1); }
void booksNote::onDelete3(wxCommandEvent &event) { onDelete(2); }
void booksNote::onDelete4(wxCommandEvent &event) { onDelete(3); }
void booksNote::onDelete5(wxCommandEvent &event) { onDelete(4); }
void booksNote::onDelete6(wxCommandEvent &event) { onDelete(5); }
void booksNote::onDelete7(wxCommandEvent &event) { onDelete(6); }
void booksNote::onDelete8(wxCommandEvent &event) { onDelete(7); }
void booksNote::onDelete9(wxCommandEvent &event) { onDelete(8); }
void booksNote::onDelete10(wxCommandEvent &event) { onDelete(9); }
