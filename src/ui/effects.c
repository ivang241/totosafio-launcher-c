#include <gtk/gtk.h>
#include <cairo.h>
#include <math.h>

#include "../../include/ui/effects.h"

#define PARTICLE_COUNT 35

typedef struct
{
    double x;
    double y;
    double radius;
    double speed;
    double alpha;
    double drift;
} Particle;

typedef struct
{
    Particle particles[PARTICLE_COUNT];
    int initialized;
} EffectsData;


/* =========================================
   INICIALIZAR PARTICULAS
========================================= */

static void particles_initialize(
    EffectsData *data,
    int width,
    int height
)
{
    for (int i = 0; i < PARTICLE_COUNT; i++)
    {
        Particle *p = &data->particles[i];

        p->x = g_random_double_range(0, MAX(width, 1));
        p->y = g_random_double_range(0, MAX(height, 1));

        p->radius = g_random_double_range(0.8, 2.0);
        p->speed = g_random_double_range(7.0, 20.0);
        p->alpha = g_random_double_range(0.15, 0.55);
        p->drift = g_random_double_range(-5.0, 5.0);
    }

    data->initialized = 1;
}


/* =========================================
   DIBUJAR FONDO
========================================= */

static void draw_background(
    cairo_t *cr,
    int width,
    int height
)
{
    cairo_pattern_t *gradient;

    /* Fondo base */

    cairo_set_source_rgb(
        cr,
        0.031,
        0.039,
        0.059
    );

    cairo_paint(cr);


    /* Gradiente ambiental central */

    gradient = cairo_pattern_create_radial(
        width * 0.50,
        height * 0.43,
        10,
        width * 0.50,
        height * 0.43,
        width * 0.48
    );

    cairo_pattern_add_color_stop_rgba(
        gradient,
        0.0,
        0.35,
        0.035,
        0.055,
        0.25
    );

    cairo_pattern_add_color_stop_rgba(
        gradient,
        0.45,
        0.22,
        0.025,
        0.04,
        0.12
    );

    cairo_pattern_add_color_stop_rgba(
        gradient,
        1.0,
        0.0,
        0.0,
        0.0,
        0.0
    );

    cairo_set_source(cr, gradient);
    cairo_paint(cr);

    cairo_pattern_destroy(gradient);


    /* Iluminacion lateral */

    gradient = cairo_pattern_create_radial(
        width * 0.95,
        height * 0.55,
        10,
        width * 0.95,
        height * 0.55,
        width * 0.55
    );

    cairo_pattern_add_color_stop_rgba(
        gradient,
        0.0,
        0.055,
        0.075,
        0.11,
        0.30
    );

    cairo_pattern_add_color_stop_rgba(
        gradient,
        1.0,
        0.0,
        0.0,
        0.0,
        0.0
    );

    cairo_set_source(cr, gradient);
    cairo_paint(cr);

    cairo_pattern_destroy(gradient);


    /* Viñeta */

    gradient = cairo_pattern_create_radial(
        width * 0.50,
        height * 0.48,
        height * 0.20,
        width * 0.50,
        height * 0.48,
        MAX(width, height) * 0.85
    );

    cairo_pattern_add_color_stop_rgba(
        gradient,
        0.0,
        0.0,
        0.0,
        0.0,
        0.0
    );

    cairo_pattern_add_color_stop_rgba(
        gradient,
        1.0,
        0.0,
        0.0,
        0.0,
        0.45
    );

    cairo_set_source(cr, gradient);
    cairo_paint(cr);

    cairo_pattern_destroy(gradient);
}


/* =========================================
   DIBUJAR PARTICULAS
========================================= */

static void draw_particles(
    cairo_t *cr,
    EffectsData *data
)
{
    for (int i = 0; i < PARTICLE_COUNT; i++)
    {
        Particle *p = &data->particles[i];

        cairo_set_source_rgba(
            cr,
            1.0,
            0.24,
            0.28,
            p->alpha
        );

        cairo_arc(
            cr,
            p->x,
            p->y,
            p->radius,
            0,
            2.0 * G_PI
        );

        cairo_fill(cr);
    }
}


/* =========================================
   CALLBACK DE DIBUJO
========================================= */

static void effects_draw(
    GtkDrawingArea *area,
    cairo_t *cr,
    int width,
    int height,
    gpointer user_data
)
{
    EffectsData *data = user_data;

    if (!data->initialized)
    {
        particles_initialize(
            data,
            width,
            height
        );
    }

    draw_background(
        cr,
        width,
        height
    );

    draw_particles(
        cr,
        data
    );
}


/* =========================================
   ANIMACION
========================================= */

static gboolean effects_tick(
    GtkWidget *widget,
    GdkFrameClock *frame_clock,
    gpointer user_data
)
{
    EffectsData *data = user_data;

    double delta = 1.0 / 60.0;

    static gint64 previous_time = 0;

    gint64 current_time =
        gdk_frame_clock_get_frame_time(frame_clock);

    if (previous_time != 0)
    {
        delta = (current_time - previous_time) / 1000000.0;
        delta = CLAMP(delta, 0.0, 0.05);
    }

    previous_time = current_time;

    int width = gtk_widget_get_width(widget);
    int height = gtk_widget_get_height(widget);

    for (int i = 0; i < PARTICLE_COUNT; i++)
    {
        Particle *p = &data->particles[i];

        p->y -= p->speed * delta;
        p->x += p->drift * delta;

        if (p->y < -5)
        {
            p->y = height + 5;
            p->x = g_random_double_range(0, MAX(width, 1));
        }

        if (p->x < 0)
            p->x = width;

        if (p->x > width)
            p->x = 0;
    }

    gtk_widget_queue_draw(widget);

    return G_SOURCE_CONTINUE;
}


/* =========================================
   LIBERAR MEMORIA
========================================= */

static void effects_data_destroy(gpointer user_data)
{
    g_free(user_data);
}


/* =========================================
   CREAR EFECTOS
========================================= */

GtkWidget *effects_create(void)
{
    GtkWidget *area;

    EffectsData *data = g_new0(
        EffectsData,
        1
    );

    area = gtk_drawing_area_new();

    gtk_widget_set_hexpand(area, TRUE);
    gtk_widget_set_vexpand(area, TRUE);

    gtk_widget_set_can_target(
        area,
        FALSE
    );

    gtk_drawing_area_set_draw_func(
        GTK_DRAWING_AREA(area),
        effects_draw,
        data,
        effects_data_destroy
    );

    gtk_widget_add_tick_callback(
        area,
        effects_tick,
        data,
        NULL
    );

    return area;
}
