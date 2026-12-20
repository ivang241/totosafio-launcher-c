
#include <gtk/gtk.h>

#include "../../include/ui/progress.h"


/* =========================================
   ACTUALIZAR PROGRESO
========================================= */

void progress_update(
    GtkWidget *widget,
    const char *message,
    double fraction
)
{
    GtkWidget *status_label;
    GtkWidget *percentage_label;
    GtkWidget *bar;

    char percentage_text[16];

    if (widget == NULL)
        return;

    status_label = g_object_get_data(
        G_OBJECT(widget),
        "progress-status"
    );

    percentage_label = g_object_get_data(
        G_OBJECT(widget),
        "progress-percentage"
    );

    bar = g_object_get_data(
        G_OBJECT(widget),
        "progress-bar"
    );

    fraction = CLAMP(fraction, 0.0, 1.0);

    g_snprintf(
        percentage_text,
        sizeof(percentage_text),
        "%.0f%%",
        fraction * 100.0
    );

    if (status_label != NULL)
    {
        gtk_label_set_text(
            GTK_LABEL(status_label),
            message ? message : "Procesando..."
        );
    }

    if (percentage_label != NULL)
    {
        gtk_label_set_text(
            GTK_LABEL(percentage_label),
            percentage_text
        );
    }

    if (bar != NULL)
    {
        gtk_progress_bar_set_fraction(
            GTK_PROGRESS_BAR(bar),
            fraction
        );
    }
}


/* =========================================
   MOSTRAR PROGRESO
========================================= */

void progress_show(
    GtkWidget *widget,
    const char *message,
    double fraction
)
{
    if (widget == NULL)
        return;

    progress_update(
        widget,
        message,
        fraction
    );

    gtk_widget_set_visible(
        widget,
        TRUE
    );
}


/* =========================================
   OCULTAR PROGRESO
========================================= */

void progress_hide(GtkWidget *widget)
{
    if (widget == NULL)
        return;

    gtk_widget_set_visible(
        widget,
        FALSE
    );
}


/* =========================================
   CREAR COMPONENTE
========================================= */

GtkWidget *progress_create(void)
{
    GtkWidget *container;
    GtkWidget *header;
    GtkWidget *status_label;
    GtkWidget *percentage_label;
    GtkWidget *bar;

    container = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        8
    );

    gtk_widget_add_css_class(
        container,
        "progress-container"
    );

    gtk_widget_set_hexpand(
        container,
        TRUE
    );


    /* -------------------------------------
       ENCABEZADO DEL PROGRESO
    ------------------------------------- */

    header = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        8
    );

    gtk_widget_set_hexpand(
        header,
        TRUE
    );

    status_label = gtk_label_new(
        "Preparando lanzamiento..."
    );

    gtk_widget_add_css_class(
        status_label,
        "progress-status"
    );

    gtk_widget_set_halign(
        status_label,
        GTK_ALIGN_START
    );

    gtk_widget_set_hexpand(
        status_label,
        TRUE
    );

    percentage_label = gtk_label_new("0%");

    gtk_widget_add_css_class(
        percentage_label,
        "progress-percentage"
    );

    gtk_widget_set_halign(
        percentage_label,
        GTK_ALIGN_END
    );

    gtk_box_append(
        GTK_BOX(header),
        status_label
    );

    gtk_box_append(
        GTK_BOX(header),
        percentage_label
    );


    /* -------------------------------------
       BARRA
    ------------------------------------- */

    bar = gtk_progress_bar_new();

    gtk_widget_add_css_class(
        bar,
        "launcher-progress"
    );

    gtk_widget_set_hexpand(
        bar,
        TRUE
    );

    gtk_progress_bar_set_fraction(
        GTK_PROGRESS_BAR(bar),
        0.0
    );

    gtk_progress_bar_set_show_text(
        GTK_PROGRESS_BAR(bar),
        FALSE
    );


    /* -------------------------------------
       ENSAMBLAR
    ------------------------------------- */

    gtk_box_append(
        GTK_BOX(container),
        header
    );

    gtk_box_append(
        GTK_BOX(container),
        bar
    );


    /* Guardar referencias internas */

    g_object_set_data(
        G_OBJECT(container),
        "progress-status",
        status_label
    );

    g_object_set_data(
        G_OBJECT(container),
        "progress-percentage",
        percentage_label
    );

    g_object_set_data(
        G_OBJECT(container),
        "progress-bar",
        bar
    );


    /* Oculto inicialmente */

    gtk_widget_set_visible(
        container,
        FALSE
    );

    return container;
}
