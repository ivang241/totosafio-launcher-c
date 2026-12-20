#include <gtk/gtk.h>
#include "../../include/ui/settings.h"

void settings_show(GtkWindow *parent)
{
    GtkWidget *dialog = gtk_window_new();
    gtk_window_set_title(GTK_WINDOW(dialog), "Configuración del Launcher");
    gtk_window_set_transient_for(GTK_WINDOW(dialog), parent);
    gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
    gtk_window_set_resizable(GTK_WINDOW(dialog), FALSE);
    gtk_window_set_default_size(GTK_WINDOW(dialog), 430, 220);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_add_css_class(box, "dialog-card");
    gtk_widget_set_margin_top(box, 22);
    gtk_widget_set_margin_bottom(box, 22);
    gtk_widget_set_margin_start(box, 24);
    gtk_widget_set_margin_end(box, 24);

    GtkWidget *title = gtk_label_new("Configuración del Launcher");
    gtk_widget_add_css_class(title, "dialog-title");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    GtkWidget *label = gtk_label_new("Memoria RAM asignada");
    gtk_widget_set_halign(label, GTK_ALIGN_START);
    gtk_widget_add_css_class(label, "dialog-label");

    const char *ram_options[] = {"4 GB (Gama baja)", "6 GB (Recomendado)", "8 GB (Gama alta)", NULL};
    GtkWidget *ram = gtk_drop_down_new_from_strings(ram_options);
    gtk_drop_down_set_selected(GTK_DROP_DOWN(ram), 1);
    gtk_widget_add_css_class(ram, "ram-dropdown");

    GtkWidget *close = gtk_button_new_with_label("Guardar y cerrar");
    gtk_widget_add_css_class(close, "dialog-primary-button");
    g_signal_connect_swapped(close, "clicked", G_CALLBACK(gtk_window_destroy), dialog);

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), label);
    gtk_box_append(GTK_BOX(box), ram);
    gtk_box_append(GTK_BOX(box), close);
    gtk_window_set_child(GTK_WINDOW(dialog), box);
    gtk_window_present(GTK_WINDOW(dialog));
}
