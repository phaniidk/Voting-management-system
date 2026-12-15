#include <gtk/gtk.h>
#include <sqlite3.h>
#include <stdio.h>
#include <string.h>

sqlite3 *db;

/* Create the database table */
void create_database() {
    char *error = NULL;

    if (sqlite3_open("voting.db", &db) != SQLITE_OK) {
        printf("Could not open database: %s\n", sqlite3_errmsg(db));
        return;
    }

    const char *sql =
        "CREATE TABLE IF NOT EXISTS votes ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "candidate TEXT NOT NULL);";

    if (sqlite3_exec(db, sql, NULL, NULL, &error) != SQLITE_OK) {
        printf("Database error: %s\n", error);
        sqlite3_free(error);
    }
}

/* Save a vote */
void cast_vote(const char *candidate) {
    sqlite3_stmt *stmt;

    const char *sql = "INSERT INTO votes(candidate) VALUES(?);";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, candidate, -1, SQLITE_STATIC);

        if (sqlite3_step(stmt) == SQLITE_DONE) {
            GtkWidget *message = gtk_message_dialog_new(
                NULL,
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_INFO,
                GTK_BUTTONS_OK,
                "Your vote for %s has been recorded.",
                candidate
            );

            gtk_dialog_run(GTK_DIALOG(message));
            gtk_widget_destroy(message);
        }

        sqlite3_finalize(stmt);
    }
}

/* Button functions */
void vote_candidate(GtkWidget *button, gpointer data) {
    const char *candidate = (const char *)data;
    cast_vote(candidate);
}

/* Display voting results */
void show_results(GtkWidget *button, gpointer data) {
    sqlite3_stmt *stmt;
    const char *sql =
        "SELECT candidate, COUNT(*) FROM votes GROUP BY candidate;";

    char results[1000] = "Voting Results:\n\n";
    int found = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char *name = (const char *)sqlite3_column_text(stmt, 0);
            int count = sqlite3_column_int(stmt, 1);

            char line[150];
            snprintf(line, sizeof(line), "%s : %d votes\n", name, count);
            strncat(results, line, sizeof(results) - strlen(results) - 1);
            found = 1;
        }

        sqlite3_finalize(stmt);
    }

    if (!found) {
        snprintf(results, sizeof(results), "No votes have been recorded yet.");
    }

    GtkWidget *message = gtk_message_dialog_new(
        NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "%s",
        results
    );

    gtk_window_set_title(GTK_WINDOW(message), "Voting Results");
    gtk_dialog_run(GTK_DIALOG(message));
    gtk_widget_destroy(message);
}

/* Main window */
int main(int argc, char *argv[]) {
    GtkWidget *window;
    GtkWidget *box;
    GtkWidget *button;

    gtk_init(&argc, &argv);

    create_database();

    if (db == NULL) {
        return 1;
    }

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Voting Management System");
    gtk_window_set_default_size(GTK_WINDOW(window), 350, 300);
    gtk_container_set_border_width(GTK_CONTAINER(window), 15);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(window), box);

    button = gtk_button_new_with_label("Vote for KCR");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);
    g_signal_connect(button, "clicked", G_CALLBACK(vote_candidate), "KCR");

    button = gtk_button_new_with_label("Vote for Narasimha");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);
    g_signal_connect(button, "clicked", G_CALLBACK(vote_candidate), "Narasimha");

    button = gtk_button_new_with_label("Vote for Kamma Reddy");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);
    g_signal_connect(button, "clicked", G_CALLBACK(vote_candidate), "Kamma Reddy");

    button = gtk_button_new_with_label("Vote for Ramesh Rao");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);
    g_signal_connect(button, "clicked", G_CALLBACK(vote_candidate), "Ramesh Rao");

    button = gtk_button_new_with_label("Show Results");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);
    g_signal_connect(button, "clicked", G_CALLBACK(show_results), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    sqlite3_close(db);
    return 0;
}
