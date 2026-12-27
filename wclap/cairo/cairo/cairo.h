// The part of Cairo's interface that this editor uses, drawn with DPF's NanoVG: there is no Cairo in a web page.
// Only what the editor needs is right here, see cairo.cpp.
#pragma once

struct cairo_t;
struct cairo_surface_t;

enum cairo_status_t { CAIRO_STATUS_SUCCESS, CAIRO_STATUS_READ_ERROR };
enum cairo_format_t { CAIRO_FORMAT_ARGB32 };
typedef cairo_status_t (*cairo_read_func_t)(void *closure, unsigned char *data, unsigned int length);

/** Pixels are RGBA with premultiplied alpha, unlike Cairo's own. */
cairo_surface_t *cairo_image_surface_create_from_png_data(const char *data, unsigned length);
/** Doesn't copy: the data has to stay. */
cairo_surface_t *cairo_image_surface_create_for_data(unsigned char *data, cairo_format_t format, int width, int height, int stride);
void cairo_surface_destroy(cairo_surface_t *surface);
cairo_format_t cairo_image_surface_get_format(cairo_surface_t *surface);
unsigned char *cairo_image_surface_get_data(cairo_surface_t *surface);
int cairo_image_surface_get_width(cairo_surface_t *surface);
int cairo_image_surface_get_height(cairo_surface_t *surface);
int cairo_image_surface_get_stride(cairo_surface_t *surface);

void cairo_save(cairo_t *cr);
void cairo_restore(cairo_t *cr);
void cairo_new_path(cairo_t *cr);
void cairo_move_to(cairo_t *cr, double x, double y);
void cairo_line_to(cairo_t *cr, double x, double y);
void cairo_arc(cairo_t *cr, double x, double y, double radius, double angle1, double angle2);
void cairo_rectangle(cairo_t *cr, double x, double y, double width, double height);
void cairo_close_path(cairo_t *cr);
void cairo_set_line_width(cairo_t *cr, double width);
void cairo_set_source_rgba(cairo_t *cr, double red, double green, double blue, double alpha);
void cairo_set_source_surface(cairo_t *cr, cairo_surface_t *surface, double x, double y);
/** Only a path of one rectangle. */
void cairo_clip(cairo_t *cr);
void cairo_paint(cairo_t *cr);
void cairo_fill(cairo_t *cr);
void cairo_fill_preserve(cairo_t *cr);
void cairo_stroke(cairo_t *cr);
void cairo_stroke_preserve(cairo_t *cr);
