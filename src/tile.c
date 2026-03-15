// Headers
#include "tile.h"

static void updateColor (tile_t* tile, char* style)
{
    if (gtk_widget_has_css_class (tile->vmt.widget, style) == false)
    {
        gtk_widget_remove_css_class (tile->vmt.widget, tile->style);

        tile->style = style;
        gtk_widget_add_css_class (tile->vmt.widget, tile->style);
    }
}

static void update (void* widget)
{
    tile_t* tile = widget;

    // Note: the conditions are ordered from highest to lowest precedence
    if (tile->complete) updateColor (tile, "tile-complete");
    else if (tile->occupied) updateColor (tile, "tile-occupied");
    else if (tile->valid) updateColor (tile, "tile-valid");
    else updateColor (tile, "tile");
}

tile_t* tileInit (tileConfig_t* config)
{
    tile_t* tile = malloc (sizeof (tile_t));
    if (tile == NULL)
    {
        printf ("Failed to allocate memory for type tile_t.\n");
        return NULL;
    }

    *tile = (tile_t)
    {
        .vmt =
        {
            .update = update,
            .widget = gtk_button_new ()
        },
        // The Default Style
        .style = "tile",

        // The Defalt Tile Configuration
        .occupied = false,
        .clicked = false,
        .valid = false,
        .complete = false
    };

    // Applies a CSS class to the widget
    gtk_widget_add_css_class (tile->vmt.widget, tile->style);

    return tile;
}