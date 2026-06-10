/* Copyright (C) 2026 Taichi Murakami. */
#include <gtk/gtk.h>
#include <glib/gi18n.h>
#include <math.h>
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
#define SETTINGS_WINDOW                         "com.github.mi19a009.PictureViewer.window"
#define SETTINGS_WINDOW_MAXIMIZED               "maximized"
#define SETTINGS_WINDOW_SIZE                    "size"
#define TITLE                                   TEXT ("Picture Viewer")
#define TITLE_CCH                               256
#define TITLE_OPEN                              TEXT ("Open File")
#define ZOOM_FACTOR                             1.25F
#define ZOOM_PROPERTY_ID                        2
#define ZOOM_PROPERTY_NAME                      "zoom"
#define ZOOM_PROPERTY_NICK                      "Zoom"
#define ZOOM_PROPERTY_BLURB                     "Zoom"
#define ZOOM_PROPERTY_MINIMUM                   1
#define ZOOM_PROPERTY_MAXIMUM                   1000
#define ZOOM_PROPERTY_DEFAULT_VALUE             100
#define ZOOM_PROPERTY_FLAGS                     G_PARAM_READWRITE
#define ZOOM_PROPERTY_PSPEC                     PARAM_SPEC_INT (ZOOM_PROPERTY)

/* Viewer Document クラスのインスタンス */
struct _ViewerDocument
{
	GtkApplicationWindow parent_instance;
	GtkWidget        *canvas;
	GFile            *file;
	GdkPixbuf        *image;
	GtkPrintSettings *settings;
	int               width;
	int               height;
	short             zoom;
	unsigned char     fullscreen;
	unsigned char     maximized;
};

