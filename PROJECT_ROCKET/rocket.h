#ifndef ROCKET_H
#define ROCKET_H

typedef struct rocket
{
    char id[16];
    char date[16];
    char vehicle[64];
    char mission[64];
    char site[64];
    char status[64];
    struct rocket *next;
} rocket;

void show_progress_bar();
void load_csv_data(const char* filename, rocket** head);
void print_rockets(rocket *head);
void add_rocket_chronological(rocket **head, const char *id, const char *date, const char *vehicle, const char *mission, const char *site, const char *status);
void export_to_csv(const char *filename, rocket *head);
void delete_by_id(rocket **head, const char *id);
void update_by_id_cmd(rocket *head, const char *id, const char *field, const char *value);

#endif