#ifndef PATIENT_H
#define PATIENT_H

#include <sqlite3.h>

int open_db(sqlite3 **db, const char *db_path);
void close_db(sqlite3 *db);
void show_menu();
void select_all_patients(sqlite3 *db);
void select_by_id(sqlite3 *db);
void select_by_template(sqlite3 *db);
void select_by_department(sqlite3 *db);
void insert_patient(sqlite3 *db);
void delete_patient(sqlite3 *db);
void insert_photo(sqlite3 *db);
void save_photo_to_file(sqlite3 *db);
void demo_autocommit(sqlite3 *db);
void demo_transaction(sqlite3 *db);

#endif
