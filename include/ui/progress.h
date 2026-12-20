
#ifndef TOTOSAFIO_PROGRESS_H
#define TOTOSAFIO_PROGRESS_H

#include <gtk/gtk.h>

GtkWidget *progress_create(void);

void progress_show(
    GtkWidget *widget,
    const char *message,
    double fraction
);

void progress_hide(GtkWidget *widget);

void progress_update(
    GtkWidget *widget,
    const char *message,
    double fraction
);

#endif
