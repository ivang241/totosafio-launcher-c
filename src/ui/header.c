
#include <gtk/gtk.h>

#include "../../include/ui/header.h"
#include "../../include/ui/settings.h"
#include "../../include/ui/console.h"


/* =========================================
   CONFIGURACION RAM
========================================= */

static void on_settings_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    settings_show(GTK_WINDOW(user_data));
}


/* =========================================
   ABRIR CONSOLA
========================================= */

static void on_console_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    console_show(GTK_WINDOW(user_data));
}


/* =========================================
   ABRIR MENU CARPETAS
========================================= */

static void on_folder_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    GtkWidget *popover = g_object_get_data(
        G_OBJECT(button),
        "folder-popover"
    );

    if (popover != NULL)
    {
        gtk_popover_popup(GTK_POPOVER(popover));
    }
}


/* =========================================
   CERRAR DIALOGO
========================================= */

static void on_folder_dialog_response(
    GtkDialog *dialog,
    int response_id,
    gpointer user_data
)
{
    gtk_window_destroy(GTK_WINDOW(dialog));
}


/* =========================================
   SELECCIONAR CARPETA
========================================= */

static void on_folder_item_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    const char *folder = g_object_get_data(
        G_OBJECT(button),
        "folder-name"
    );

    GtkWidget *dialog = gtk_message_dialog_new(
        GTK_WINDOW(user_data),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_CLOSE,
        "Acceso a carpeta: %s",
        folder ? folder : ""
    );

    g_signal_connect(
        dialog,
        "response",
        G_CALLBACK(on_folder_dialog_response),
        NULL
    );

    gtk_window_present(GTK_WINDOW(dialog));
}


/* =========================================
   CREAR BOTON DE HERRAMIENTA
========================================= */

static GtkWidget *create_toolbar_button(
    const char *text
)
{
    GtkWidget *button = gtk_button_new_with_label(text);

    gtk_widget_add_css_class(
        button,
        "toolbar-button"
    );

    gtk_widget_set_valign(
        button,
        GTK_ALIGN_CENTER
    );

    return button;
}


/* =========================================
   CREAR ENCABEZADO
========================================= */

