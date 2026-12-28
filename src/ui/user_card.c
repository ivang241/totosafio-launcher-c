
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

    /* Perfil */

    profile = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    gtk_widget_add_css_class(profile, "user-profile");

    gtk_widget_set_hexpand(profile, TRUE);
    gtk_widget_set_valign(profile, GTK_ALIGN_CENTER);

    /* Avatar */

    avatar_frame = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(avatar_frame, "avatar-frame");

    gtk_widget_set_size_request(avatar_frame, 66, 66);
    gtk_widget_set_hexpand(avatar_frame, FALSE);
    gtk_widget_set_vexpand(avatar_frame, FALSE);

    avatar = gtk_picture_new_for_filename("assets/steve.png");

    gtk_picture_set_content_fit(
        GTK_PICTURE(avatar),
        GTK_CONTENT_FIT_COVER
    );

    gtk_picture_set_can_shrink(GTK_PICTURE(avatar), TRUE);

    gtk_widget_set_size_request(avatar, 56, 56);
    gtk_widget_set_hexpand(avatar, TRUE);
    gtk_widget_set_vexpand(avatar, TRUE);

    gtk_widget_add_css_class(avatar, "avatar-image");

    gtk_box_append(GTK_BOX(avatar_frame), avatar);

    /* Información del usuario */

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

    
    login_content = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        8
    );

    gtk_widget_set_halign(login_content, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(login_content, GTK_ALIGN_CENTER);

    /* Icono Microsoft */

    microsoft_icon = gtk_grid_new();

    gtk_grid_set_row_spacing(GTK_GRID(microsoft_icon), 2);
    gtk_grid_set_column_spacing(GTK_GRID(microsoft_icon), 2);

    gtk_widget_set_size_request(microsoft_icon, 16, 16);
    gtk_widget_set_halign(microsoft_icon, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(microsoft_icon, GTK_ALIGN_CENTER);

    const char *windows_colors[] = {
        "ms-red",
        "ms-green",
        "ms-blue",
        "ms-yellow"
    };

    for (int i = 0; i < 4; i++)
    {
        GtkWidget *square = gtk_box_new(
            GTK_ORIENTATION_VERTICAL,
            0
        );

        gtk_widget_set_size_request(square, 7, 7);

        gtk_widget_add_css_class(square, "windows-square");
        gtk_widget_add_css_class(square, windows_colors[i]);

        gtk_grid_attach(
            GTK_GRID(microsoft_icon),
            square,
            i % 2,
            i / 2,
            1,
            1
        );
    }

    /* Texto */

    login_text = gtk_label_new("Iniciar sesión con Microsoft");

    gtk_widget_add_css_class(login_text, "login-label");
    gtk_widget_set_valign(login_text, GTK_ALIGN_CENTER);

    /* Contenido del botón */

    gtk_box_append(GTK_BOX(login_content), microsoft_icon);
    gtk_box_append(GTK_BOX(login_content), login_text);

    gtk_button_set_child(GTK_BUTTON(login), login_content);


    /* Botón JUGAR */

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

    /* Guardar referencias para futuras actualizaciones */

    g_object_set_data(G_OBJECT(card), "avatar-widget", avatar);
    g_object_set_data(G_OBJECT(card), "name-widget", name);
    g_object_set_data(G_OBJECT(card), "badge-widget", badge);
    g_object_set_data(G_OBJECT(card), "login-widget", login);
    g_object_set_data(G_OBJECT(card), "play-widget", play);

    return card;
}

/* Actualizar información del jugador */

void user_card_set_profile(
    GtkWidget *card,
    const char *username,
    const char *avatar_path
)
{
    GtkWidget *avatar;
    GtkWidget *name;
    GtkWidget *badge;
    GtkWidget *login;
    GtkWidget *play;

    g_return_if_fail(GTK_IS_WIDGET(card));

    avatar = g_object_get_data(G_OBJECT(card), "avatar-widget");
    name = g_object_get_data(G_OBJECT(card), "name-widget");
    badge = g_object_get_data(G_OBJECT(card), "badge-widget");
    login = g_object_get_data(G_OBJECT(card), "login-widget");
    play = g_object_get_data(G_OBJECT(card), "play-widget");

    if (name && username)
        gtk_label_set_text(GTK_LABEL(name), username);

    if (badge)
        gtk_label_set_text(GTK_LABEL(badge), "Cuenta de Minecraft");

    if (avatar && avatar_path)
        gtk_picture_set_filename(GTK_PICTURE(avatar), avatar_path);

    if (login)
        gtk_widget_set_visible(login, FALSE);

    if (play)
        gtk_widget_set_visible(play, TRUE);
}

/* Restaurar perfil sin sesión */

void user_card_reset_profile(GtkWidget *card)
{
    GtkWidget *avatar;
    GtkWidget *name;
    GtkWidget *badge;
    GtkWidget *login;
    GtkWidget *play;

    g_return_if_fail(GTK_IS_WIDGET(card));

    avatar = g_object_get_data(G_OBJECT(card), "avatar-widget");
    name = g_object_get_data(G_OBJECT(card), "name-widget");
    badge = g_object_get_data(G_OBJECT(card), "badge-widget");
    login = g_object_get_data(G_OBJECT(card), "login-widget");
    play = g_object_get_data(G_OBJECT(card), "play-widget");

    if (avatar)
        gtk_picture_set_filename(
            GTK_PICTURE(avatar),
            "assets/steve.png"
        );

    if (name)
        gtk_label_set_text(GTK_LABEL(name), "Sin cuenta");

    if (badge)
        gtk_label_set_text(
            GTK_LABEL(badge),
            "Cuenta de Minecraft"
        );

    if (login)
        gtk_widget_set_visible(login, TRUE);

    if (play)
        gtk_widget_set_visible(play, FALSE);
}
