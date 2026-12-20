
#include <gtk/gtk.h>

#include "../../include/ui/console.h"

void console_show(GtkWindow *parent)
{
    GtkWidget *window;
    GtkWidget *box;
    GtkWidget *title;
    GtkWidget *scroll;
    GtkWidget *text_view;
    GtkTextBuffer *buffer;

    window = gtk_window_new();

    gtk_window_set_title(
        GTK_WINDOW(window),
        "Consola de Totosafio"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(window),
        650,
        400
    );

    gtk_window_set_transient_for(
        GTK_WINDOW(window),
        parent
    );

    gtk_window_set_modal(
        GTK_WINDOW(window),
        TRUE
    );

    box = gtk_box_new(
        GTK_ORIENTATION_VERTICAL,
        12
    );

    gtk_widget_set_margin_top(box, 18);
    gtk_widget_set_margin_bottom(box, 18);
    gtk_widget_set_margin_start(box, 18);
    gtk_widget_set_margin_end(box, 18);

    title = gtk_label_new("REGISTROS DEL LAUNCHER");

    gtk_widget_add_css_class(
        title,
        "hero-title"
    );

    gtk_widget_set_halign(
        title,
        GTK_ALIGN_START
    );

    scroll = gtk_scrolled_window_new();

    gtk_widget_set_vexpand(
        scroll,
        TRUE
    );

    text_view = gtk_text_view_new();

    gtk_text_view_set_editable(
        GTK_TEXT_VIEW(text_view),
        FALSE
    );

    gtk_text_view_set_cursor_visible(
        GTK_TEXT_VIEW(text_view),
        FALSE
    );

    gtk_text_view_set_monospace(
        GTK_TEXT_VIEW(text_view),
        TRUE
    );

    buffer = gtk_text_view_get_buffer(
        GTK_TEXT_VIEW(text_view)
    );

    gtk_text_buffer_set_text(
        buffer,
        "[INFO] Totosafio Launcher iniciado.\n"
        "[INFO] Consola preparada.\n"
        "[INFO] Los servicios del launcher estan pendientes de integracion.\n",
        -1
    );

    gtk_scrolled_window_set_child(
        GTK_SCROLLED_WINDOW(scroll),
        text_view
    );

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), scroll);

    gtk_window_set_child(
        GTK_WINDOW(window),
        box
    );

    gtk_window_present(
        GTK_WINDOW(window)
    );
}