GtkWidget *header_create(GtkWindow *parent)
{
    GtkWidget *header;
    GtkWidget *brand_box;
    GtkWidget *brand;
    GtkWidget *accent;

    GtkWidget *spacer;
    GtkWidget *right;

    GtkWidget *server;
    GtkWidget *dot;
    GtkWidget *server_text;

    GtkWidget *toolbar;

    GtkWidget *folder_button;
    GtkWidget *popover;
    GtkWidget *folder_list;

    GtkWidget *ram_button;
    GtkWidget *console_button;


    /* -------------------------------------
       CONTENEDOR PRINCIPAL
    ------------------------------------- */

    header = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        18
    );

    gtk_widget_add_css_class(
        header,
        "launcher-header"
    );


    /* -------------------------------------
       MARCA
    ------------------------------------- */

    brand_box = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        2
    );

    brand = gtk_label_new("TOTOSAFIO 2");

    gtk_widget_add_css_class(
        brand,
        "brand-title"
    );

    gtk_widget_set_halign(
        brand,
        GTK_ALIGN_START
    );

    accent = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        0
    );

    gtk_widget_add_css_class(
        accent,
        "brand-accent"
    );

    gtk_widget_set_halign(
        accent,
        GTK_ALIGN_START
    );

    gtk_box_append(GTK_BOX(brand_box), brand);
    gtk_box_append(GTK_BOX(brand_box), accent);


    /* -------------------------------------
       ESPACIADOR
    ------------------------------------- */

    spacer = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        0
    );

    gtk_widget_set_hexpand(
        spacer,
        TRUE
    );


    /* -------------------------------------
       CONTROLES DERECHOS
    ------------------------------------- */

    right = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        9
    );

    gtk_widget_add_css_class(
        right,
        "header-controls"
    );

    gtk_widget_set_valign(
        right,
        GTK_ALIGN_CENTER
    );


    /* -------------------------------------
       TARJETA DEL SERVIDOR
    ------------------------------------- */

    server = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        8
    );

    gtk_widget_add_css_class(
        server,
        "server-card"
    );

    gtk_widget_set_valign(
        server,
        GTK_ALIGN_CENTER
    );

    dot = gtk_label_new("●");

    gtk_widget_add_css_class(
        dot,
        "status-dot"
    );

    server_text = gtk_label_new(
        "Servidor: Comprobando..."
    );

    gtk_widget_add_css_class(
        server_text,
        "server-text"
    );

    gtk_box_append(GTK_BOX(server), dot);
    gtk_box_append(GTK_BOX(server), server_text);


    /* -------------------------------------
       BARRA DE HERRAMIENTAS

       IMPORTANTE:
       NO agregar la clase GTK "toolbar".
    ------------------------------------- */

    toolbar = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        7
    );

    gtk_widget_add_css_class(
        toolbar,
        "toolbar-container"
    );

    gtk_widget_add_css_class(
        toolbar,
        "launcher-toolbar"
    );


    /* -------------------------------------
       BOTON CARPETAS
    ------------------------------------- */

    folder_button = create_toolbar_button(
        "CARPETAS"
    );

    popover = gtk_popover_new();

    gtk_widget_add_css_class(
        popover,
        "folder-popover"
    );

    gtk_widget_set_parent(
        popover,
        folder_button
    );

    g_object_set_data(
        G_OBJECT(folder_button),
        "folder-popover",
        popover
    );

    folder_list = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        3
    );

    gtk_widget_add_css_class(
        folder_list,
        "folder-list"
    );

    const char *names[] = {
        "Carpeta principal",
        "Mods",
        "Capturas (.png)",
        "Registros (.log)"
    };

    for (guint i = 0; i < G_N_ELEMENTS(names); i++)
    {
        GtkWidget *item = gtk_button_new_with_label(
            names[i]
        );

        gtk_widget_add_css_class(
            item,
            "folder-item"
        );

        g_object_set_data(
            G_OBJECT(item),
            "folder-name",
            (gpointer)names[i]
        );

        g_signal_connect(
            item,
            "clicked",
            G_CALLBACK(on_folder_item_clicked),
            parent
        );

        gtk_box_append(
            GTK_BOX(folder_list),
            item
        );
    }

    gtk_popover_set_child(
        GTK_POPOVER(popover),
        folder_list
    );

    g_signal_connect(
        folder_button,
        "clicked",
        G_CALLBACK(on_folder_clicked),
        parent
    );


    /* -------------------------------------
       BOTON RAM
    ------------------------------------- */

    ram_button = create_toolbar_button("RAM");

    g_signal_connect(
        ram_button,
        "clicked",
        G_CALLBACK(on_settings_clicked),
        parent
    );


    /* -------------------------------------
       BOTON CONSOLA
    ------------------------------------- */

    console_button = create_toolbar_button("CONSOLA");

    g_signal_connect(
        console_button,
        "clicked",
        G_CALLBACK(on_console_clicked),
        parent
    );


    /* -------------------------------------
       ENSAMBLAR BARRA
    ------------------------------------- */

    gtk_box_append(
        GTK_BOX(toolbar),
        folder_button
    );

    gtk_box_append(
        GTK_BOX(toolbar),
        ram_button
    );

    gtk_box_append(
        GTK_BOX(toolbar),
        console_button
    );


    /* -------------------------------------
       ENSAMBLAR CONTROLES
    ------------------------------------- */

    gtk_box_append(
        GTK_BOX(right),
        server
    );

    gtk_box_append(
        GTK_BOX(right),
        toolbar
    );


    /* -------------------------------------
       ENSAMBLAR ENCABEZADO
    ------------------------------------- */

    gtk_box_append(
        GTK_BOX(header),
        brand_box
    );

    gtk_box_append(
        GTK_BOX(header),
        spacer
    );

    gtk_box_append(
        GTK_BOX(header),
        right
    );

    return header;
}
