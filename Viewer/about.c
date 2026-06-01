/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#include <glib/gi18n.h>
#include "viewer.h"
#define DIALOG_COPYRIGHT        "Copyright © 2026 Taichi Murakami. All rights reserved."
#define DIALOG_LICENSE_TYPE     GTK_LICENSE_MIT_X11
#define DIALOG_LOGO_ICON_NAME   "application-x-executable"
#define DIALOG_PROGRAM_NAME     TEXT ("Picture Viewer")
#define DIALOG_WEBSITE          "https://github.com/mi19a009/paint-2"

static const char *DIALOG_AUTHORS [] = { "Taichi Murakami", NULL };

/*
バージョン情報ダイアログ ボックスを表示します。
*/
void about (GtkWindow *parent)
{
	GtkWidget *dialog;
	dialog = gtk_about_dialog_new       ();
	gtk_window_set_transient_for        (GTK_WINDOW (dialog), parent);
	gtk_about_dialog_set_authors        (GTK_ABOUT_DIALOG (dialog), DIALOG_AUTHORS);
	gtk_about_dialog_set_copyright      (GTK_ABOUT_DIALOG (dialog), DIALOG_COPYRIGHT);
	gtk_about_dialog_set_license_type   (GTK_ABOUT_DIALOG (dialog), DIALOG_LICENSE_TYPE);
	gtk_about_dialog_set_logo_icon_name (GTK_ABOUT_DIALOG (dialog), DIALOG_LOGO_ICON_NAME);
	gtk_about_dialog_set_program_name   (GTK_ABOUT_DIALOG (dialog), DIALOG_PROGRAM_NAME);
	gtk_about_dialog_set_website        (GTK_ABOUT_DIALOG (dialog), DIALOG_WEBSITE);
	gtk_dialog_run                      (GTK_DIALOG (dialog));
	gtk_widget_destroy                  (dialog);
}
