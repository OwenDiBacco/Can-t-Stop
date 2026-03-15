// Header
#include "die.h"

static void update (void* widget)
{
    die_t* die = widget;

    char* value = malloc (sizeof (char*));
    if (value == NULL)
    {
        printf ("Failed to allocate memory for type char*.\n");
        return;
    }

    sprintf (value, "%zu", die->value);
    gtk_button_set_label (GTK_BUTTON (die->vmt.widget), value);
    free (value);
}

die_t* dieInit (dieConfig_t* config)
{
    die_t* die = malloc (sizeof (die_t));
    if (die == NULL)
    {
        printf ("Failed to allocate memory for type die_t.\n");
        return NULL;
    }

    *die = (die_t)
    {
        .vmt =
        {
            /// @brief Defines the update function for the die widget class.
            .update = update,

            /// @brief Initializes the die widget (the initial value is set to '-').
            .widget = gtk_button_new_with_label ("-")
        },

        // The Default Configuration of a Die
        .valid = true,
        .value = 0
    };

    return die;
}