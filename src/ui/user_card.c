
#include <gtk/gtk.h>

#include "../../include/ui/user_card.h"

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
    GtkWidget *login_content;
    GtkWidget *microsoft_icon;
    GtkWidget *login_text;
    GtkWidget *play;

    /* Tarjeta principal */

    card = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
    gtk_widget_add_css_class(card, "main-card");

    gtk_widget_set_hexpand(card, TRUE);
    gtk_widget_set_valign(card, GTK_ALIGN_CENTER);

    /* Perfil */

    profile = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    gtk_widget_add_css_class(profile, "user-profile");

    gtk_widget_set_hexpand(profile, TRUE);
    gtk_widget_set_valign(profile, GTK_ALIGN_CENTER);

    
    /* Avatar provisional */

    avatar_frame = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(avatar_frame, "avatar-frame");

    gtk_widget_set_size_request(avatar_frame, 66, 66);
    gtk_widget_set_hexpand(avatar_frame, FALSE);
    gtk_widget_set_vexpand(avatar_frame, FALSE);
    gtk_widget_set_halign(avatar_frame, GTK_ALIGN_START);
    gtk_widget_set_valign(avatar_frame, GTK_ALIGN_CENTER);

    avatar = gtk_label_new("M");
    gtk_widget_add_css_class(avatar, "avatar-placeholder");

    gtk_widget_set_size_request(avatar, 56, 56);
    gtk_widget_set_hexpand(avatar, FALSE);
    gtk_widget_set_vexpand(avatar, FALSE);
    gtk_widget_set_halign(avatar, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(avatar, GTK_ALIGN_CENTER);

    gtk_box_append(GTK_BOX(avatar_frame), avatar);

    /* Información de usuario */

    details = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_hexpand(details, FALSE);
    gtk_widget_set_valign(details, GTK_ALIGN_CENTER);

    name = gtk_label_new("Sin cuenta");
    gtk_widget_add_css_class(name, "user-name");
    gtk_widget_set_halign(name, GTK_ALIGN_START);

    badge = gtk_label_new("Cuenta de Minecraft");
    gtk_widget_add_css_class(badge, "user-badge");
    gtk_widget_set_halign(badge, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(details), name);
    gtk_box_append(GTK_BOX(details), badge);

    gtk_box_append(GTK_BOX(profile), avatar_frame);
    gtk_box_append(GTK_BOX(profile), details);


    /* Controles */

    controls = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_add_css_class(controls, "user-controls");
    gtk_widget_set_valign(controls, GTK_ALIGN_CENTER);

    /* Inicio de sesión Microsoft */

    login = gtk_button_new();

    gtk_widget_add_css_class(login, "login-button");
    gtk_widget_set_size_request(login, 250, 44);

    login_content = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 9);
    gtk_widget_set_halign(login_content, GTK_ALIGN_CENTER);

    microsoft_icon = gtk_label_new("⊞");
    gtk_widget_add_css_class(microsoft_icon, "microsoft-icon");

    login_text = gtk_label_new("Iniciar sesión con Microsoft");
    gtk_widget_add_css_class(login_text, "login-label");

    gtk_box_append(GTK_BOX(login_content), microsoft_icon);
    gtk_box_append(GTK_BOX(login_content), login_text);

    gtk_button_set_child(GTK_BUTTON(login), login_content);

    /* Botón JUGAR: deshabilitado hasta implementar autenticación */

    play = gtk_button_new_with_label("JUGAR");
    gtk_widget_add_css_class(play, "play-button");
    gtk_widget_set_sensitive(play, FALSE);
    gtk_widget_set_visible(play, FALSE);

    gtk_widget_set_tooltip_text(
        play,
        "Inicia sesión para habilitar el lanzamiento"
    );

    gtk_box_append(GTK_BOX(controls), login);
    gtk_box_append(GTK_BOX(controls), play);

    gtk_box_append(GTK_BOX(card), profile);
    gtk_box_append(GTK_BOX(card), controls);

    return card;
}
