/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#include "viewer.h"
#define DEFINE_ACCELS(NAME, ...) static const char *NAME [] = { __VA_ARGS__ }

/* Viewer Application クラスのインスタンス */
struct _ViewerApplication
{
	GtkApplication parent_instance;
};

/* キーボード ショートカット */
struct _ViewerApplicationAccelEntry
{
	const char *detailed_action_name;
	const char *const *accels;
};

typedef struct _ViewerApplicationAccelEntry AccelEntry;
static void accelerate                    (GtkApplication *application);
static void activate                      (GApplication *application);
static void activate_new                  (GSimpleAction *action, GVariant *parameter, void *application);
static void open                          (GApplication *application, GFile **files, int n_files, const char *hint);
static void startup                       (GApplication *application);
static void viewer_application_class_init (ViewerApplicationClass *application);
static void viewer_application_init       (ViewerApplication *application);

/* Viewer Application クラス */
G_DEFINE_FINAL_TYPE (ViewerApplication, viewer_application, GTK_TYPE_APPLICATION);
DEFINE_ACCELS (ACCELS_FULLSCREEN,   "F11", NULL);
DEFINE_ACCELS (ACCELS_NEW,          "<Ctrl>n", NULL);
DEFINE_ACCELS (ACCELS_OPEN,         "<Ctrl>o", NULL);
DEFINE_ACCELS (ACCELS_PRINT,        "<Ctrl>p", NULL);
DEFINE_ACCELS (ACCELS_QUIT,         "<Ctrl>q", NULL);
DEFINE_ACCELS (ACCELS_RESTORE_ZOOM, "<Ctrl>0", NULL);
DEFINE_ACCELS (ACCELS_SHORTCUTS,    "<Ctrl>F1", "<Ctrl>question", "<Ctrl>slash", NULL);
DEFINE_ACCELS (ACCELS_UNFULLSCREEN, "Escape", NULL);
DEFINE_ACCELS (ACCELS_ZOOM_IN,      "<Ctrl>plus", "<Ctrl>semicolon", NULL);
DEFINE_ACCELS (ACCELS_ZOOM_OUT,     "<Ctrl>minus", NULL);

/* キーボード ショートカット */
static const AccelEntry ACCEL_ENTRIES [] =
{
	{ "app.new",               ACCELS_NEW          },
	{ "win.fullscreen",        ACCELS_FULLSCREEN   },
	{ "win.open",              ACCELS_OPEN         },
	{ "win.print",             ACCELS_PRINT        },
	{ "win.quit",              ACCELS_QUIT         },
	{ "win.restore-zoom",      ACCELS_RESTORE_ZOOM },
	{ "win.show-help-overlay", ACCELS_SHORTCUTS    },
	{ "win.unfullscreen",      ACCELS_UNFULLSCREEN },
	{ "win.zoom-in",           ACCELS_ZOOM_IN      },
	{ "win.zoom-out",          ACCELS_ZOOM_OUT     },
};

/* メニュー項目のアクション */
static const GActionEntry ACTION_ENTRIES [] =
{
	{ "new", activate_new, NULL, NULL, NULL, { 0 }},
};

/**
	@brief キーボード ショートカットを設定します。
*/
static void accelerate (GtkApplication *application)
{
	const AccelEntry *entries;
	int n;
	entries = ACCEL_ENTRIES;

	for (n = 0; n < G_N_ELEMENTS (ACCEL_ENTRIES); n++)
	{
		gtk_application_set_accels_for_action (application, entries->detailed_action_name, entries->accels);
		entries++;
	}
}

/**
	@brief ドキュメントを表示します。
*/
static void activate (GApplication *application)
{
	GtkWidget *document;
	document = GTK_WIDGET (gtk_application_get_active_window (GTK_APPLICATION (application)));

	if (!document)
	{
		document = viewer_document_new (application, NULL);
	}

	gtk_window_present (GTK_WINDOW (document));
}

/**
	@brief ドキュメントを作成します。
*/
static void activate_new (GSimpleAction *action, GVariant *parameter, void *application)
{
	GtkWidget *document;
	document = viewer_document_new (G_APPLICATION (application), NULL);
	gtk_window_present (GTK_WINDOW (document));
}

/**
	@brief ドキュメントを開きます。
*/
static void open (GApplication *application, GFile **files, int n_files, const char *hint)
{
	GtkWidget *document;
	int n;

	if (n_files > 0)
	{
		document = GTK_WIDGET (gtk_application_get_active_window (GTK_APPLICATION (application)));
		n = 0;

		if (document && !viewer_document_get_file (VIEWER_DOCUMENT (document)))
		{
			viewer_document_set_file (VIEWER_DOCUMENT (document), files [n++]);
			gtk_window_present (GTK_WINDOW (document));
		}
		while (n < n_files)
		{
			document = viewer_document_new (application, files [n++]);
			gtk_window_present (GTK_WINDOW (document));
		}
	}
}

/**
	@brief アプリケーションを開始します。
*/
static void startup (GApplication *application)
{
	G_APPLICATION_CLASS (viewer_application_parent_class)->startup (application);
	g_action_map_add_action_entries (G_ACTION_MAP (application), ACTION_ENTRIES, G_N_ELEMENTS (ACTION_ENTRIES), application);
	accelerate (GTK_APPLICATION (application));
}

/**
	@brief クラスを初期化します。
*/
static void viewer_application_class_init (ViewerApplicationClass *application)
{
	G_APPLICATION_CLASS (application)->activate = activate;
	G_APPLICATION_CLASS (application)->open = open;
	G_APPLICATION_CLASS (application)->startup = startup;
}

/**
	@brief クラスのインスタンスを初期化します。
*/
static void viewer_application_init (ViewerApplication *application)
{
}

/**
	@brief 新しいインスタンスを作成します。
*/
GApplication *viewer_application_new (const char *application_id)
{
	return g_object_new (VIEWER_TYPE_APPLICATION,
		"application-id", application_id,
		"flags", G_APPLICATION_HANDLES_OPEN,
		NULL);
}
