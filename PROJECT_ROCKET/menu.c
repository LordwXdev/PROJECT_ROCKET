
#include "rocket.h"
#include "search.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void menu() { //the main display of the mennu.

    printf("\n");
    printf("\033[1mRocket Launch Database Menu:\033[0m\n"); //we find this way to make the text bold "\033[1m"
    printf("1. Load <file>\n");
    printf("2. Add <record>\n");
    printf("3. in-depth research section\n");
    printf("4. Search <keyword>\n");
    printf("5. Update <id>\n");
    printf("6. Delete <id>\n");
    printf("7. Range <start_date> <end_date>\n");
    printf("8. Export <file>\n");
    printf("9. Exit\n");
}


void search_menu() { //that is for the in-depth search menu, no ask but we made that even

    printf("\n");
    printf("\033[1mSearch Options:\033[0m\n");
    printf("1. Search by ID\n");
    printf("2. Search by Date\n");
    printf("3. Search by Vehicle\n");
    printf("4. Search by Mission\n");
    printf("5. Search by Site\n");
    printf("6. Search by Status\n");
    printf("7. Return to Main Menu\n");
}

int get_choice() {
    int choice;
    printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n'); // clear invalid input
        return -1; // indicate invalid input
    }
    return choice;
}

int valid_id(const char *id) { //to verify the id format    
    if (!id) return 0;
    if (strlen(id) != 6) return 0;
    for (size_t i = 0; i < 6; ++i) {
        unsigned char c = (unsigned char)id[i];
        if (!((c >= '0' && c <= '9') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z'))) {
            return 0;
        }
    }
    return 1;
}

int valid_date(const char *d) { //to verify the date format YYYY-MM-DD, no error with that
    if (!d) return 0;
    if (strlen(d) != 10) return 0;
    // format YYYY-MM-DD
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) {
            if (d[i] != '-') return 0;
        } else {
            unsigned char c = (unsigned char)d[i];
            if (!(c >= '0' && c <= '9')) return 0;
        }
    }
    int year = (d[0]-'0')*1000 + (d[1]-'0')*100 + (d[2]-'0')*10 + (d[3]-'0');
    int month = (d[5]-'0')*10 + (d[6]-'0');
    int day = (d[8]-'0')*10 + (d[9]-'0');
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0; // simple check
    (void)year;
    return 1;
}
void run_menu() {
    rocket* head = NULL;
    int running = 1;
    char buffer[100];

    while (running) {
        menu();
        int choice = get_choice();
        switch (choice) {
            case 1:
                printf("Name of the file to upload: ");
                scanf("%s", buffer);
                load_csv_data(buffer, &head);
                break;
            case 2:
                printf("\033[2J\033[H");
                printf("Enter rocket details (ID, Date, Vehicle, Mission, Site, Status) : \n");
                printf("ID: ");
                char id[20];
                scanf("%s", id);
                if (!valid_id(id)) {
                    printf("⚠ Invalid ID format. ID should be 6 alphanumeric characters. ⚠\n");
                    break;
                }
                printf("Date (YYYY-MM-DD): ");
                char date[20];
                scanf("%s", date);
                if (!valid_date(date)) {
                    printf("⚠ Invalid date format. Date should be in YYYY-MM-DD format. ⚠\n");
                    break;
                }
                printf("Vehicle: ");
                char vehicle[50];
                scanf("%s", vehicle);
                printf("Mission: ");
                char mission[50];
                scanf("%s", mission);
                printf("Site: ");
                char site[50];
                scanf("%s", site);
                printf("Status: \n");
                printf("1. Scheduled\n2. Success\n3. Failure\n4. Delayed\n5. Cancelled\n");
                int status_choice = get_choice();
                switch (status_choice) {
                    case 1:
                        strcpy(buffer, "Scheduled");
                        break;
                    case 2:
                        strcpy(buffer, "Success");
                        break;
                    case 3:
                        strcpy(buffer, "Failure");
                        break;
                    case 4:
                        strcpy(buffer, "Delayed");
                        break;
                    case 5:
                        strcpy(buffer, "Cancelled");
                        break;
                    default:
                        printf("⚠ Invalid status choice. Defaulting to 'Scheduled'. ⚠\n");
                        strcpy(buffer, "Scheduled");
                }
                add_rocket_chronological(&head, id, date, vehicle, mission, site, buffer);
                break;
            case 3: {
                int search_running = 1;
                while (search_running) {
                    printf("\033[2J\033[H");
                    search_menu();
                    int search_choice = get_choice();
                    switch (search_choice) {
                        case 1:
                        printf("\033[2J\033[H");
                            printf("Entrez l'ID : ");
                            scanf("%s", buffer);
                            search_by_id(head, buffer);
                            search_running = 0;
                            break;
                        case 2:
                        printf("\033[2J\033[H");
                            printf("Entrez la date (YYYY-MM-DD) : ");
                            scanf("%s", buffer);
                            if (!valid_date(buffer)) {
                                printf("⚠ Invalid date format. Date should be in YYYY-MM-DD format. ⚠\n");
                                break;
                            }
                            search_by_date(head, buffer);
                            search_running = 0;
                            break;
                        case 3:
                        printf("\033[2J\033[H");
                            printf("Entrez le véhicule : ");
                            scanf("%s", buffer);
                            search_by_vehicle(head, buffer);
                            search_running = 0;
                            break;
                        case 4:
                        printf("\033[2J\033[H");
                            printf("Entrez la mission : ");
                            scanf("%s", buffer);
                            search_by_mission(head, buffer);
                            search_running = 0;
                            break;
                        case 5:
                        printf("\033[2J\033[H");
                            printf("Entrez le site : ");
                            scanf("%s", buffer);
                            search_by_site(head, buffer);
                            search_running = 0;
                            break;
                        case 6:
                            printf("\033[2J\033[H");
                            printf("Entrez le status : \n");
                            printf("1. Scheduled\n2. Success\n3. Failure\n4. Delayed\n5. Cancelled\n");
                int status_choice = get_choice();
                
                switch (status_choice) {
                    case 1:
                        strcpy(buffer, "Scheduled");
                        break;
                    case 2:
                        strcpy(buffer, "Success");
                        break;
                    case 3:
                        strcpy(buffer, "Failure");
                        break;
                    case 4:
                        strcpy(buffer, "Delayed");
                        break;
                    case 5:
                        strcpy(buffer, "Cancelled");
                        break;
                    default:
                        printf("⚠ Invalid status choice. Defaulting to 'Scheduled'. ⚠\n");
                        strcpy(buffer, "Scheduled");
                }   
                            printf("\033[2J\033[H");
                            printf("=====================\n");
                            search_by_status(head, buffer);
                            search_running = 0;
                            break;
                           
                        case 7:
                            search_running = 0;
                            printf("\033[2J\033[H");
                            break;
                        default:
                            printf("⚠ Invalid Choice. ⚠\n");
                    }
                }
                break;
            }
            case 4:
                printf("\033[2J\033[H");
                printf("Enter search keyword: ");
                scanf("%s", buffer);
                printf("=====================\n");
                find_keyword(head, buffer);
                break;
            case 5: { // Updtate id
                printf("\033[2J\033[H");
                printf("Enter ID to update: ");
                scanf("%s", buffer);
                if (!valid_id(buffer)) {
                    printf("⚠ Invalid ID format. ID should be 6 alphanumeric characters. ⚠\n");
                    break;
                }
                rocket* cur = head;
                printf("\033[2J\033[H");
                while (cur && strcmp(cur->id, buffer) != 0) cur = cur->next;
                if (!cur) {
                    printf("Rocket with ID %s not found.\n", buffer);
                    break;
                }
                printf("Updating rocket %s. Leave field empty to keep current value.\n", buffer);
                char new_date[20], new_vehicle[50], new_mission[50], new_site[50], new_status[50];
                printf("Date (current: %s): ", cur->date); scanf("%s", new_date);
                printf("Vehicle (current: %s): ", cur->vehicle); scanf("%s", new_vehicle);
                if (!valid_date(new_date)) {
                    printf("⚠ Invalid date format. Date should be in YYYY-MM-DD format. ⚠\n");
                    break;
                }
                printf("Mission (current: %s): ", cur->mission); scanf("%s", new_mission);
                printf("Site (current: %s): ", cur->site); scanf("%s", new_site);
                printf("Status (current: %s): ", cur->status); scanf("%s", new_status);



                if (new_date[0]) { strncpy(cur->date, new_date, sizeof(cur->date)); cur->date[sizeof(cur->date)-1] = '\0'; }
                if (new_vehicle[0]) { strncpy(cur->vehicle, new_vehicle, sizeof(cur->vehicle)); cur->vehicle[sizeof(cur->vehicle)-1] = '\0'; }
                if (new_mission[0]) { strncpy(cur->mission, new_mission, sizeof(cur->mission)); cur->mission[sizeof(cur->mission)-1] = '\0'; }
                if (new_site[0]) { strncpy(cur->site, new_site, sizeof(cur->site)); cur->site[sizeof(cur->site)-1] = '\0'; }
                if (new_status[0]) {strncpy(cur->status, new_status, sizeof(cur->status)); cur->status[sizeof(cur->status)-1] = '\0'; }
                printf("Rocket %s updated.\n", buffer);
                break;
            }
            case 6: { // deletee id
                printf("\033[2J\033[H");
                printf("Enter ID to delete: ");
                scanf("%s", buffer);
                if (!valid_id(buffer)) {
                    printf("⚠ Invalid ID format. ID should be 6 alphanumeric characters. ⚠\n");
                    break;
                }
                rocket* cur = head;
                rocket* prev = NULL;
                while (cur && strcmp(cur->id, buffer) != 0) {
                    prev = cur;
                    cur = cur->next;
                }
                if (!cur) {
                    printf("Rocket with ID %s not found.\n", buffer);
                    break;
                }
                if (!prev) head = cur->next;
                else prev->next = cur->next;
                free(cur);
                printf("Rocket %s deleted.\n", buffer);
                break;
            }
            case 7: { // Range <start_date> <end_date> (not yet )
                char start[20], end[20];
                printf("\033[2J\033[H");
                printf("Enter start date (YYYY-MM-DD): ");
                scanf("%s", start);
                if (!valid_date(start)) {
                    printf("⚠ Invalid date format. Date should be in YYYY-MM-DD format. ⚠\n");
                    break;
                }
                printf("Enter end date (YYYY-MM-DD): ");
                scanf("%s", end);
                if (!valid_date(end)) {
                    printf("⚠ Invalid date format. Date should be in YYYY-MM-DD format. ⚠\n");
                    break;
                }
                printf("=====================\n");
                range_search(head, start, end);
                break;
            }
            case 8: { // Export file
                printf("\033[2J\033[H");
                printf("Enter filename to export to: ");
                scanf("%s", buffer);
                FILE *f = fopen(buffer, "w");
                if (!f) {
                    printf("⚠ Failed to open %s for writing. ⚠\n", buffer);
                    break;
                }
                rocket* cur = head;
                while (cur) {
                    // csv --  id,date,vehicle,mission,site,status
                    fprintf(f, "%s,%s,%s,%s,%s,%s\n",
                            cur->id, cur->date, cur->vehicle,
                            cur->mission, cur->site, cur->status);
                    cur = cur->next;
                }
                fclose(f);
                printf("Exported database to %s\n", buffer);
                break;
            }
            case 9:
                running = 0;
                printf("Bye bye !\n");
                break;
            default:
                printf("⚠ Invalid Choice. ⚠\n");
        }
    }

    // freee the memory
    rocket* current = head;
    while (current) {
        rocket* tmp = current;
        current = current->next;
        free(tmp);
    }
}
