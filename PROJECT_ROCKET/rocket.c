#include "rocket.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // pour sleep (sur Linux)
#include <string.h>
#include "menu.h"

void show_progress_bar() { //just for fun, we made a loading bar to make the database more "real"
    printf("\033[2J\033[H");
    int total = 30;
    printf("Loading data : [");
    for (int i = 0; i < total; i++) {
        printf("□");
    }
    printf("] 0%%");
    fflush(stdout);

    for (int i = 0; i <= total; i++) {
        int percent = (i * 100) / total;
        printf("\rLoading data : [");
        for (int j = 0; j < total; j++) {
            if (j < i)
                printf("■");
            else
                printf("□");
        }
        printf("] %d%%", percent);
        fflush(stdout);
        usleep(70000); // 70 ms
    }
    printf(" Finish !\n");
}

void load_csv_data(const char *filename, rocket **head)
{
    show_progress_bar();
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        perror("⚠ Could not open file ⚠");
        return;
    }

    char line[256];
    int skipped = 0;
    while (fgets(line, sizeof(line), file))
    {
        char id[16], date[16], vehicle[64], mission[64], site[64], status[64];
        if (sscanf(line, "%15[^,],%15[^,],%63[^,],%63[^,],%63[^,],%63[^\n]", id, date, vehicle, mission, site, status) == 6)
        {
            // validate id and date; if invalid, skip this entry
            if (!valid_id(id) || !valid_date(date)) {
                skipped++;
                continue;
            }
            add_rocket_chronological(head, id, date, vehicle, mission, site, status);
        } else {
            // malformed line: skip
            skipped++;
        }
    }

    fclose(file);

    if (skipped > 0) {
        printf("⚠ %d invalid line(s) were skipped during import. ⚠\n", skipped);
    }
}

void print_rockets(rocket *head)
{
    rocket *current = head;
    while (current != NULL)
    {
        printf("ID: %s, Date: %s, Vehicle: %s, Mission: %s, Site: %s, Status: %s\n", current->id, current->date, current->vehicle, current->mission, current->site, current->status);
        current = current->next;
    }
}

// linked list chronological 
void add_rocket_chronological(rocket **head, const char *id, const char *date, const char *vehicle, const char *mission, const char *site, const char *status)
{
    // verifie si l'id existe déjà
    rocket *check = *head;
    while (check != NULL)
    {
        if (strcmp(check->id, id) == 0)
        {
            // Id déjà présent  ne pas ajouter
            return;
        }
        check = check->next;
    }
    rocket *new_rocket = (rocket *)malloc(sizeof(rocket));
    if (new_rocket == NULL)
    {
        perror("Memory allocation failed");
        return;
    }
    strcpy(new_rocket->id, id);
    strcpy(new_rocket->date, date);
    strcpy(new_rocket->vehicle, vehicle);
    strcpy(new_rocket->mission, mission);
    strcpy(new_rocket->site, site);
    strcpy(new_rocket->status, status);
    new_rocket->next = NULL;


    if (*head == NULL || strcmp((*head)->date, date) > 0)
    {
        new_rocket->next = *head;
        *head = new_rocket;
        return;
    }

    rocket *current = *head;
    while (current->next != NULL && strcmp(current->next->date, date) < 0)
    {
        current = current->next;
    }
    new_rocket->next = current->next;
    current->next = new_rocket;
}

void export_to_csv(const char *filename, rocket *head)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        perror("Could not open file for writing");
        return;
    }

    rocket *current = head;
    while (current != NULL)
    {
        fprintf(file, "%s,%s,%s,%s,%s,%s\n", current->id, current->date, current->vehicle, current->mission, current->site, current->status);
        current = current->next;
    }

    fclose(file);
}

void delete_by_id(rocket **head, const char *id)
{
    if (*head == NULL)
        return;

    rocket *current = *head;
    rocket *previous = NULL;

    while (current != NULL && strcmp(current->id, id) != 0)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return; // ID not found

    if (previous == NULL)
    {
        // Ddeleting the head
        *head = current->next;
    }
    else
    {
        previous->next = current->next;
    }

    free(current);
}

// update rocket by id
void update_by_id_cmd(rocket *head, const char *id, const char *field, const char *value)
{
    rocket *current = head;
    while (current != NULL)
    {
        if (strcmp(current->id, id) == 0)
        {
            if (strcmp(field, "date") == 0)
                strcpy(current->date, value);
            else if (strcmp(field, "vehicle") == 0)
                strcpy(current->vehicle, value);
            else if (strcmp(field, "mission") == 0)
                strcpy(current->mission, value);
            else if (strcmp(field, "site") == 0)
                strcpy(current->site, value);
            else if (strcmp(field, "status") == 0)
                strcpy(current->status, value);
            // else ignore
            return;
        }
        current = current->next;
    }
}
