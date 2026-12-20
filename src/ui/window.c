#include <gtk/gtk.h>
#include <math.h>

#include "../../include/ui/window.h"
#include "../../include/ui/header.h"
#include "../../include/ui/user_card.h"
#include "../../include/ui/effects.h"
#include "../../include/ui/progress.h"

static gboolean animate_logo(
    GtkWidget *widget,
    GdkFrameClock *frame_clock,
    gpointer user_data
);

static void load_styles(void)
{
    GtkCssProvider *provider = gtk_css_provider_new();

    gtk_css_provider_load_from_path(
        provider,
        "assets/style.css"
    );

    GdkDisplay *display = gdk_display_get_default();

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

void window_activate(GtkApplication *app, gpointer user_data)
{
    GtkWidget *window;
    GtkWidget *overlay;
    GtkWidget *effects;
    GtkWidget *root;

    GtkWidget *header;
    GtkWidget *center;
    GtkWidget *logo;
    GtkWidget *title;
    GtkWidget *subtitle;

    GtkWidget *bottom;
    GtkWidget *user_card;
    GtkWidget *progress;
    GtkWidget *footer;
    GtkWidget *status;
    GtkWidget *version;

    load_styles();

    

    /* Ventana */

    window = gtk_application_window_new(app);

    gtk_window_set_title(
        GTK_WINDOW(window),
        "Totosafio 2 Launcher"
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

    /* Fondo animado */

    overlay = gtk_overlay_new();

    gtk_widget_set_hexpand(overlay, TRUE);
    gtk_widget_set_vexpand(overlay, TRUE);

    gtk_window_set_child(
        GTK_WINDOW(window),
        overlay
    );

    effects = effects_create();

    gtk_widget_set_hexpand(effects, TRUE);
    gtk_widget_set_vexpand(effects, TRUE);

    gtk_overlay_set_child(
        GTK_OVERLAY(overlay),
        effects
    );

    /* Contenedor principal */

    root = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        0
    );

    gtk_widget_add_css_class(root, "app-root");


    gtk_widget_set_hexpand(root, TRUE);
    gtk_widget_set_vexpand(root, TRUE);

    gtk_widget_set_margin_top(root, 25);
    gtk_widget_set_margin_bottom(root, 22);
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

    /* Cabecera */

    header = header_create(GTK_WINDOW(window));

    gtk_box_append(
        GTK_BOX(root),
        header
    );

    /* Sección central */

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

    /* Logo */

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
        330,
        270
    );

    gtk_widget_set_halign(
        logo,
        GTK_ALIGN_CENTER
    );

    gtk_widget_add_css_class(
        logo,
        "hero-logo"
    );

    gtk_widget_add_tick_callback(
        logo,
        animate_logo,
        NULL,
        NULL
    );

    /* Título */

    title = gtk_label_new("Totosafio 2");

    gtk_widget_add_css_class(
        title,
        "hero-title"
    );

    subtitle = gtk_label_new("Launcher Oficial");

    gtk_widget_add_css_class(
        subtitle,
        "hero-subtitle"
    );

    gtk_box_append(GTK_BOX(center), logo);
    gtk_box_append(GTK_BOX(center), title);
    gtk_box_append(GTK_BOX(center), subtitle);

    gtk_box_append(
        GTK_BOX(root),
        center
    );

    /* Zona inferior */

    bottom = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        11
    );

    gtk_widget_add_css_class(
        bottom,
        "bottom-section"
    );

    user_card = user_card_create();

    gtk_box_append(
        GTK_BOX(bottom),
        user_card
    );

    progress = progress_create();

    gtk_box_append(
        GTK_BOX(bottom),
        progress
    );

    /* Pie de página */

    footer = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        0
    );

    gtk_widget_set_margin_top(
        footer,
        7
    );

    status = gtk_label_new(
        "Totosafio está listo"
    );

    gtk_widget_add_css_class(
        status,
        "status-message"
    );

    gtk_widget_set_halign(
        status,
        GTK_ALIGN_START
    );

    version = gtk_label_new("v3.0.1");

    gtk_widget_add_css_class(
        version,
        "version-label"
    );

    gtk_widget_set_halign(
        version,
        GTK_ALIGN_END
    );

    GtkWidget *footer_spacer = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL,
        0
    );

    gtk_widget_set_hexpand(
        footer_spacer,
        TRUE
    );

    gtk_box_append(GTK_BOX(footer), status);
    gtk_box_append(GTK_BOX(footer), footer_spacer);
    gtk_box_append(GTK_BOX(footer), version);

    gtk_box_append(
        GTK_BOX(bottom),
        footer
    );

    gtk_box_append(
        GTK_BOX(root),
        bottom
    );

    gtk_window_present(GTK_WINDOW(window));
}


/* ---------- ANIMACIÓN DEL LOGO ---------- */


static gint64 logo_animation_start = 0;

static gboolean animate_logo(
    GtkWidget *widget,
    GdkFrameClock *frame_clock,
    gpointer user_data
)
{
    gint64 now = gdk_frame_clock_get_frame_time(frame_clock);

    if (logo_animation_start == 0)
        logo_animation_start = now;

    double elapsed = (now - logo_animation_start) / 1000000.0;
    double phase = fmod(elapsed, 7.0) / 7.0;

    double opacity;
    double glow_strength;

    if (phase < 0.20)
    {
        opacity = 0.16;
        glow_strength = 0.0;
    }
    else if (phase < 0.45)
    {
        double t = (phase - 0.20) / 0.25;
        t = t * t * (3.0 - 2.0 * t);

        opacity = 0.16 + 0.16 * t;
        glow_strength = t;
    }
    else if (phase < 0.70)
    {
        opacity = 0.32;
        glow_strength = 1.0;
    }
    else
    {
        double t = (phase - 0.70) / 0.30;
        t = t * t * (3.0 - 2.0 * t);

        opacity = 0.32 - 0.16 * t;
        glow_strength = 1.0 - t;
    }

    gtk_widget_set_opacity(widget, opacity);

    if (glow_strength > 0.5)
    {
        if (!gtk_widget_has_css_class(widget, "logo-glow"))
            gtk_widget_add_css_class(widget, "logo-glow");
    }
    else
    {
        if (gtk_widget_has_css_class(widget, "logo-glow"))
            gtk_widget_remove_css_class(widget, "logo-glow");
    }

    return G_SOURCE_CONTINUE;
}
