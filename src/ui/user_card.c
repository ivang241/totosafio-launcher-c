
#include <gtk/gtk.h>

#include "../../include/ui/user_card.h"

/* =========================================
   INICIO DE SESION
========================================= */

static void on_login_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    GtkLabel *status = GTK_LABEL(user_data);

    gtk_label_set_text(
        status,
        "Autenticacion Microsoft pendiente."
    );
}


/* =========================================
   LANZAR MINECRAFT
========================================= */

static void on_play_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    GtkLabel *status = GTK_LABEL(user_data);

    gtk_label_set_text(
        status,
        "Sistema de lanzamiento pendiente."
    );
}


/* =========================================
   CREAR TARJETA
========================================= */

GtkWidget *user_card_create(void)
{
    GtkWidget *card;
    GtkWidget *user_info;
    GtkWidget *user_name;
    GtkWidget *user_description;

    GtkWidget *controls;
    GtkWidget *login_button;
    GtkWidget *play_button;

    GtkWidget *status_label;
    GtkWidget *container;

    container = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        8
    );

    card = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        20
    );

    gtk_widget_add_css_class(
        card,
        "user-card"
    );

    gtk_widget_set_hexpand(card, TRUE);


    /* INFORMACION */

    user_info = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        5
    );

    gtk_widget_set_hexpand(
        user_info,
        TRUE
    );

    user_name = gtk_label_new(
        "Sin cuenta"
    );

    gtk_widget_add_css_class(
        user_name,
        "user-name"
    );

    gtk_widget_set_halign(
        user_name,
        GTK_ALIGN_START
    );

    user_description = gtk_label_new(
        "Cuenta de Minecraft"
    );

    gtk_widget_add_css_class(
        user_description,
        "muted"
    );

    gtk_widget_set_halign(
        user_description,
        GTK_ALIGN_START
    );

    gtk_box_append(GTK_BOX(user_info), user_name);
    gtk_box_append(GTK_BOX(user_info), user_description);


    /* BOTONES */

    controls = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        10
    );

    login_button = gtk_button_new_with_label(
        "Iniciar sesion Microsoft"
    );

    gtk_widget_add_css_class(
        login_button,
        "action-button"
    );

    play_button = gtk_button_new_with_label(
        "JUGAR"
    );

    gtk_widget_add_css_class(
        play_button,
        "play-button"
    );


    /* ESTADO DE LA APLICACION */

    status_label = gtk_label_new(
        "Totosafio esta listo"
    );

    gtk_widget_add_css_class(
        status_label,
        "muted"
    );

    gtk_widget_set_halign(
        status_label,
        GTK_ALIGN_START
    );


    /* EVENTOS */

    g_signal_connect(
        login_button,
        "clicked",
        G_CALLBACK(on_login_clicked),
        status_label
    );

    g_signal_connect(
        play_button,
        "clicked",
        G_CALLBACK(on_play_clicked),
        status_label
    );


    gtk_box_append(GTK_BOX(controls), login_button);
    gtk_box_append(GTK_BOX(controls), play_button);

    gtk_box_append(GTK_BOX(card), user_info);
    gtk_box_append(GTK_BOX(card), controls);

    gtk_box_append(GTK_BOX(container), card);
    gtk_box_append(GTK_BOX(container), status_label);

    return container;
}
