// Header
#include "die.h"
#include "tile.h"

// Includes
#include <stdio.h>
#include <gtk/gtk.h>

/// @brief Resolves the length of the row column
#define ROW_SIZE(row) (((row <= 5)) ? (row + 3) : (13 - row))

/// @brief Converts the row index into the row value
#define GET_ROW(row) ((row) + 2)

typedef struct
{
    /// @brief the GTK Grid of the board.
    GtkWidget* grid;

    /// @brief a dynamically allocated static array of tiles.
    tile_t*** tiles;

    /// @brief defines the rolling dice.
    die_t** dice;

    /// @brief indicates the columns of tiles that are occupied.
    /// Note: -1 indicates that no column in the row is occupied.
    ssize_t* occupiedColumns;

    /// @brief indicates the rows of the board that can be advanced.
    /// Note: -1 can refer to any row.
    ssize_t* validRows;

    /// @brief the number of rows in the array of tiles.
    size_t rows;

    /// @brief indicates the number of complete rows on the board.
    size_t complete;

    /// @brief indicates whether the die can be rolled.
    bool diceValid;

} board_t;


static void updateDice (GtkWidget* widget, gpointer data)
{
    die_t** dice = data;

    for (size_t diceIndex = 0; diceIndex < 4; ++diceIndex)
        if (dice[diceIndex]->valid)
        {
            dice[diceIndex]->value = (rand() % 6) + 1;
            dice[diceIndex]->vmt.update (dice[diceIndex]);
            dice[diceIndex]->valid = false;
        }
}

static void updateTile (GtkWidget* widget, gpointer data)
{
    (void) widget;

    tile_t* tile = data;
    tile->clicked = true;
    tile->vmt.update (tile);
}

static void updateBoard (GtkWidget* widget, gpointer data)
{
    bool reset = false;
    bool invalid = true;
    board_t* board = data;

    // Gets the Valid Tiles
    if (board->diceValid)
    {
        board->diceValid = false;
        for (size_t i = 0; i < 4; ++i)
            for (size_t j = 0; j < 4; ++j)
                if (i != j)
                    for (size_t row = 0; row < board->rows; ++row)
                        if (GET_ROW (row) == board->dice[i]->value + board->dice[j]->value)
                            if (board->occupiedColumns[row] + 1 < (ssize_t) ROW_SIZE (row))
                            {
                                board->tiles[row][board->occupiedColumns[row] + 1]->valid = true;
                                // Checks that All the Moves are Valid
                                for (size_t i = 0; i < 3; ++i)
                                {
                                    if (board->validRows[i] == -1 || board->validRows[i] == (ssize_t) row)
                                        invalid = false;
                                }
                            }
    }

    for (size_t i = 0; i < 3; ++i)
        printf ("%zd\n", board->validRows[i]);

    if (invalid)
        // Clears the Rows that are Invalid
        for (size_t row = 0; row < 3; ++row)
            for (size_t col = 0; col < ROW_SIZE (board->validRows[row]); ++col)
                board->tiles[row][col]->occupied = false;

    // Sets the "clicked" Tile to Occupied
    for (size_t row = 0; row < board->rows; ++row)
        for (size_t col = 0; col < ROW_SIZE (row); ++col)
            if (board->tiles[row][col]->clicked && board->tiles[row][col]->valid)
            {
                // Checks that the Move was Valid
                for (size_t i = 0; i < 3; ++i)
                {
                    if (board->validRows[i] == -1 || board->validRows[i] == row)
                    {
                        reset = true;
                        board->validRows[i] = (ssize_t) row; // <- Segment Fault Here
                        board->occupiedColumns[row] = col;

                        // Check if the Last Position of the Row is Occupied
                        if (col == ROW_SIZE(row) -1)
                        {
                            ++board->complete;
                            board->tiles[row][col]->complete = true;
                        }

                        board->tiles[row][col]->clicked = false;
                        board->tiles[row][col]->occupied = true;

                        // Sets all the Tiles in the Column Up to the Last Occupied Tile to Not Occupied
                        for (size_t c = 0; c < col; ++c)
                            board->tiles[row][c]->occupied = false;

                        break;
                    }
                }
            }

    if (reset == true)
    {
        // Resets the Valid Tiles when a Tile becomes Occupied
        for (size_t row = 0; row < board->rows; ++row)
            for (size_t col = 0; col < ROW_SIZE (row); ++col)
                board->tiles[row][col]->valid = false;

        // Resets the Die when a Tile becomes Occupied
        board->diceValid = true;

        for (size_t diceIndex = 0; diceIndex < 4; ++diceIndex)
            board->dice[diceIndex]->valid = true;
    }

    // Updates Each Tile on the Board
    for (size_t row = 0; row < board->rows; ++row)
        for (size_t col = 0; col < ROW_SIZE (row); ++col)
            board->tiles[row][col]->vmt.update (board->tiles[row][col]);
}

