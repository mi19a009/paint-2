/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#include <glib/gi18n.h>
#include "viewer.h"
#define DEFAULT_HEIGHT                          480
#define DEFAULT_WIDTH                           640
#define FILE_PROPERTY_ID                        1
#define FILE_PROPERTY_NAME                      "file"
#define FILE_PROPERTY_NICK                      "File"
#define FILE_PROPERTY_BLURB                     "File"
#define FILE_PROPERTY_OBJECT_TYPE               G_TYPE_FILE
#define FILE_PROPERTY_FLAGS                     G_PARAM_READWRITE
#define FILE_PROPERTY_PSPEC                     PARAM_SPEC_OBJECT (FILE_PROPERTY)
#define N_PAGES                                 1
#define TITLE                                   TEXT ("Picture Viewer")
#define TITLE_CCH                               256
#define TITLE_OPEN                              TEXT ("Open File")

/* Viewer Document クラスのインスタンス */
struct _ViewerDocument
{
	GtkApplicationWindow parent_instance;
	GtkWidget *scroll;
	GtkWidget *area;
	GFile     *file;
	GdkPixbuf *image;
};

static void     activate_about             (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_open              (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_print             (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_quit              (GSimpleAction *action, GVariant *parameter, void *document);
static void     begin_print                (GtkPrintOperation *operation, GtkPrintContext *context, void *document);
static void     dispose                    (GObject *document);
static gboolean draw_area                  (GtkWidget *area, cairo_t *cairo, void *document);
static void     draw_image                 (ViewerDocument *document, cairo_t *cairo);
static void     draw_page                  (GtkPrintOperation *operation, GtkPrintContext *context, int page, void *document);
static void     get_property               (GObject *document, guint property_id, GValue *value, GParamSpec *pspec);
static void     set_property               (GObject *document, guint property_id, const GValue *value, GParamSpec *pspec);
static void     update_area                (ViewerDocument *document);
static void     update_area_size           (ViewerDocument *document);
static void     update_pixbuf              (ViewerDocument *document);
static void     update_title               (ViewerDocument *document);
static void     viewer_document_class_init (ViewerDocumentClass *document);
static void     viewer_document_init       (ViewerDocument *document);

/* Viewer Document クラス */
G_DEFINE_FINAL_TYPE (ViewerDocument, viewer_document, GTK_TYPE_APPLICATION_WINDOW);

/* メニュー項目のアクション */
static const GActionEntry ACTION_ENTRIES [] =
{
	{ "open",       activate_open,  NULL, NULL, NULL, { 0 }},
	{ "print",      activate_print, NULL, NULL, NULL, { 0 }},
	{ "show-about", activate_about, NULL, NULL, NULL, { 0 }},
	{ "quit",       activate_quit,  NULL, NULL, NULL, { 0 }},
};

/**
	@brief バージョン情報を表示します。
*/
static void activate_about (GSimpleAction *, GVariant *, void *document)
{
	about (GTK_WINDOW (document));
}

/**
	@brief ドキュメント ファイルを開きます。
*/
static void activate_open (GSimpleAction *, GVariant *, void *document)
{
	GtkFileChooserNative *dialog;
	GFile *file;
	dialog = gtk_file_chooser_native_new (TITLE_OPEN, GTK_WINDOW (document), GTK_FILE_CHOOSER_ACTION_OPEN, NULL, NULL);

	if (gtk_native_dialog_run (GTK_NATIVE_DIALOG (dialog)) == GTK_RESPONSE_ACCEPT)
	{
		file = gtk_file_chooser_get_file (GTK_FILE_CHOOSER (dialog));
		viewer_document_set_file (document, file);
		g_object_unref (file);
	}

	g_object_unref (dialog);
}

/**
	@brief 印刷ダイアログを開きます。
*/
static void activate_print (GSimpleAction *, GVariant *, void *document)
{
	GtkPrintOperation *operation;
	GError *error;
	operation = gtk_print_operation_new ();
	error = NULL;
	g_signal_connect (operation, "begin-print", G_CALLBACK (begin_print), document);
	g_signal_connect (operation, "draw-page", G_CALLBACK (draw_page), document);
	gtk_print_operation_run (operation, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (document), &error);
	g_object_unref (operation);

	if (error)
	{
		alert (GTK_WINDOW (document), error);
		g_error_free (error);
	}
}

/**
	@brief ウィンドウを閉じます。
*/
static void activate_quit (GSimpleAction *, GVariant *, void *document)
{
	gtk_window_close (GTK_WINDOW (document));
}

static void begin_print (GtkPrintOperation *operation, GtkPrintContext *, void *)
{
	gtk_print_operation_set_n_pages (operation, N_PAGES);
}

/**
	@brief プロパティの内容を破棄します。
*/
static void dispose (GObject *document)
{
	g_clear_object (&VIEWER_DOCUMENT (document)->file);
	g_clear_object (&VIEWER_DOCUMENT (document)->image);
	G_OBJECT_CLASS (viewer_document_parent_class)->dispose (document);
}

/**
	@brief 規定の領域に画像を描画します。
*/
static gboolean draw_area (GtkWidget *, cairo_t *cairo, void *document)
{
	draw_image (document, cairo);
	return FALSE;
}

/**
	@brief 画像を描画します。
*/
static void draw_image (ViewerDocument *document, cairo_t *cairo)
{
	if (document->image)
	{
		gdk_cairo_set_source_pixbuf (cairo, document->image, 0, 0);
		cairo_paint (cairo);
	}
}

/**
	@brief 現在のページに画像を描画します。
*/
static void draw_page (GtkPrintOperation *, GtkPrintContext *context, int, void *document)
{
	cairo_t *cairo;
	cairo = gtk_print_context_get_cairo_context (context);
	draw_image (document, cairo);
}

/**
	@brief プロパティを取得します。
*/
static void get_property (GObject *document, guint property_id, GValue *value, GParamSpec *pspec)
{
	switch (property_id)
	{
	case FILE_PROPERTY_ID:
		g_value_set_object (value, VIEWER_DOCUMENT (document)->file);
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (document, property_id, pspec);
		break;
	}
}

/**
	@brief プロパティを設定します。
*/
static void set_property (GObject *document, guint property_id, const GValue *value, GParamSpec *pspec)
{
	switch (property_id)
	{
	case FILE_PROPERTY_ID:
		viewer_document_set_file (VIEWER_DOCUMENT (document), g_value_get_object (value));
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (document, property_id, pspec);
		break;
	}
}

/**
	@brief 描画領域を更新します。
*/
static void update_area (ViewerDocument *document)
{
	if (document->area)
	{
		gtk_widget_queue_draw (document->area);
	}
}

/**
	@brief 描画領域の大きさを更新します。
*/
static void update_area_size (ViewerDocument *document)
{
	int width, height;

	if (document->area)
	{
		if (document->image)
		{
			width = gdk_pixbuf_get_width (document->image);
			height = gdk_pixbuf_get_height (document->image);
		}
		else
		{
			width = 0;
			height = 0;
		}

		gtk_widget_set_size_request (document->area, width, height);
	}
}

/**
	@brief 画像を更新します。
*/
static void update_pixbuf (ViewerDocument *document)
{
	GFileInputStream *stream;
	GError *error;
	g_clear_object (&document->image);

	if (document->file)
	{
		error = NULL;
		stream = g_file_read (document->file, NULL, &error);

		if (stream)
		{
			document->image = gdk_pixbuf_new_from_stream (G_INPUT_STREAM (stream), NULL, &error);
			g_object_unref (stream);
		}
		if (error)
		{
			alert (GTK_WINDOW (document), error);
			g_error_free (error);
		}
	}
}

/**
	@brief ウィンドウ タイトルを更新します。
*/
static void update_title (ViewerDocument *document)
{
	char *buffer;
	char title [TITLE_CCH];

	if (document->file)
	{
		buffer = g_file_get_basename (document->file);
		g_snprintf (title, TITLE_CCH, "%s - %s", buffer, TITLE);
		g_free (buffer);
	}
	else
	{
		g_strlcpy (title, TITLE, TITLE_CCH);
	}

	gtk_window_set_title (GTK_WINDOW (document), title);
}

/**
	@brief プロパティをインストールします。
*/
static void viewer_document_class_init (ViewerDocumentClass *document)
{
	G_OBJECT_CLASS (document)->dispose = dispose;
	G_OBJECT_CLASS (document)->get_property = get_property;
	G_OBJECT_CLASS (document)->set_property = set_property;
	OBJECT_CLASS_INSTALL_PROPERTY (G_OBJECT_CLASS (document), FILE_PROPERTY);
}

/**
	@brief ドキュメント ファイルを取得します。
	@return この参照を開放してはならない。
*/
GFile *viewer_document_get_file (ViewerDocument *document)
{
	return document->file;
}

/**
	@brief メニュー項目のアクションを指定します。
	コントロールを作成します。
*/
static void viewer_document_init (ViewerDocument *document)
{
	g_action_map_add_action_entries (G_ACTION_MAP (document), ACTION_ENTRIES, G_N_ELEMENTS (ACTION_ENTRIES), document);
	gtk_window_set_default_size (GTK_WINDOW (document), DEFAULT_WIDTH, DEFAULT_HEIGHT);
	gtk_window_set_title (GTK_WINDOW (document), TITLE);
	document->scroll = gtk_scrolled_window_new (NULL, NULL);
	document->area = gtk_drawing_area_new ();
	g_signal_connect (document->area, "draw", G_CALLBACK (draw_area), document);
	gtk_widget_set_visible (document->area, TRUE);
	gtk_widget_set_hexpand (document->scroll, TRUE);
	gtk_widget_set_vexpand (document->scroll, TRUE);
	gtk_widget_set_visible (document->scroll, TRUE);
	gtk_container_add (GTK_CONTAINER (document->scroll), document->area);
	gtk_container_add (GTK_CONTAINER (document), document->scroll);
}

/**
	@brief 新しいインスタンスを作成します。
*/
GtkWidget *viewer_document_new (GApplication *application, GFile *file)
{
	return g_object_new (VIEWER_TYPE_DOCUMENT,
		"application", application,
		"file", file,
		NULL);
}

/**
	@brief ドキュメント ファイルを設定します。
	ウィンドウ タイトルを更新します。
*/
void viewer_document_set_file (ViewerDocument *document, GFile *file)
{
	if (document->file != file)
	{
		if (document->file)
		{
			g_object_unref (document->file);
		}
		if (file)
		{
			document->file = g_object_ref (file);
		}
		else
		{
			document->file = NULL;
		}

		update_title (document);
		update_pixbuf (document);
		update_area_size (document);
		update_area (document);
	}
}
