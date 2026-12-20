
#ifndef TOTOSAFIO_USER_CARD_H
#define TOTOSAFIO_USER_CARD_H

#include <gtk/gtk.h>

GtkWidget *user_card_create(void);

void user_card_set_profile(
    GtkWidget *card,
    const char *username,
    const char *avatar_path
);

void user_card_reset_profile(GtkWidget *card);

#endif
