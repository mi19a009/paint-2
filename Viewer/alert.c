/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#define DIALOG_FLAGS            (GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT)

/*
指定したエラーを説明する文字列を表示します。
*/
void alert (GtkWindow *parent, const GError *error)
{
	if (error)
	{
		if (parent)
		{
			GtkWidget *dialog;
			dialog = gtk_message_dialog_new (parent, DIALOG_FLAGS, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK, "%s", error->message);
			gtk_dialog_run (GTK_DIALOG (dialog));
			gtk_widget_destroy (dialog);
		}
		else
		{
			g_log (G_LOG_DOMAIN, G_LOG_LEVEL_ERROR, "%s", error->message);
		}
	}
}