static board_t* boardInit (GtkWidget* window)
{
    // Allocates the board
    board_t* board = malloc (sizeof (board_t));
    if (board == NULL)
    {
        printf ("Failed to allocate memory for type board_t.\n");
        return NULL;
    }

    // Sets the # of rows in the board
    board->rows = 11;

    // Initializes the Number of Complete Rows to 0
    board->complete = 0;

    // Indicates that the Dice can be Rolled
    board->diceValid = true;

    // Initializes the grid of the board and sets it on the window
    board->grid = gtk_grid_new ();
    gtk_window_set_child (GTK_WINDOW (window), board->grid);

    // Initializes the Array Indicating the Rows on the Board that can be Advanced
    board->validRows = malloc (sizeof (ssize_t) * 3);
    if (board->validRows == NULL)
    {
        printf ("Failed to allocate memory for type ssize_t*.\n");
        return NULL;
    }

    for (size_t i = 0; i < 3; ++i)
        board->validRows[i] = -1;

    // Allocates Dynamic 2d Array of Tiles
    board->tiles = malloc (board->rows * sizeof (tile_t **));
    if (board->tiles == NULL)
    {
        printf ("Failed to allocate memory for row of tiles array.\n");
        return NULL;
    }

    for (size_t row = 0; row < board->rows; ++row)
    {
        board->tiles[row] = malloc (ROW_SIZE (row) * sizeof (tile_t*));
        if (board->tiles[row] == NULL)
        {
            printf ("Failed to allocate memory for column of tiles array.\n");
            return NULL;
        }
    }

    // Initializes the Tiles in the Tiles Array
    for (size_t r = 0; r < board->rows; ++r)
    {
        for (size_t c = 0; c < ROW_SIZE (r); ++c)
        {
            // TODO: consider whether the config is needed
            board->tiles[r][c] = tileInit (&(tileConfig_t)
            {
            });

            g_signal_connect (board->tiles[r][c]->vmt.widget, "clicked", G_CALLBACK (updateTile), board->tiles[r][c]);
            g_signal_connect (board->tiles[r][c]->vmt.widget, "clicked", G_CALLBACK (updateBoard), board);
            gtk_grid_attach (GTK_GRID(board->grid), board->tiles[r][c]->vmt.widget, c, r, 1, 1);
        }

        // Creates a label to indicate the row
        char* row = malloc (sizeof (char*));
        if (row == NULL)
        {
            printf ("Failed to allocate memory for type char*.\n");
            return NULL;
        }

        sprintf(row, "%zu", GET_ROW (r));
        GtkWidget* label = gtk_button_new_with_label (row);
        gtk_grid_attach (GTK_GRID (board->grid), label, ROW_SIZE (r), r, 1, 1);
        free (row);
    }

    // Initializes the Array Indicating the Columns of Tiles that are Occupied
    board->occupiedColumns = malloc (sizeof (ssize_t) * board->rows);
    if (board->occupiedColumns == NULL)
    {
        printf ("Failed to allocate memory for type size_t*.\n");
        return NULL;
    }

    for (size_t i = 0; i < board->rows; ++i)
        board->occupiedColumns[i] = -1;

    // Sets the Seed of the Random Number
    srand (time (NULL));

    // Initializes the Dice
    board->dice = malloc (sizeof (die_t*) * 4);
    if (board->dice == NULL)
    {
        printf ("Failed to allocate memory for type dice_t.\n");
        return NULL;
    }

    for (size_t diceIndex = 0; diceIndex < 4; ++diceIndex)
    {
        // TODO: consider whether the config is needed
        board->dice[diceIndex] = dieInit (&(dieConfig_t)
        {
        });

        gtk_grid_attach (GTK_GRID (board->grid), board->dice[diceIndex]->vmt.widget, 8 - diceIndex, 10, 1, 1);

        // Connects Dice to the "clicked" Event
        g_signal_connect (board->dice[diceIndex]->vmt.widget, "clicked", G_CALLBACK (updateDice), board->dice);
        g_signal_connect (board->dice[diceIndex]->vmt.widget, "clicked", G_CALLBACK (updateBoard), board);
    }

    return board;
}

static void freeBoard (GtkWidget* widget, gpointer data)
{
    (void) widget;

    board_t* board = data;

    // Deallocates Dynamic 2d Array of Tiles
    for (size_t row = 0; row < board->rows; ++row)
        for (size_t col = 0; col < ROW_SIZE (row); ++col)
            free (board->tiles[row][col]);

    for (size_t row = 0; row < board->rows; ++row)
        free (board->tiles[row]);
    free (board->tiles);

    // Deallocates the Array Indicating the Columns of Tiles that are Occupied
    free (board->occupiedColumns);

    // Deallocates the Rolling Dice
    for (size_t diceIndex = 0; diceIndex < 4; ++diceIndex)
        free (board->dice[diceIndex]);

    free (board->dice);

    // Deallocates the Array Indicating the Rows that can be Advanced
    free (board->validRows);

    // Deallocates the Board
    free (board);
}

static void activate (GtkApplication* app, gpointer data)
{
    GtkWidget* window;
    GtkCssProvider* provider;

    window = gtk_application_window_new (app);
    gtk_window_set_title (GTK_WINDOW (window), "Can't Stop");
    gtk_window_set_default_size (GTK_WINDOW (window), 390, 320);

    // Loads & Applies the CSS Style from File
    provider = gtk_css_provider_new ();
    gtk_css_provider_load_from_path (provider, "styles/styles.css");

    gtk_style_context_add_provider_for_display (
        gdk_display_get_default (),
        GTK_STYLE_PROVIDER (provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    g_object_unref(provider);

    board_t* board = boardInit (window);
    gtk_window_present (GTK_WINDOW (window));
    g_signal_connect (window, "destroy", G_CALLBACK (freeBoard), board);
}

int main (int argc, char** argv)
{
    GtkApplication* app;
    int status;

    app = gtk_application_new ("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
    status = g_application_run (G_APPLICATION (app), argc, argv);
    g_object_unref (app);

    return status;
}
