/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#define OBJECT_CLASS_INSTALL_PROPERTY(A, B)     g_object_class_install_property (A, B##_ID, B##_PSPEC)
#define PARAM_SPEC_INT(A)                       g_param_spec_int    (A##_NAME, A##_NICK, A##_BLURB, A##_MINIMUM, A##_MAXIMUM, A##_DEFAULT_VALUE, A##_FLAGS)
#define PARAM_SPEC_OBJECT(A)                    g_param_spec_object (A##_NAME, A##_NICK, A##_BLURB, A##_OBJECT_TYPE, A##_FLAGS)
#define TEXT(A)                                 gettext (A)
#define VIEWER_TYPE_APPLICATION                 viewer_application_get_type ()
#define VIEWER_TYPE_DOCUMENT                    viewer_document_get_type    ()

G_DECLARE_FINAL_TYPE (ViewerApplication, viewer_application, VIEWER, APPLICATION, GtkApplication);
G_DECLARE_FINAL_TYPE (ViewerDocument,    viewer_document,    VIEWER, DOCUMENT,    GtkApplicationWindow);

void          about                      (GtkWindow *parent);
void          alert                      (GtkWindow *parent, const GError *error);
GApplication *viewer_application_new     (const char *application_id);
GFile        *viewer_document_get_file   (ViewerDocument *document);
int           viewer_document_get_zoom   (ViewerDocument *document);
GtkWidget    *viewer_document_new        (GApplication *application, GFile *file);
void          viewer_document_set_file   (ViewerDocument *document, GFile *file);
void          viewer_document_set_zoom   (ViewerDocument *document, int zoom);
