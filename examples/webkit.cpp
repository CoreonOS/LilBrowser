#include <gtk/gtk.h>
#include <webkit2/webkit2.h>

#include "../includes/on_search_activate.hpp"

// Callback para el evento "activate" del GtkEntry
/*void on_search_activate(GtkEntry* entry, WebKitWebView* web_view) {
    const gchar* text = gtk_entry_get_text(entry);

    if (g_str_has_prefix(text, "http://") || g_str_has_prefix(text, "https://")) {
        webkit_web_view_load_uri(web_view, text);
    } else {
        gchar* search_uri = g_strdup_printf("https://www.google.com/search?q=%s", text);
        webkit_web_view_load_uri(web_view, search_uri);
        g_free(search_uri);
    }
} */

int main(int argc, char* argv[]) {
    gtk_init(&argc, &argv);

    // Crear ventana principal
    GtkWidget* window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "LilBrowser");
    gtk_window_set_default_size(GTK_WINDOW(window), 1024, 768);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Contenedor vertical principal
    GtkWidget* vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    // ---- HEADER: barra de navegación ----
    GtkWidget* header_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(vbox), header_box, FALSE, FALSE, 5);
    gtk_widget_set_margin_top(header_box, 10);
    gtk_widget_set_margin_bottom(header_box, 10);
    gtk_widget_set_margin_start(header_box, 10);
    gtk_widget_set_margin_end(header_box, 10);

    // Botón Atrás
    GtkWidget* back_button = gtk_button_new_with_label("\u2190");
    gtk_box_pack_start(GTK_BOX(header_box), back_button, FALSE, FALSE, 0);

    // Botón Adelante
    GtkWidget* forward_button = gtk_button_new_with_label("\u2192");
    gtk_box_pack_start(GTK_BOX(header_box), forward_button, FALSE, FALSE, 0);

    // Campo de búsqueda
    GtkWidget* search_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(search_entry), "Escribe una URL o búsqueda...");
    gtk_box_pack_start(GTK_BOX(header_box), search_entry, TRUE, TRUE, 0);

    // ---- WebView (contenido principal) ----
    WebKitWebView* web_view = WEBKIT_WEB_VIEW(webkit_web_view_new());
    gtk_box_pack_start(GTK_BOX(vbox), GTK_WIDGET(web_view), TRUE, TRUE, 0);

    // Conectar señales
    g_signal_connect(search_entry, "activate", G_CALLBACK(on_search_activate), web_view);
    g_signal_connect(back_button, "clicked", G_CALLBACK(webkit_web_view_go_back), web_view);
    g_signal_connect(forward_button, "clicked", G_CALLBACK(webkit_web_view_go_forward), web_view);

    // Cargar Google por defecto
    webkit_web_view_load_uri(web_view, "https://www.google.com");

    // Mostrar todo
    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
