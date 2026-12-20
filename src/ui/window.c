
#include <gtk/gtk.h>

#include "../../include/ui/window.h"
#include "../../include/ui/header.h"
#include "../../include/ui/user_card.h"

/* =========================================
   CARGAR ESTILOS
========================================= */

static void load_styles(void)
{
    GtkCssProvider *provider;
    GdkDisplay *display;

    provider = gtk_css_provider_new();

    gtk_css_provider_load_from_path(
        provider,
        "assets/style.css"
    );

    display = gdk_display_get_default();

    if (display != NULL)
    {
        gtk_style_context_add_provider_for_display(
            display,
            GTK_STYLE_PROVIDER(provider),
            GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
        );
    }

    g_object_unref(provider);
}


/* =========================================
   ACTIVAR VENTANA
========================================= */

void window_activate(
    GtkApplication *app,
    gpointer user_data
)
{
    GtkWidget *window;
    GtkWidget *main_box;
    GtkWidget *header;
    GtkWidget *hero;
    GtkWidget *logo;
    GtkWidget *hero_title;
    GtkWidget *hero_subtitle;
    GtkWidget *user_card;
    GtkWidget *status_label;

    /* VENTANA */

    window = gtk_application_window_new(app);

    gtk_window_set_title(
        GTK_WINDOW(window),
        "Totosafio"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(window),
        1100,
        700
    );

    gtk_window_set_resizable(
        GTK_WINDOW(window),
        TRUE
    );

    load_styles();


    /* CONTENEDOR PRINCIPAL */

    main_box = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        20
    );

    gtk_widget_add_css_class(
        main_box,
        "main-container"
    );

    gtk_window_set_child(
        GTK_WINDOW(window),
        main_box
    );


    /* ENCABEZADO */

    header = header_create(
        GTK_WINDOW(window)
    );

    gtk_box_append(
        GTK_BOX(main_box),
        header
    );


    /* ZONA CENTRAL */

    hero = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        12
    );

    gtk_widget_set_hexpand(hero, TRUE);
    gtk_widget_set_vexpand(hero, TRUE);

    gtk_widget_set_halign(
        hero,
        GTK_ALIGN_CENTER
    );

    gtk_widget_set_valign(
        hero,
        GTK_ALIGN_CENTER
    );


    /* LOGO */

    logo = gtk_picture_new_for_filename(
        "assets/logoTotosafio2.png"
    );

    gtk_widget_set_size_request(
        logo,
        330,
        330
    );

    gtk_picture_set_can_shrink(
        GTK_PICTURE(logo),
        TRUE
    );

    gtk_widget_set_halign(
        logo,
        GTK_ALIGN_CENTER
    );


    /* TITULO */

    hero_title = gtk_label_new(
        "TOTOSAFIO"
    );

    gtk_widget_add_css_class(
        hero_title,
        "hero-title"
    );


    /* SUBTITULO */

    hero_subtitle = gtk_label_new(
        "LAUNCHER OFICIAL"
    );

    gtk_widget_add_css_class(
        hero_subtitle,
        "hero-subtitle"
    );


    gtk_box_append(GTK_BOX(hero), logo);
    gtk_box_append(GTK_BOX(hero), hero_title);
    gtk_box_append(GTK_BOX(hero), hero_subtitle);

    gtk_box_append(
        GTK_BOX(main_box),
        hero
    );


    /* TARJETA DE USUARIO */

    user_card = user_card_create();

    gtk_box_append(
        GTK_BOX(main_box),
        user_card
    );


    /* ESTADO */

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

    gtk_box_append(
        GTK_BOX(main_box),
        status_label
    );


    /* MOSTRAR */

    gtk_window_present(
        GTK_WINDOW(window)
    );
}
