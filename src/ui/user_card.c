#include <gtk/gtk.h>

#include "../../include/ui/user_card.h"


/* =========================================
   CREAR TARJETA DE USUARIO
========================================= */

GtkWidget *user_card_create(void)
{
    GtkWidget *card;
    GtkWidget *profile;

    GtkWidget *avatar_frame;
    GtkWidget *avatar;

    GtkWidget *details;
    GtkWidget *name;
    GtkWidget *badge;

    GtkWidget *controls;
    GtkWidget *login;


    /* -------------------------------------
       TARJETA PRINCIPAL
    ------------------------------------- */

    card = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        18
    );

    gtk_widget_add_css_class(
        card,
        "main-card"
    );

    gtk_widget_set_hexpand(
        card,
        TRUE
    );

    gtk_widget_set_valign(
        card,
        GTK_ALIGN_CENTER
    );


    /* -------------------------------------
       PERFIL
    ------------------------------------- */

    profile = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        14
    );

    gtk_widget_add_css_class(
        profile,
        "user-profile"
    );

    gtk_widget_set_hexpand(
        profile,
        TRUE
    );

    gtk_widget_set_valign(
        profile,
        GTK_ALIGN_CENTER
    );


    /* -------------------------------------
       AVATAR TEMPORAL
    ------------------------------------- */

    avatar_frame = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        0
    );

    gtk_widget_add_css_class(
        avatar_frame,
        "avatar-frame"
    );

    gtk_widget_set_halign(
        avatar_frame,
        GTK_ALIGN_START
    );

    gtk_widget_set_valign(
        avatar_frame,
        GTK_ALIGN_CENTER
    );

    avatar = gtk_label_new("M");

    gtk_widget_add_css_class(
        avatar,
        "avatar-placeholder"
    );

    gtk_widget_set_halign(
        avatar,
        GTK_ALIGN_CENTER
    );

    gtk_widget_set_valign(
        avatar,
        GTK_ALIGN_CENTER
    );

    gtk_box_append(
        GTK_BOX(avatar_frame),
        avatar
    );


    /* -------------------------------------
       INFORMACION DE CUENTA
    ------------------------------------- */

    details = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        4
    );

    gtk_widget_set_valign(
        details,
        GTK_ALIGN_CENTER
    );

    name = gtk_label_new(
        "Sin cuenta"
    );

    gtk_widget_add_css_class(
        name,
        "user-name"
    );

    gtk_widget_set_halign(
        name,
        GTK_ALIGN_START
    );

    badge = gtk_label_new(
        "Cuenta de Minecraft"
    );

    gtk_widget_add_css_class(
        badge,
        "user-badge"
    );

    gtk_widget_set_halign(
        badge,
        GTK_ALIGN_START
    );

    gtk_box_append(
        GTK_BOX(details),
        name
    );

    gtk_box_append(
        GTK_BOX(details),
        badge
    );


    /* -------------------------------------
       UNIR PERFIL
    ------------------------------------- */

    gtk_box_append(
        GTK_BOX(profile),
        avatar_frame
    );

    gtk_box_append(
        GTK_BOX(profile),
        details
    );


    /* -------------------------------------
       CONTROLES
    ------------------------------------- */

    controls = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        10
    );

    gtk_widget_add_css_class(
        controls,
        "user-controls"
    );

    gtk_widget_set_valign(
        controls,
        GTK_ALIGN_CENTER
    );


    /* -------------------------------------
       BOTON MICROSOFT
    ------------------------------------- */

    login = gtk_button_new_with_label(
        "Iniciar sesión Microsoft"
    );

    gtk_widget_add_css_class(
        login,
        "login-button"
    );

    gtk_widget_set_valign(
        login,
        GTK_ALIGN_CENTER
    );

    gtk_widget_set_tooltip_text(
        login,
        "Iniciar sesión con una cuenta Microsoft"
    );


    /* -------------------------------------
       ENSAMBLAR TARJETA
    ------------------------------------- */

    gtk_box_append(
        GTK_BOX(controls),
        login
    );

    gtk_box_append(
        GTK_BOX(card),
        profile
    );

    gtk_box_append(
        GTK_BOX(card),
        controls
    );

    return card;
}
