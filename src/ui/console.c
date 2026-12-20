#include <gtk/gtk.h>
#include "../../include/ui/console.h"

void console_show(GtkWindow *parent)
{
    GtkWidget *dialog = gtk_window_new();
    gtk_window_set_title(GTK_WINDOW(dialog), "Consola de Registros del Juego");
    gtk_window_set_transient_for(GTK_WINDOW(dialog), parent);
    gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
    gtk_window_set_default_size(GTK_WINDOW(dialog), 650, 360);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(box, "console-dialog");
    gtk_widget_set_margin_top(box, 18);
    gtk_widget_set_margin_bottom(box, 18);
    gtk_widget_set_margin_start(box, 20);
    gtk_widget_set_margin_end(box, 20);

    GtkWidget *top = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("Consola de Registros del Juego");
    gtk_widget_add_css_class(title, "dialog-title");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_widget_set_hexpand(title, TRUE);
    GtkWidget *close = gtk_button_new_with_label("Cerrar");
    gtk_widget_add_css_class(close, "dialog-primary-button");
    g_signal_connect_swapped(close, "clicked", G_CALLBACK(gtk_window_destroy), dialog);
    gtk_box_append(GTK_BOX(top), title);
    gtk_box_append(GTK_BOX(top), close);

    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_widget_add_css_class(scroll, "console-scroll");
    GtkWidget *log = gtk_label_new("[INFO] Totosafio Launcher iniciado.\n[INFO] Interfaz GTK 4 cargada.\n[INFO] Los servicios de autenticación y lanzamiento se integrarán en la siguiente etapa.");
    gtk_label_set_xalign(GTK_LABEL(log), 0.0f);
    gtk_label_set_yalign(GTK_LABEL(log), 0.0f);
    gtk_label_set_wrap(GTK_LABEL(log), TRUE);
    gtk_widget_add_css_class(log, "console-text");
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), log);

    gtk_box_append(GTK_BOX(box), top);
    gtk_box_append(GTK_BOX(box), scroll);
    gtk_window_set_child(GTK_WINDOW(dialog), box);
    gtk_window_present(GTK_WINDOW(dialog));
}
