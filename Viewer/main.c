/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#include <glib/gi18n.h>
#include <locale.h>
#include "viewer.h"
#define APPLICATION_CODESET     "UTF-8"
#define APPLICATION_DOMAIN      "paint"
#define APPLICATION_ID          "com.github.mi19a009.viewer"
#define APPLICATION_LOCALE      ""
#define APPLICATION_PROC        "/proc/self/exe"

/**
	@brief メッセージ カタログへのパスを指定します。
*/
static void init (void)
{
	GError *error;
	char *exe, *dir;
	setlocale (LC_ALL, APPLICATION_LOCALE);
	error = NULL;
	exe = g_file_read_link (APPLICATION_PROC, &error);

	if (exe)
	{
		dir = g_path_get_dirname (exe);
		bindtextdomain           (APPLICATION_DOMAIN, dir);
		bind_textdomain_codeset  (APPLICATION_DOMAIN, APPLICATION_CODESET);
		textdomain               (APPLICATION_DOMAIN);
		g_free                   (dir);
		g_free                   (exe);
	}
	if (error)
	{
		alert (NULL, error);
		g_error_free (error);
	}
}

/**
	@brief アプリケーションのメイン エントリ ポイントです。
*/
int main (int argc, char *argv[])
{
	GApplication *application;
	int status;
	init ();
	application = viewer_application_new (APPLICATION_ID);
	status = g_application_run (application, argc, argv);
	g_object_unref (application);
	return status;
}
