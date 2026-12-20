
#include <gtk/gtk.h>

#include "../../include/ui/settings.h"

static int selected_ram = 6;

static void on_ram_changed(
    GtkDropDown *dropdown,
    GParamSpec *pspec,
    gpointer user_data
)
{
    GtkStringList *options;
    guint selected;

    options = GTK_STRING_LIST(
        gtk_drop_down_get_model(dropdown)
    );

    selected = gtk_drop_down_get_selected(dropdown);

    if (selected == GTK_INVALID_LIST_POSITION)
        return;

    selected_ram = (selected == 0) ? 4 :
                   (selected == 1) ? 6 : 8;
}

static void on_close_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    gtk_window_destroy(
        GTK_WINDOW(user_data)
    );
}

void settings_show(GtkWindow *parent)
{
    GtkWidget *window;
    GtkWidget *box;
    GtkWidget *title;
    GtkWidget *description;
    GtkWidget *dropdown;
    GtkWidget *close_button;

    GtkStringList *options;
    guint initial_index;

    window = gtk_window_new();

    gtk_window_set_title(
        GTK_WINDOW(window),
        "Configuracion de RAM"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(window),
        380,
        250
    );

    gtk_window_set_resizable(
        GTK_WINDOW(window),
        FALSE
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
        16
    );

    gtk_widget_set_margin_top(box, 25);
    gtk_widget_set_margin_bottom(box, 25);
    gtk_widget_set_margin_start(box, 25);
    gtk_widget_set_margin_end(box, 25);

    title = gtk_label_new("MEMORIA RAM");

    gtk_widget_add_css_class(
        title,
        "hero-title"
    );

    description = gtk_label_new(
        "Selecciona la memoria destinada a Minecraft."
    );

    gtk_label_set_wrap(
        GTK_LABEL(description),
        TRUE
    );

    options = gtk_string_list_new(NULL);

    gtk_string_list_append(options, "4 GB");
    gtk_string_list_append(options, "6 GB");
    gtk_string_list_append(options, "8 GB");

    initial_index = (selected_ram == 4) ? 0 :
                    (selected_ram == 6) ? 1 : 2;

    dropdown = gtk_drop_down_new(
        G_LIST_MODEL(options),
        NULL
    );

    gtk_drop_down_set_selected(
        GTK_DROP_DOWN(dropdown),
        initial_index
    );

    g_signal_connect(
        dropdown,
        "notify::selected",
        G_CALLBACK(on_ram_changed),
        NULL
    );

    close_button = gtk_button_new_with_label(
        "Guardar y cerrar"
    );

    gtk_widget_add_css_class(
        close_button,
        "play-button"
    );

    g_signal_connect(
        close_button,
        "clicked",
        G_CALLBACK(on_close_clicked),
        window
    );

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), description);
    gtk_box_append(GTK_BOX(box), dropdown);
    gtk_box_append(GTK_BOX(box), close_button);

    gtk_window_set_child(
        GTK_WINDOW(window),
        box
    );

    gtk_window_present(
        GTK_WINDOW(window)
    );
}
