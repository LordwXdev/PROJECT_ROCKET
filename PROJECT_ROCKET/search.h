#ifndef SEARCH_H
#define SEARCH_H

#include "rocket.h"

void search_by_id(rocket* head, const char* id);
void search_by_date(rocket* head, const char* date);
void search_by_vehicle(rocket* head, const char* vehicle);
void search_by_mission(rocket* head, const char* mission);
void search_by_site(rocket* head, const char* site);
void search_by_status(rocket* head, const char* status);
void find_keyword(rocket* head, const char* keyword);
void range_search(rocket* head, const char* start_date, const char* end_date);

#endif