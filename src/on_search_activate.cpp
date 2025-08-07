#include <gtk/gtk.h>
#include <webkit2/webkit2.h>

// Callback para el evento "activate" del GtkEntry
void on_search_activate(GtkEntry* entry, WebKitWebView* web_view) {
    const gchar* text = gtk_entry_get_text(entry);

    if (g_str_has_prefix(text, "http://") || g_str_has_prefix(text, "https://")) {
        webkit_web_view_load_uri(web_view, text);
    } else {
        gchar* search_uri = g_strdup_printf("https://www.google.com/search?q=%s", text);
        webkit_web_view_load_uri(web_view, search_uri);
        g_free(search_uri);
    }
}