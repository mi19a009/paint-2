/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#include <glib/gi18n.h>
#include <locale.h>
#include "viewer.h"
#define APPLICATION_ID          "com.github.mi19a009.PictureViewer"

/**
	@brief メッセージ カタログへのパスを指定します。
	メッセージ カタログへのパスとして ~/bin/a.out から ~/share/locale/ を導出します。
	@param exe /proc/self/exe から得た ~/bin/a.out。
*/
static void bind (const char *exe)
{
	GPathBuf buf;
	char *dir, *domain;
	g_path_buf_init_from_path (&buf, exe);
	g_path_buf_pop (&buf);
	g_path_buf_pop (&buf);
	g_path_buf_push (&buf, "share");
	g_path_buf_push (&buf, "locale");
	dir = g_path_buf_clear_to_path (&buf);
	domain = g_path_get_basename (exe);
	bindtextdomain (domain, dir);
	bind_textdomain_codeset (domain, "UTF-8");
	textdomain (domain);
	g_free (domain);
	g_free (dir);
}

/**
	@brief メッセージ カタログへのパスを指定します。
*/
static void init (void)
{
	GError *error;
	char *exe;
	setlocale (LC_ALL, "");
	error = NULL;
	exe = g_file_read_link ("/proc/self/exe", &error);

	if (exe)
	{
		bind (exe);
		g_free (exe);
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