static void     activate_about                 (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_fullscreen            (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_open                  (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_print                 (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_quit                  (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_restore_zoom          (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_unfullscreen          (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_zoom_in               (GSimpleAction *action, GVariant *parameter, void *document);
static void     activate_zoom_out              (GSimpleAction *action, GVariant *parameter, void *document);
static void     apply                          (ViewerDocument *document);
static void     begin_print                    (GtkPrintOperation *operation, GtkPrintContext *context, void *document);
static void     constructed                    (GObject *document);
static void     destroy                        (GtkWidget *document);
static void     dispose                        (GObject *document);
static void     draw                           (ViewerDocument *document);
static gboolean draw_canvas                    (GtkWidget *canvas, cairo_t *cairo, void *document);
static void     draw_page                      (GtkPrintOperation *operation, GtkPrintContext *context, int page, void *document);
static void     get_property                   (GObject *document, guint property_id, GValue *value, GParamSpec *pspec);
static void     init_canvas                    (ViewerDocument *document, GtkContainer *parent);
static void     init_client                    (ViewerDocument *document, GtkContainer *parent);
static void     load                           (ViewerDocument *document);
static void     save                           (ViewerDocument *document);
static void     set_property                   (GObject *document, guint property_id, const GValue *value, GParamSpec *pspec);
static void     size_allocate                  (GtkWidget *document, GtkAllocation *allocation);
static void     update_canvas_size             (ViewerDocument *document);
static void     update_fullscreen_actions      (ViewerDocument *document);
static void     update_image                   (ViewerDocument *document);
static void     update_image_actions           (ViewerDocument *document);
static void     update_title                   (ViewerDocument *document);
static gboolean window_state_event             (GtkWidget *document, GdkEventWindowState *event);
static void     viewer_document_class_init     (ViewerDocumentClass *document);
static float    viewer_document_get_zoom_scale (ViewerDocument *document);
static void     viewer_document_init           (ViewerDocument *document);
static void     viewer_document_set_fullscreen (ViewerDocument *document, gboolean fullscreen);
static void     viewer_document_set_settings   (ViewerDocument *document, GtkPrintSettings *settings);

/* Viewer Document クラス */
G_DEFINE_FINAL_TYPE (ViewerDocument, viewer_document, GTK_TYPE_APPLICATION_WINDOW);

/* メニュー項目のアクション */
static const GActionEntry ACTION_ENTRIES [] =
{
	{ "fullscreen",   activate_fullscreen,   NULL, "false" },
	{ "open",         activate_open,         NULL, NULL    },
	{ "print",        activate_print,        NULL, NULL    },
	{ "show-about",   activate_about,        NULL, NULL    },
	{ "quit",         activate_quit,         NULL, NULL    },
	{ "restore-zoom", activate_restore_zoom, NULL, NULL    },
	{ "unfullscreen", activate_unfullscreen, NULL, NULL    },
	{ "zoom-in",      activate_zoom_in,      NULL, NULL    },
	{ "zoom-out",     activate_zoom_out,     NULL, NULL    },
};

/* 画像が存在する場合に実行できるアクション */
static const char *IMAGE_ACTION_NAMES [] =
{
	"print",
	"restore-zoom",
	"zoom-in",
	"zoom-out",
};

/**
	@brief バージョン情報を表示します。
*/
static void activate_about (GSimpleAction *action, GVariant *parameter, void *document)
{
	about (GTK_WINDOW (document));
}

/**
	@brief ウィンドウを全画面表示します。
*/
static void activate_fullscreen (GSimpleAction *action, GVariant *parameter, void *document)
{
	if (VIEWER_DOCUMENT (document)->fullscreen)
	{
		gtk_window_unfullscreen (GTK_WINDOW (document));
	}
	else
	{
		gtk_window_fullscreen (GTK_WINDOW (document));
	}
}

/**
	@brief ドキュメント ファイルを開きます。
*/
static void activate_open (GSimpleAction *action, GVariant *parameter, void *document)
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
static void activate_print (GSimpleAction *action, GVariant *parameter, void *document)
{
	GtkPrintOperation *operation;
	GtkPrintSettings *settings;
	GError *error;
	operation = gtk_print_operation_new ();
	settings = VIEWER_DOCUMENT (document)->settings;
	error = NULL;
	g_signal_connect (operation, "begin-print", G_CALLBACK (begin_print), document);
	g_signal_connect (operation, "draw-page", G_CALLBACK (draw_page), document);
	gtk_print_operation_set_embed_page_setup (operation, TRUE);
	gtk_print_operation_set_print_settings (operation, settings);
	gtk_print_operation_run (operation, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (document), &error);
	settings = gtk_print_operation_get_print_settings (operation);

	if (settings)
	{
		viewer_document_set_settings (document, settings);
	}
	if (error)
	{
		alert (GTK_WINDOW (document), error);
		g_error_free (error);
	}

	g_object_unref (operation);
}

/**
	@brief ウィンドウを閉じます。
*/
static void activate_quit (GSimpleAction *action, GVariant *parameter, void *document)
{
	gtk_window_close (GTK_WINDOW (document));
}

/**
	@brief 既定の拡大率に戻します。
*/
static void activate_restore_zoom (GSimpleAction *action, GVariant *parameter, void *document)
{
	viewer_document_set_zoom (document, ZOOM_PROPERTY_DEFAULT_VALUE);
}

/**
	@brief 前画面表示を解除します。
*/
static void activate_unfullscreen (GSimpleAction *action, GVariant *parameter, void *document)
{
	gtk_window_unfullscreen (GTK_WINDOW (document));
}

/**
	@brief ドキュメントを拡大します。
*/
static void activate_zoom_in (GSimpleAction *action, GVariant *parameter, void *document)
{
	int zoom, result;
	zoom = VIEWER_DOCUMENT (document)->zoom;
	result = (int) lroundf (zoom * ZOOM_FACTOR);

	if (result == zoom)
	{
		result++;
	}

	viewer_document_set_zoom (document, result);
}

/**
	@brief ドキュメントを縮小します。
*/
static void activate_zoom_out (GSimpleAction *action, GVariant *parameter, void *document)
{
	int zoom, result;
	zoom = VIEWER_DOCUMENT (document)->zoom;
	result = (int) lroundf (zoom / ZOOM_FACTOR);

	if (result == zoom)
	{
		result--;
	}

	viewer_document_set_zoom (document, result);
}

/**
	@brief ウィンドウの設定を適用します。
*/
static void apply (ViewerDocument *document)
{
	gtk_window_set_default_size (GTK_WINDOW (document), document->width, document->height);

	if (document->maximized)
	{
		gtk_window_maximize (GTK_WINDOW (document));
	}
}

/**
	@brief 印刷するページ数を設定します。
*/
static void begin_print (GtkPrintOperation *operation, GtkPrintContext *context, void *document)
{
	gtk_print_operation_set_n_pages (operation, N_PAGES);
}

/**
	@brief ウィンドウの設定を読み込んで適用します。
*/
static void constructed (GObject *document)
{
	load (VIEWER_DOCUMENT (document));
	apply (VIEWER_DOCUMENT (document));
	G_OBJECT_CLASS (viewer_document_parent_class)->constructed (document);
}

/**
	@brief ウィンドウを閉じます。
*/
static void destroy (GtkWidget *document)
{
	save (VIEWER_DOCUMENT (document));
	GTK_WIDGET_CLASS (viewer_document_parent_class)->destroy (document);
}

/**
	@brief プロパティの内容を破棄します。
*/
static void dispose (GObject *document)
{
	g_clear_object (&VIEWER_DOCUMENT (document)->file);
	g_clear_object (&VIEWER_DOCUMENT (document)->image);
	g_clear_object (&VIEWER_DOCUMENT (document)->settings);
	G_OBJECT_CLASS (viewer_document_parent_class)->dispose (document);
}

/**
	@brief 描画領域を更新します。
*/
static void draw (ViewerDocument *document)
{
	if (document->canvas)
	{
		gtk_widget_queue_draw (document->canvas);
	}
}

/**
	@brief 規定の領域に画像を描画します。
*/
static gboolean draw_canvas (GtkWidget *canvas, cairo_t *cairo, void *document)
{
	GdkPixbuf *image;
	double scale;
	image = VIEWER_DOCUMENT (document)->image;

	if (image)
	{
		gdk_cairo_set_source_pixbuf (cairo, image, 0, 0);
		scale = viewer_document_get_zoom_scale (document);
		cairo_scale (cairo, scale, scale);
		cairo_paint (cairo);
	}

	return FALSE;
}

/**
	@brief 現在のページに画像を描画します。
	ページの大きさに合わせて画像を拡大します。
	画像を中央寄せします。
*/
static void draw_page (GtkPrintOperation *operation, GtkPrintContext *context, int, void *document)
{
	cairo_t *cairo;
	GdkPixbuf *image;
	int image_width, image_height;
	double context_width, context_height;
	double image_aspect, context_aspect;
	double scale, x, y;
	image = VIEWER_DOCUMENT (document)->image;

	if (image)
	{
		image_width = gdk_pixbuf_get_width (image);
		image_height = gdk_pixbuf_get_height (image);
		image_aspect = image_width / (double) image_height;
		context_width = gtk_print_context_get_width (context);
		context_height = gtk_print_context_get_height (context);
		context_aspect = context_width / context_height;

		if (image_aspect < context_aspect)
		{
			scale = context_height / image_height;
			x = ((context_width / scale) - image_width) / 2;
			y = 0;
		}
		else
		{
			scale = context_width / image_width;
			x = 0;
			y = ((context_height / scale) - image_height) / 2;
		}

		cairo = gtk_print_context_get_cairo_context (context);
		cairo_scale (cairo, scale, scale);
		gdk_cairo_set_source_pixbuf (cairo, image, x, y);
		cairo_paint (cairo);
	}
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
	case ZOOM_PROPERTY_ID:
		g_value_set_int (value, VIEWER_DOCUMENT (document)->zoom);
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (document, property_id, pspec);
		break;
	}
}

/**
	@brief Drawing Area を作成します。
*/
static void init_canvas (ViewerDocument *document, GtkContainer *parent)
{
	GtkWidget *canvas;
	document->canvas = canvas = gtk_drawing_area_new ();
	g_signal_connect (canvas, "draw", G_CALLBACK (draw_canvas), document);
	gtk_widget_set_visible (canvas, TRUE);
	gtk_container_add (parent, canvas);
}

/**
	@brief Scrolled Window を作成します。
*/
static void init_client (ViewerDocument *document, GtkContainer *parent)
{
	GtkWidget *client;
	client = gtk_scrolled_window_new (NULL, NULL);
	gtk_widget_set_hexpand (client, TRUE);
	gtk_widget_set_vexpand (client, TRUE);
	gtk_widget_set_visible (client, TRUE);
	init_canvas (document, GTK_CONTAINER (client));
	gtk_container_add (parent, client);
}

/**
	@brief ウィンドウの設定を読み込みます。
*/
static void load (ViewerDocument *document)
{
	GSettings *settings;
	settings = g_settings_new (SETTINGS_WINDOW);
	document->maximized = g_settings_get_boolean (settings, SETTINGS_WINDOW_MAXIMIZED);
	g_settings_get (settings, SETTINGS_WINDOW_SIZE, "(ii)", &document->width, &document->height);
	g_object_unref (settings);
}

/**
	@brief ウィンドウの設定を書き込みます。
*/
static void save (ViewerDocument *document)
{
	GSettings *settings;
	settings = g_settings_new (SETTINGS_WINDOW);
	g_settings_set_boolean (settings, SETTINGS_WINDOW_MAXIMIZED, document->maximized);
	g_settings_set (settings, SETTINGS_WINDOW_SIZE, "(ii)", document->width, document->height);
	g_object_unref (settings);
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
	case ZOOM_PROPERTY_ID:
		viewer_document_set_zoom (VIEWER_DOCUMENT (document), g_value_get_int (value));
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (document, property_id, pspec);
		break;
	}
}

/**
	@brief ウィンドウの大きさを変更します。
*/
static void size_allocate (GtkWidget *document, GtkAllocation *allocation)
{
	GTK_WIDGET_CLASS (viewer_document_parent_class)->size_allocate (document, allocation);

	if (!VIEWER_DOCUMENT (document)->maximized)
	{
		gtk_window_get_size (GTK_WINDOW (document), &VIEWER_DOCUMENT (document)->width, &VIEWER_DOCUMENT (document)->height);
	}
}

/**
	@brief 描画領域の大きさを更新します。
*/
static void update_canvas_size (ViewerDocument *document)
{
	float scale;
	int width, height;

	if (document->canvas)
	{
		if (document->image)
		{
			scale = viewer_document_get_zoom_scale (document);
			width = gdk_pixbuf_get_width (document->image) * scale;
			height = gdk_pixbuf_get_height (document->image) * scale;
		}
		else
		{
			width = 0;
			height = 0;
		}

		gtk_widget_set_size_request (document->canvas, width, height);
	}
}

/**
	@brief フルスクリーン時はメニュー項目にチェックを付けます。
*/
static void update_fullscreen_actions (ViewerDocument *document)
{
	GAction *action;
	action = g_action_map_lookup_action (G_ACTION_MAP (document), "fullscreen");

	if (G_IS_SIMPLE_ACTION (action))
	{
		g_simple_action_set_state (G_SIMPLE_ACTION (action), g_variant_new_boolean (document->fullscreen));
	}
}

/**
	@brief 画像を更新します。
*/
static void update_image (ViewerDocument *document)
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
	@brief 画像が存在する場合はメニュー項目を有効化します。
*/
static void update_image_actions (ViewerDocument *document)
{
	GActionMap *actions;
	GAction *action;
	gboolean enabled;
	int n;
	actions = G_ACTION_MAP (document);
	enabled = document->image != NULL;

	for (n = 0; n < G_N_ELEMENTS (IMAGE_ACTION_NAMES); n++)
	{
		action = g_action_map_lookup_action (actions, IMAGE_ACTION_NAMES [n]);

		if (G_IS_SIMPLE_ACTION (action))
		{
			g_simple_action_set_enabled (G_SIMPLE_ACTION (action), enabled);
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

		if (document->zoom != ZOOM_PROPERTY_DEFAULT_VALUE)
		{
			g_snprintf (title, TITLE_CCH, "%d%% %s - %s", document->zoom, buffer, TITLE);
		}
		else
		{
			g_snprintf (title, TITLE_CCH, "%s - %s", buffer, TITLE);
		}

		g_free (buffer);
	}
	else
	{
		g_strlcpy (title, TITLE, TITLE_CCH);
	}

	gtk_window_set_title (GTK_WINDOW (document), title);
}

/**
	@brief ウィンドウのフルスクリーン化を追跡します。
*/
static gboolean window_state_event (GtkWidget *document, GdkEventWindowState *event)
{
	gboolean state;
	GTK_WIDGET_CLASS (viewer_document_parent_class)->window_state_event (document, event);
	state = (event->new_window_state & GDK_WINDOW_STATE_FULLSCREEN) != 0;
	viewer_document_set_fullscreen (VIEWER_DOCUMENT (document), state);
	state = (event->new_window_state & GDK_WINDOW_STATE_MAXIMIZED) != 0;
	VIEWER_DOCUMENT (document)->maximized = state;
	return FALSE;
}

/**
	@brief プロパティをインストールします。
*/
static void viewer_document_class_init (ViewerDocumentClass *document)
{
	G_OBJECT_CLASS (document)->constructed = constructed;
	G_OBJECT_CLASS (document)->dispose = dispose;
	G_OBJECT_CLASS (document)->get_property = get_property;
	G_OBJECT_CLASS (document)->set_property = set_property;
	GTK_WIDGET_CLASS (document)->destroy = destroy;
	GTK_WIDGET_CLASS (document)->size_allocate = size_allocate;
	GTK_WIDGET_CLASS (document)->window_state_event = window_state_event;
	OBJECT_CLASS_INSTALL_PROPERTY (G_OBJECT_CLASS (document), FILE_PROPERTY);
	OBJECT_CLASS_INSTALL_PROPERTY (G_OBJECT_CLASS (document), ZOOM_PROPERTY);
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
	@brief 画像の拡大率を取得します。
*/
int viewer_document_get_zoom (ViewerDocument *document)
{
	return document->zoom;
}

/**
	@brief 画像の拡大率を取得します。
*/
static float viewer_document_get_zoom_scale (ViewerDocument *document)
{
	return document->zoom / (float) ZOOM_PROPERTY_DEFAULT_VALUE;
}

/**
	@brief メニュー項目のアクションを指定します。
	コントロールを作成します。
*/
static void viewer_document_init (ViewerDocument *document)
{
	document->zoom = ZOOM_PROPERTY_DEFAULT_VALUE;
	g_action_map_add_action_entries (G_ACTION_MAP (document), ACTION_ENTRIES, G_N_ELEMENTS (ACTION_ENTRIES), document);
	gtk_window_set_default_size (GTK_WINDOW (document), DEFAULT_WIDTH, DEFAULT_HEIGHT);
	gtk_window_set_title (GTK_WINDOW (document), TITLE);
	init_client (document, GTK_CONTAINER (document));
	update_image_actions (document);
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
		update_image (document);
		update_image_actions (document);
		update_canvas_size (document);
		draw (document);
	}
}

/**
	@brief 現在のウィンドウがフルスクリーンかどうかを表す値を設定します。
*/
static void viewer_document_set_fullscreen (ViewerDocument *document, gboolean fullscreen)
{
	fullscreen = fullscreen != 0;

	if (document->fullscreen != fullscreen)
	{
		document->fullscreen = fullscreen;
		update_fullscreen_actions (document);
	}
}

/**
	@brief 画像の拡大率を設定します。
*/
void viewer_document_set_zoom (ViewerDocument *document, int zoom)
{
	zoom = CLAMP (zoom, ZOOM_PROPERTY_MINIMUM, ZOOM_PROPERTY_MAXIMUM);

	if (document->zoom != zoom)
	{
		document->zoom = zoom;
		update_title (document);
		update_canvas_size (document);
	}
}

/**
	@brief 印刷方法を設定します。
*/
static void viewer_document_set_settings (ViewerDocument *document, GtkPrintSettings *settings)
{
	if (document->settings != settings)
	{
		if (document->settings)
		{
			g_object_unref (document->settings);
		}
		if (settings)
		{
			document->settings = g_object_ref (settings);
		}
		else
		{
			document->settings = NULL;
		}
	}
}
