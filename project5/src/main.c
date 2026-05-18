#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>
#include "patient.h"

int open_db(sqlite3 **db, const char *db_path) {
    int rc = sqlite3_open(db_path, db);
    if (rc) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(*db));
        return 1;
    }
    printf("Database opened successfully.\n");
    return 0;
}

void close_db(sqlite3 *db) {
    sqlite3_close(db);
    printf("Database closed.\n");
}

void show_menu() {
    printf("\n========== PATIENT MANAGEMENT SYSTEM ==========\n");
    printf("1. Show all patients\n");
    printf("2. Find patient by ID\n");
    printf("3. Find patients by last name (LIKE template)\n");
    printf("4. Find patients by department\n");
    printf("5. Add new patient\n");
    printf("6. Delete patient by ID\n");
    printf("7. Add photo for patient\n");
    printf("8. Save patient photo to file\n");
    printf("9. Demo AUTOCOMMIT (insert 3 patients one by one)\n");
    printf("10. Demo TRANSACTION (commit and rollback)\n");
    printf("0. Exit\n");
    printf("==============================================\n");
    printf("Your choice: ");
}

void select_all_patients(sqlite3 *db) {
    const char *sql = "SELECT id, last_name, first_name, diagnosis, department FROM Patient;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        printf("SELECT error: %s\n", sqlite3_errmsg(db));
        return;
    }
    printf("\n--- All patients ---\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("ID: %d | %s %s | %s | Dept: %d\n",
            sqlite3_column_int(stmt, 0),
            sqlite3_column_text(stmt, 1),
            sqlite3_column_text(stmt, 2),
            sqlite3_column_text(stmt, 3),
            sqlite3_column_int(stmt, 4));
    }
    sqlite3_finalize(stmt);
}

void select_by_id(sqlite3 *db) {
    int id;
    printf("Enter patient ID: ");
    scanf("%d", &id);
    const char *sql = "SELECT id, last_name, first_name, patronymic, diagnosis, department, phone FROM Patient WHERE id = ?;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        printf("Prepare error: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("\nID: %d\n", sqlite3_column_int(stmt, 0));
        printf("Name: %s %s %s\n", sqlite3_column_text(stmt, 1), sqlite3_column_text(stmt, 2), sqlite3_column_text(stmt, 3));
        printf("Diagnosis: %s\n", sqlite3_column_text(stmt, 4));
        printf("Department: %d\n", sqlite3_column_int(stmt, 5));
        printf("Phone: %s\n", sqlite3_column_text(stmt, 6));
    } else {
        printf("Patient with ID %d not found.\n", id);
    }
    sqlite3_finalize(stmt);
}

void select_by_template(sqlite3 *db) {
    char fragment[50];
    printf("Enter last name fragment: ");
    scanf("%s", fragment);
    char sql[256];
    snprintf(sql, sizeof(sql), "SELECT id, last_name, first_name, diagnosis FROM Patient WHERE last_name LIKE '%%%s%%';", fragment);
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        printf("SELECT error: %s\n", sqlite3_errmsg(db));
        return;
    }
    printf("\n--- Patients matching '%s' ---\n", fragment);
    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("ID: %d | %s %s | %s\n",
            sqlite3_column_int(stmt, 0),
            sqlite3_column_text(stmt, 1),
            sqlite3_column_text(stmt, 2),
            sqlite3_column_text(stmt, 3));
        found = 1;
    }
    if (!found) printf("No patients found.\n");
    sqlite3_finalize(stmt);
}

void select_by_department(sqlite3 *db) {
    int dept;
    printf("Enter department number: ");
    scanf("%d", &dept);
    const char *sql = "SELECT id, last_name, first_name, diagnosis FROM Patient WHERE department = ?;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        printf("SELECT error: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, dept);
    printf("\n--- Patients in department %d ---\n", dept);
    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("ID: %d | %s %s | %s\n",
            sqlite3_column_int(stmt, 0),
            sqlite3_column_text(stmt, 1),
            sqlite3_column_text(stmt, 2),
            sqlite3_column_text(stmt, 3));
        found = 1;
    }
    if (!found) printf("No patients in this department.\n");
    sqlite3_finalize(stmt);
}

