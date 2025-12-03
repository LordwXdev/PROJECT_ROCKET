#include <stdio.h>
#include <stdlib.h>
#include "search.h"
#include <string.h>
#include "menu.h"


void search_by_id(rocket* head, const char* id) {
    rocket* current = head;
    int found=0;
    while (current) {
        if (strcmp(current->id, id) == 0) {
            printf("\033[2J\033 [H");
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n",
                current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            found = 1;
            printf("=====================\n");
        }
        current = current->next;
    }
    if (!found) {
        printf("Rocket with ID %s not found.\n", id);
    }
}

void search_by_date(rocket* head, const char* date) {
    rocket* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->date, date) == 0) {
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n\n",
                   current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            found = 1;
            printf("=====================\n");
        }
        current = current->next;
    }
    if (!found) {
        printf("No rockets found on date %s.\n", date);
    }
}

void search_by_vehicle(rocket* head, const char* vehicle) {
    rocket* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->vehicle, vehicle) == 0) {
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n\n",
                   current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            found = 1;
            printf("=====================\n");
        }
        current = current->next;
    }
    if (!found) {
        printf("No rockets found with vehicle %s.\n", vehicle);
    }
}

void search_by_mission(rocket* head, const char* mission) {
    rocket* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->mission, mission) == 0) {
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n\n",
                   current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            found = 1;
            printf("=====================\n");
        }
        current = current->next;
    }
    if (!found) {
        printf("No rockets found with mission %s.\n", mission);
    }
}

void search_by_site(rocket* head, const char* site) {
    rocket* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->site, site) == 0) {
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n\n",
                   current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            found = 1;
            printf("=====================\n");
        }
        current = current->next;
    }
    if (!found) {
        printf("No rockets found at site %s.\n", site);
    }
}

void search_by_status(rocket* head, const char* status) {
    rocket* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->status, status) == 0) {
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n\n",
                   current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            found = 1;
            printf("=====================\n");
        }
        current = current->next;
    }
    if (!found) {
        printf("No rockets found with status %s.\n", status);
    }
}

void find_keyword(rocket* head, const char* keyword) {
    if (!keyword || *keyword == '\0') {
        printf("Please provide a non-empty keyword.\n");
        return;
    }

    rocket* current = head;
    int found = 0;
    while (current) {
        if ((current->mission && strstr(current->mission, keyword)) ||
            (current->vehicle && strstr(current->vehicle, keyword))) {
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n\n",
                   current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            printf("=====================\n");
            found = 1;
        }
        current = current->next;
    }

    if (!found) {
        printf("⚠ No rockets found matching \"%s\" in mission or vehicle. ⚠\n", keyword);
    }
}

void range_search(rocket* head, const char* start_date, const char* end_date) {
    rocket* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->date, start_date) >= 0 && strcmp(current->date, end_date) <= 0) {
            printf("ID: %s\nDate: %s\nVehicle: %s\nMission: %s\nSite: %s\nStatus: %s\n\n",
                   current->id, current->date, current->vehicle,
                   current->mission, current->site, current->status);
            found = 1;
            printf("=====================\n");
        }
        current = current->next;
    }
    if (!found) {
        printf("No rockets found between dates %s and %s.\n", start_date, end_date);
    }
}
