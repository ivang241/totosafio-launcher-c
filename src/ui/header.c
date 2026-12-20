
#include <gtk/gtk.h>

#include "../../include/ui/header.h"
#include "../../include/ui/settings.h"
#include "../../include/ui/console.h"

/* =========================================
   CARPETAS
========================================= */

static void on_folders_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    GtkWindow *parent = GTK_WINDOW(user_data);

    GtkWidget *dialog;
    GtkWidget *label;
    GtkWidget *content;

    dialog = gtk_window_new();

    gtk_window_set_title(
        GTK_WINDOW(dialog),
        "Carpetas de Totosafio"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(dialog),
        350,
        180
    );

    gtk_window_set_transient_for(
        GTK_WINDOW(dialog),
        parent
    );

    gtk_window_set_modal(
        GTK_WINDOW(dialog),
        TRUE
    );

    content = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        12
    );

    gtk_widget_set_margin_top(content, 20);
    gtk_widget_set_margin_bottom(content, 20);
    gtk_widget_set_margin_start(content, 20);
    gtk_widget_set_margin_end(content, 20);

    label = gtk_label_new(
        "Gestion de carpetas pendiente de integracion."
    );

    gtk_label_set_wrap(
        GTK_LABEL(label),
        TRUE
    );

    gtk_box_append(
        GTK_BOX(content),
        label
    );

    gtk_window_set_child(
        GTK_WINDOW(dialog),
        content
    );

    gtk_window_present(
        GTK_WINDOW(dialog)
    );
}


/* =========================================
   CONFIGURACION RAM
========================================= */

static void on_ram_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    settings_show(GTK_WINDOW(user_data));
}


/* =========================================
   CONSOLA
========================================= */

static void on_console_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    console_show(GTK_WINDOW(user_data));
}


/* =========================================
   CREAR ENCABEZADO
========================================= */

GtkWidget *header_create(GtkWindow *parent)
{
    GtkWidget *header;
    GtkWidget *brand;
    GtkWidget *server;
    GtkWidget *spacer;
    GtkWidget *toolbar;

    GtkWidget *folders_button;
    GtkWidget *ram_button;
    GtkWidget *console_button;

    header = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        15
    );

    brand = gtk_label_new("TOTOSAFIO");

    gtk_widget_add_css_class(
        brand,
        "brand-title"
    );

    server = gtk_label_new(
        "● Servidor: Comprobando..."
    );

    gtk_widget_add_css_class(
        server,
        "server-status"
    );

    spacer = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        0
    );

    gtk_widget_set_hexpand(
        spacer,
        TRUE
    );


    /* BARRA DE HERRAMIENTAS */

    toolbar = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        8
    );

    folders_button = gtk_button_new_with_label(
        "CARPETAS"
    );

    ram_button = gtk_button_new_with_label(
        "RAM"
    );

    console_button = gtk_button_new_with_label(
        "CONSOLA"
    );

    gtk_widget_add_css_class(
        folders_button,
        "toolbar-button"
    );

    gtk_widget_add_css_class(
        ram_button,
        "toolbar-button"
    );

    gtk_widget_add_css_class(
        console_button,
        "toolbar-button"
    );


    /* EVENTOS */

    g_signal_connect(
        folders_button,
        "clicked",
        G_CALLBACK(on_folders_clicked),
        parent
    );

    g_signal_connect(
        ram_button,
        "clicked",
        G_CALLBACK(on_ram_clicked),
        parent
    );

    g_signal_connect(
        console_button,
        "clicked",
        G_CALLBACK(on_console_clicked),
        parent
    );


    gtk_box_append(GTK_BOX(toolbar), folders_button);
    gtk_box_append(GTK_BOX(toolbar), ram_button);
    gtk_box_append(GTK_BOX(toolbar), console_button);


    /* CONSTRUIR HEADER */

    gtk_box_append(GTK_BOX(header), brand);
    gtk_box_append(GTK_BOX(header), spacer);
    gtk_box_append(GTK_BOX(header), server);
    gtk_box_append(GTK_BOX(header), toolbar);

    return header;
}
