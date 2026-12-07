/* Stand-in for a third-party C library with an explicit-state interface and a global table
   (the shape of the lower-level interface of a library such as WIGXJPF). For the self-test only. */
#ifndef XLIB_H
#define XLIB_H
#ifdef __cplusplus
extern "C" {
#endif
typedef struct xlib_temp xlib_temp;
void xlib_table_init(void);        /* not idempotent: a second call leaks the first table */
void xlib_table_free(void);
xlib_temp* xlib_temp_alloc(void);  /* the caller owns the result */
void xlib_temp_free(xlib_temp* t);
double xlib_compute(xlib_temp* t, double x); /* NaN if the table is missing */
long xlib_live(void);              /* temps and tables that exist */
#ifdef __cplusplus
}
#endif
#endif
