#ifndef DIE_H
#define DIE_H

// Includes
#include <gtk/gtk.h>

typedef void (dieUpdate_t) (void* widget);
typedef struct
{
    dieUpdate_t* update;
    GtkWidget* widget;

} dieVmt_t;

typedef struct
{

} dieConfig_t;

typedef struct
{
    dieVmt_t vmt;
    dieConfig_t config;

    /// @brief indicates whether the die can be rolled.
    bool valid;

    /// @brief the value of the die.
    size_t value;

} die_t;

die_t* dieInit (dieConfig_t* config);

#endif // DIE_H