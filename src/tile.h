#ifndef TILE_H
#define TILE_H

// Includes
#include <stdbool.h>
#include <gtk/gtk.h>

typedef void (tileUpdate_t) (void* widget);
typedef struct
{
    tileUpdate_t* update;
    GtkWidget* widget;

} tileVmt_t;

typedef struct
{

} tileConfig_t;

typedef struct
{
    tileVmt_t vmt;
    tileConfig_t config;

    /// @brief sets the CSS Style of the widget.
    char* style;

    /// @brief indicates that the widget is occupied.
    bool occupied;

    /// @brief indicates that the widget has been clicked.
    bool clicked;

    /// @brief indicates whether the tile is a valid tile to move to.
    bool valid;

    /// @brief indicates whether the occupied column in the row completes the row.
    bool complete;

} tile_t;

tile_t* tileInit (tileConfig_t* config);

#endif // TILE_H