void insert_patient(sqlite3 *db) {
    char last[50], first[50], patronymic[50], gender[10], nationality[30], birth[20], phone[20], diagnosis[100], blood[10];
    int height, weight, dept;
    
    printf("Enter last name: "); scanf("%s", last);
    printf("Enter first name: "); scanf("%s", first);
    printf("Enter patronymic: "); scanf("%s", patronymic);
    printf("Enter gender (M/F): "); scanf("%s", gender);
    printf("Enter nationality: "); scanf("%s", nationality);
    printf("Enter height (cm): "); scanf("%d", &height);
    printf("Enter weight (kg): "); scanf("%d", &weight);
    printf("Enter birth date (YYYY-MM-DD): "); scanf("%s", birth);
    printf("Enter phone: "); scanf("%s", phone);
    printf("Enter diagnosis: "); scanf("%s", diagnosis);
    printf("Enter blood group: "); scanf("%s", blood);
    printf("Enter department: "); scanf("%d", &dept);
    
    const char *sql = "INSERT INTO Patient (last_name, first_name, patronymic, gender, nationality, height, weight, birth_date, phone, diagnosis, blood_group, department) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        printf("Prepare error: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_text(stmt, 1, last, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, first, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, patronymic, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, gender, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, nationality, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 6, height);
    sqlite3_bind_int(stmt, 7, weight);
    sqlite3_bind_text(stmt, 8, birth, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 9, phone, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 10, diagnosis, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 11, blood, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 12, dept);
    
    if (sqlite3_step(stmt) == SQLITE_DONE)
        printf("Patient inserted successfully.\n");
    else
        printf("Insert failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
}

void delete_patient(sqlite3 *db) {
    int id;
    printf("Enter patient ID to delete: ");
    scanf("%d", &id);
    
    // First delete photo if exists
    const char *del_photo = "DELETE FROM Photo WHERE patient_id = ?;";
    sqlite3_stmt *stmt_photo;
    sqlite3_prepare_v2(db, del_photo, -1, &stmt_photo, 0);
    sqlite3_bind_int(stmt_photo, 1, id);
    sqlite3_step(stmt_photo);
    sqlite3_finalize(stmt_photo);
    
    // Then delete patient
    const char *sql = "DELETE FROM Patient WHERE id = ?;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    sqlite3_bind_int(stmt, 1, id);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    printf("Patient with ID %d deleted (if existed).\n", id);
}

void insert_photo(sqlite3 *db) {
    int patient_id;
    printf("Enter patient ID to add photo: ");
    scanf("%d", &patient_id);
    
    // Check if patient exists
    sqlite3_stmt *check;
    sqlite3_prepare_v2(db, "SELECT id FROM Patient WHERE id = ?;", -1, &check, 0);
    sqlite3_bind_int(check, 1, patient_id);
    if (sqlite3_step(check) != SQLITE_ROW) {
        printf("Patient not found.\n");
        sqlite3_finalize(check);
        return;
    }
    sqlite3_finalize(check);
    
    // Create a small dummy photo (in real app, read from file)
    const char dummy_photo[] = "DUMMY_PHOTO_DATA_FOR_PATIENT";
    
    const char *sql = "INSERT INTO Photo (patient_id, photo) VALUES (?, ?);";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    sqlite3_bind_int(stmt, 1, patient_id);
    sqlite3_bind_blob(stmt, 2, dummy_photo, sizeof(dummy_photo), SQLITE_STATIC);
    
    if (sqlite3_step(stmt) == SQLITE_DONE)
        printf("Photo added for patient ID %d\n", patient_id);
    else
        printf("Failed to add photo: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
}

void save_photo_to_file(sqlite3 *db) {
    int patient_id;
    printf("Enter patient ID to extract photo: ");
    scanf("%d", &patient_id);
    
    const char *sql = "SELECT photo FROM Photo WHERE patient_id = ? LIMIT 1;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    sqlite3_bind_int(stmt, 1, patient_id);
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const void *photo = sqlite3_column_blob(stmt, 0);
        int size = sqlite3_column_bytes(stmt, 0);
        
        char filename[100];
        snprintf(filename, sizeof(filename), "patient_%d_photo.jpg", patient_id);
        FILE *f = fopen(filename, "wb");
        if (f) {
            fwrite(photo, 1, size, f);
            fclose(f);
            printf("Photo saved to %s (%d bytes)\n", filename, size);
        } else {
            printf("Failed to create file.\n");
        }
    } else {
        printf("No photo found for patient ID %d\n", patient_id);
    }
    sqlite3_finalize(stmt);
}

void demo_autocommit(sqlite3 *db) {
    printf("\n=== AUTOCOMMIT DEMO ===\n");
    printf("Each INSERT is committed immediately.\n\n");
    
    for (int i = 1; i <= 3; i++) {
        char sql[256];
        snprintf(sql, sizeof(sql), "INSERT INTO Patient (last_name, first_name, diagnosis, department) VALUES ('Auto%02d', 'Demo', 'Autocommit Test', 99);", i);
        int rc = sqlite3_exec(db, sql, 0, 0, 0);
        printf("Insert Auto%02d: %s\n", i, rc == SQLITE_OK ? "COMMITTED" : "FAILED");
    }
    printf("\nAutocommit demo completed. 3 records added.\n");
}

void demo_transaction(sqlite3 *db) {
    printf("\n=== TRANSACTION DEMO ===\n");
    
    // Successful transaction
    printf("\n1. Successful transaction (COMMIT):\n");
    sqlite3_exec(db, "BEGIN TRANSACTION;", 0, 0, 0);
    sqlite3_exec(db, "INSERT INTO Patient (last_name, first_name, department) VALUES ('TransA', 'Success', 88);", 0, 0, 0);
    sqlite3_exec(db, "INSERT INTO Patient (last_name, first_name, department) VALUES ('TransB', 'Success', 88);", 0, 0, 0);
    sqlite3_exec(db, "COMMIT;", 0, 0, 0);
    printf("Transaction committed. 2 records added.\n");
    
    // Rollback transaction
    printf("\n2. Rollback transaction (ROLLBACK):\n");
    sqlite3_exec(db, "BEGIN TRANSACTION;", 0, 0, 0);
    sqlite3_exec(db, "INSERT INTO Patient (last_name, first_name, department) VALUES ('RollX', 'WillBeRolled', 77);", 0, 0, 0);
    sqlite3_exec(db, "INSERT INTO Patient (last_name, first_name, department) VALUES ('RollY', 'WillBeRolled', 77);", 0, 0, 0);
    sqlite3_exec(db, "ROLLBACK;", 0, 0, 0);
    printf("Transaction rolled back. No records were added.\n");
}

int main() {
    sqlite3 *db;
    if (open_db(&db, "data/hospital.db") != 0) {
        printf("Failed to open database. Make sure data/hospital.db exists.\n");
        return 1;
    }
    
    int choice;
    do {
        show_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: select_all_patients(db); break;
            case 2: select_by_id(db); break;
            case 3: select_by_template(db); break;
            case 4: select_by_department(db); break;
            case 5: insert_patient(db); break;
            case 6: delete_patient(db); break;
            case 7: insert_photo(db); break;
            case 8: save_photo_to_file(db); break;
            case 9: demo_autocommit(db); break;
            case 10: demo_transaction(db); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    
    close_db(db);
    return 0;
}
