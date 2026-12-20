
#include <gtk/gtk.h>

#include "../../include/ui/window.h"
#include "../../include/ui/header.h"
#include "../../include/ui/user_card.h"
#include "../../include/ui/effects.h"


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
   CONSTRUIR VENTANA
========================================= */

void window_activate(
    GtkApplication *app,
    gpointer user_data
)
{
    GtkWidget *window;
    GtkWidget *overlay;

    GtkWidget *effects;
    GtkWidget *root;

    GtkWidget *header;
    GtkWidget *center;

    GtkWidget *logo_frame;
    GtkWidget *logo;

    GtkWidget *title;
    GtkWidget *subtitle;

    GtkWidget *bottom;
    GtkWidget *user_card;
    GtkWidget *status;


    /* -------------------------------------
       VENTANA
    ------------------------------------- */

    load_styles();

    window = gtk_application_window_new(app);

    gtk_window_set_title(
        GTK_WINDOW(window),
        "Totosafio 2"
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


    /* -------------------------------------
       OVERLAY PRINCIPAL
    ------------------------------------- */

    overlay = gtk_overlay_new();

    gtk_widget_set_hexpand(overlay, TRUE);
    gtk_widget_set_vexpand(overlay, TRUE);

    gtk_window_set_child(
        GTK_WINDOW(window),
        overlay
    );


    /* -------------------------------------
       FONDO ANIMADO
    ------------------------------------- */

    effects = effects_create();

    gtk_overlay_set_child(
        GTK_OVERLAY(overlay),
        effects
    );


    /* -------------------------------------
       CONTENEDOR DE INTERFAZ
    ------------------------------------- */

    root = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        0
    );

    gtk_widget_add_css_class(
        root,
        "app-root"
    );

    gtk_widget_set_hexpand(root, TRUE);
    gtk_widget_set_vexpand(root, TRUE);

    gtk_widget_set_margin_top(root, 26);
    gtk_widget_set_margin_bottom(root, 24);
    gtk_widget_set_margin_start(root, 38);
    gtk_widget_set_margin_end(root, 38);

    gtk_overlay_add_overlay(
        GTK_OVERLAY(overlay),
        root
    );

    gtk_overlay_set_measure_overlay(
        GTK_OVERLAY(overlay),
        root,
        FALSE
    );


    /* -------------------------------------
       ENCABEZADO
    ------------------------------------- */

    header = header_create(
        GTK_WINDOW(window)
    );

    gtk_box_append(
        GTK_BOX(root),
        header
    );


    /* -------------------------------------
       ZONA CENTRAL
    ------------------------------------- */

    center = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        7
    );

    gtk_widget_add_css_class(
        center,
        "hero-section"
    );

    gtk_widget_set_hexpand(center, TRUE);
    gtk_widget_set_vexpand(center, TRUE);

    gtk_widget_set_halign(
        center,
        GTK_ALIGN_CENTER
    );

    gtk_widget_set_valign(
        center,
        GTK_ALIGN_CENTER
    );


    /* -------------------------------------
       MARCO DEL LOGO
    ------------------------------------- */

    logo_frame = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        0
    );

    gtk_widget_add_css_class(
        logo_frame,
        "logo-frame"
    );

    gtk_widget_set_size_request(
        logo_frame,
        330,
        270
    );

    gtk_widget_set_halign(
        logo_frame,
        GTK_ALIGN_CENTER
    );

    gtk_widget_set_valign(
        logo_frame,
        GTK_ALIGN_CENTER
    );


    /* LOGO */

    logo = gtk_picture_new_for_filename(
        "assets/logoTotosafio2.png"
    );

    gtk_picture_set_content_fit(
        GTK_PICTURE(logo),
        GTK_CONTENT_FIT_CONTAIN
    );

    gtk_picture_set_can_shrink(
        GTK_PICTURE(logo),
        TRUE
    );

    gtk_widget_set_size_request(
        logo,
        310,
        245
    );

    gtk_widget_add_css_class(
        logo,
        "hero-logo"
    );

    gtk_box_append(
        GTK_BOX(logo_frame),
        logo
    );


    /* -------------------------------------
       TITULO Y SUBTITULO
    ------------------------------------- */

    title = gtk_label_new(
        "TOTOSAFIO 2"
    );

    gtk_widget_add_css_class(
        title,
        "hero-title"
    );

    subtitle = gtk_label_new(
        "LAUNCHER OFICIAL"
    );

    gtk_widget_add_css_class(
        subtitle,
        "hero-subtitle"
    );

    gtk_box_append(
        GTK_BOX(center),
        logo_frame
    );

    gtk_box_append(
        GTK_BOX(center),
        title
    );

    gtk_box_append(
        GTK_BOX(center),
        subtitle
    );

    gtk_box_append(
        GTK_BOX(root),
        center
    );


    /* -------------------------------------
       ZONA INFERIOR
    ------------------------------------- */

    bottom = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        11
    );

    gtk_widget_add_css_class(
        bottom,
        "bottom-section"
    );


    /* TARJETA DE USUARIO */

    user_card = user_card_create();

    gtk_box_append(
        GTK_BOX(bottom),
        user_card
    );


    /* ESTADO */

    status = gtk_label_new(
        "Totosafio esta listo"
    );

    gtk_widget_add_css_class(
        status,
        "status-message"
    );

    gtk_widget_set_halign(
        status,
        GTK_ALIGN_START
    );

    gtk_box_append(
        GTK_BOX(bottom),
        status
    );

    gtk_box_append(
        GTK_BOX(root),
        bottom
    );


    /* -------------------------------------
       MOSTRAR
    ------------------------------------- */

    gtk_window_present(
        GTK_WINDOW(window)
    );
}
