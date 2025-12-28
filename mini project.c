#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"
#define MAX_STUDENTS 1000
#define SUBJECTS 5

struct Student {
    int  rollNo;
    char name[50];
    char department[30];
    float marks[SUBJECTS];   // 5 subjects
    float avg;               // per‑student average
    char grade;              // per‑student grade
    char dob[30];            // date of birth (login password)
    int  days_absent;
    int  yearOfJoining;      // for search by year
};

/* Function declarations */
void addStudent();
void displayAll();
void searchStudent();
void updateStudent();
void deleteStudent();

void sortAndShow();                 // sort by avg/name
void averageMarksPerDepartment();   // department average
void showDepartmentSyllabus();      // syllabus by department
void calculateAttendance();         // attendance by roll
void loginAndShowDetails();         // username=name, password=dob
void searchByYearOfJoining();       // search by joining year

/* new enhancements */
void topPerformersPerDepartment();
void failListByDepartment();
void attendanceWarnings();
void exportReport();

char  calculateGrade(float avg);
float calculateAverage(float marks[]);
void  loadAll(struct Student arr[], int *n);
void  saveAll(struct Student arr[], int n);
int   rollExists(int roll);

/* ------------------- MAIN ------------------- */
int main() {
    int choice;

    do {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1.  Add Student Record\n");
        printf("2.  Display All Records\n");
        printf("3.  Search by Roll Number\n");
        printf("4.  Update Record\n");
        printf("5.  Delete Record\n");
        printf("6.  Sort and Show (Average Marks / Name)\n");
        printf("7.  Average Marks per Department\n");
        printf("8.  Show Department Syllabus\n");
        printf("9.  Attendance Calculation (by Roll)\n");
        printf("10. Login (Name + DOB) and Show Details\n");
        printf("11. Search by Year of Joining\n");
        printf("12. Top 3 Performers per Department\n");
        printf("13. Fail List (by Department)\n");
        printf("14. Attendance Warnings (< 75%%)\n");
        printf("15. Export Report to report.txt\n");
        printf("0.  Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:  addStudent(); break;
            case 2:  displayAll(); break;
            case 3:  searchStudent(); break;
            case 4:  updateStudent(); break;
            case 5:  deleteStudent(); break;
            case 6:  sortAndShow(); break;
            case 7:  averageMarksPerDepartment(); break;
            case 8:  showDepartmentSyllabus(); break;
            case 9:  calculateAttendance(); break;
            case 10: loginAndShowDetails(); break;
            case 11: searchByYearOfJoining(); break;
            case 12: topPerformersPerDepartment(); break;
            case 13: failListByDepartment(); break;
            case 14: attendanceWarnings(); break;
            case 15: exportReport(); break;
            case 0:  printf("Exiting...\n"); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

/* -------- Utility: load all records into array -------- */
void loadAll(struct Student arr[], int *n) {
    FILE *fp = fopen(FILE_NAME, "rb");
    *n = 0;
    if (fp == NULL) return; // file not exist yet

    while (fread(&arr[*n], sizeof(struct Student), 1, fp) == 1) {
        (*n)++;
        if (*n >= MAX_STUDENTS) break;
    }
    fclose(fp);
}

/* -------- Utility: save all records from array -------- */
void saveAll(struct Student arr[], int n) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fwrite(&arr[i], sizeof(struct Student), 1, fp);
    }
    fclose(fp);
}

/* -------- Utility: check duplicate roll number -------- */
int rollExists(int roll) {
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) return 0;

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* -------- Helper: average and grade -------- */
float calculateAverage(float marks[]) {
    float sum = 0;
    for (int i = 0; i < SUBJECTS; i++)
        sum += marks[i];
    return sum / SUBJECTS;
}

char calculateGrade(float avg) {
    if (avg >= 90) return 'S';
    else if (avg >= 80) return 'A';
    else if (avg >= 70) return 'B';
    else if (avg >= 60) return 'C';
    else if (avg >= 50) return 'D';
    else return 'F';
}

/* ------------------- addStudent ------------------- */
void addStudent() {
    FILE *fp;
    struct Student s;

    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n--- Add Student ---\n");
    printf("Enter Roll No: ");
    scanf("%d", &s.rollNo);
    getchar();

    if (s.rollNo <= 0) {
        printf("Invalid roll number! Must be > 0.\n");
        fclose(fp);
        return;
    }

    if (rollExists(s.rollNo)) {
        printf("Error: Roll number already exists. Use a unique roll number.\n");
        fclose(fp);
        return;
    }

    printf("Enter Name (username): ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter Department: ");
    fgets(s.department, sizeof(s.department), stdin);
    s.department[strcspn(s.department, "\n")] = '\0';

    printf("Enter Year of Joining (e.g., 2023): ");
    scanf("%d", &s.yearOfJoining);
    getchar();

    printf("Enter marks of %d subjects :\n", SUBJECTS);
    for (int i = 0; i < SUBJECTS; i++) {
        printf("Subject %d: ", i + 1);
        scanf("%f", &s.marks[i]);
        if (s.marks[i] < 0 || s.marks[i] > 100) {
            printf("Invalid marks! Must be 0–100.\n");
            fclose(fp);
            return;
        }
    }
    getchar();

    s.avg   = calculateAverage(s.marks);
    s.grade = calculateGrade(s.avg);

    printf("Enter Date of Birth (DD-MM-YYYY) (password): ");
    fgets(s.dob, sizeof(s.dob), stdin);
    s.dob[strcspn(s.dob, "\n")] = '\0';

    printf("Enter how many days absent: ");
    scanf("%d", &s.days_absent);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);

    printf("Student record added successfully.\n");
}

/* ------------------- displayAll ------------------- */
void displayAll() {
    FILE *fp;
    struct Student s;

    fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records available (file not found).\n");
        return;
    }

    printf("\n--- All Student Records ---\n");
    printf("%-6s %-20s %-10s %-4s %-4s %-12s %-8s %-4s %-4s %-4s %-4s %-4s %-4s\n",
           "Roll", "Name", "Dept", "Avg", "Grd",
           "DOB", "Absent", "YJ", "M1", "M2", "M3", "M4", "M5");
    printf("------------------------------------------------------------------------------------------------------\n");

    int found = 0;
    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        printf("%-6d %-20s %-10s %-4.1f %-4c %-12s %-8d %-4d",
               s.rollNo, s.name, s.department, s.avg, s.grade,
               s.dob, s.days_absent, s.yearOfJoining);
        for (int i = 0; i < SUBJECTS; i++)
            printf(" %-4.0f", s.marks[i]);
        printf("\n");
        found = 1;
    }

    if (!found) {
        printf("No records available.\n");
    }

    fclose(fp);
}

/* ------------------- searchStudent (by roll) ------------------- */
void searchStudent() {
    FILE *fp;
    struct Student s;
    int roll, found = 0;

    printf("\n--- Search Student by Roll No ---\n");
    printf("Enter Roll No to search: ");
    scanf("%d", &roll);

    fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records available (file not found).\n");
        return;
    }

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            printf("\nRecord found:\n");
            printf("Roll No      : %d\n", s.rollNo);
            printf("Name         : %s\n", s.name);
            printf("Department   : %s\n", s.department);
            printf("Year Joining : %d\n", s.yearOfJoining);
            printf("Marks        : ");
            for (int i = 0; i < SUBJECTS; i++)
                printf("%.0f ", s.marks[i]);
            printf("\nAverage      : %.2f\n", s.avg);
            printf("Grade        : %c\n", s.grade);
            printf("Date of Birth: %s\n", s.dob);
            printf("Days Absent  : %d\n", s.days_absent);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Record not found.\n");
    }

    fclose(fp);
}

/* ------------------- updateStudent ------------------- */
void updateStudent() {
    struct Student arr[MAX_STUDENTS];
    int n, roll, found = 0;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records to update.\n");
        return;
    }

    printf("\n--- Update Student ---\n");
    printf("Enter Roll No to update: ");
    scanf("%d", &roll);
    getchar();

    for (int i = 0; i < n; i++) {
        if (arr[i].rollNo == roll) {
            found = 1;
            printf("Current Name       : %s\n", arr[i].name);
            printf("Current Department : %s\n", arr[i].department);
            printf("Current Year Join  : %d\n", arr[i].yearOfJoining);
            printf("Current Average    : %.2f\n", arr[i].avg);
            printf("Current Grade      : %c\n", arr[i].grade);
            printf("Current DOB        : %s\n", arr[i].dob);
            printf("Current Absent     : %d\n", arr[i].days_absent);

            printf("\nEnter new Name: ");
            fgets(arr[i].name, sizeof(arr[i].name), stdin);
            arr[i].name[strcspn(arr[i].name, "\n")] = '\0';

            printf("Enter new Department: ");
            fgets(arr[i].department, sizeof(arr[i].department), stdin);
            arr[i].department[strcspn(arr[i].department, "\n")] = '\0';

            printf("Enter new Year of Joining: ");
            scanf("%d", &arr[i].yearOfJoining);
            getchar();

            printf("Enter new marks of %d subjects :\n", SUBJECTS);
            for (int j = 0; j < SUBJECTS; j++) {
                printf("Subject %d: ", j + 1);
                scanf("%f", &arr[i].marks[j]);
                if (arr[i].marks[j] < 0 || arr[i].marks[j] > 100) {
                    printf("Invalid marks! Keeping old marks.\n");
                }
            }
            getchar();
            arr[i].avg   = calculateAverage(arr[i].marks);
            arr[i].grade = calculateGrade(arr[i].avg);

            printf("Enter new Date of Birth: ");
            fgets(arr[i].dob, sizeof(arr[i].dob), stdin);
            arr[i].dob[strcspn(arr[i].dob, "\n")] = '\0';

            printf("Enter new Days Absent: ");
            scanf("%d", &arr[i].days_absent);

            break;
        }
    }

    if (found) {
        saveAll(arr, n);
        printf("Record updated successfully.\n");
    } else {
        printf("Record with Roll No %d not found.\n", roll);
    }
}

/* ------------------- deleteStudent ------------------- */
void deleteStudent() {
    struct Student arr[MAX_STUDENTS];
    int n, roll, found = 0;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records to delete.\n");
        return;
    }

    printf("\n--- Delete Student ---\n");
    printf("Enter Roll No to delete: ");
    scanf("%d", &roll);

    int j = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].rollNo == roll) {
            found = 1; // skip
        } else {
            arr[j++] = arr[i];
        }
    }

    if (found) {
        saveAll(arr, j);
        printf("Record deleted successfully.\n");
    } else {
        printf("Record with Roll No %d not found.\n", roll);
    }
}

/* ------------------- sortAndShow ------------------- */
int compareByMarks(const void *a, const void *b) {
    float m1 = ((const struct Student*)a)->avg;
    float m2 = ((const struct Student*)b)->avg;
    if (m1 < m2) return -1;
    if (m1 > m2) return 1;
    return 0;
}

int compareByName(const void *a, const void *b) {
    return strcmp(((const struct Student*)a)->name,
                  ((const struct Student*)b)->name);
}

void sortAndShow() {
    struct Student arr[MAX_STUDENTS];
    int n, ch;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records to sort.\n");
        return;
    }

    printf("\n--- Sort and Show ---\n");
    printf("1. Sort by Average Marks\n");
    printf("2. Sort by Name\n");
    printf("Enter your choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
        qsort(arr, n, sizeof(struct Student), compareByMarks);
        printf("\nSorted by Average Marks (ascending):\n");
    } else if (ch == 2) {
        qsort(arr, n, sizeof(struct Student), compareByName);
        printf("\nSorted by Name (A-Z):\n");
    } else {
        printf("Invalid choice.\n");
        return;
    }

    printf("%-6s %-20s %-10s %-4s %-4s %-4s\n",
           "Roll", "Name", "Dept", "Avg", "Grd", "YJ");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-6d %-20s %-10s %-4.1f %-4c %-4d\n",
               arr[i].rollNo, arr[i].name, arr[i].department,
               arr[i].avg, arr[i].grade, arr[i].yearOfJoining);
    }
}

/* ------------------- averageMarksPerDepartment ------------------- */
void averageMarksPerDepartment() {
    struct Student arr[MAX_STUDENTS];
    int n;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    char dept[30];
    printf("\n--- Average Marks per Department ---\n");
    printf("Enter Department name: ");
    fgets(dept, sizeof(dept), stdin);
    dept[strcspn(dept, "\n")] = '\0';

    float sum = 0;
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].department, dept) == 0) {
            sum += arr[i].avg;
            count++;
        }
    }

    if (count == 0) {
        printf("No students found in department: %s\n", dept);
    } else {
        printf("Department average (based on %d students) in %s = %.2f\n",
               count, dept, sum / count);
    }
}

/* ------------------- showDepartmentSyllabus ------------------- */
void showDepartmentSyllabus() {
    char dept[30];
    printf("\n--- Department Syllabus ---\n");
    printf("Enter Department (e.g., CSE, ECE, IT): ");
    fgets(dept, sizeof(dept), stdin);
    dept[strcspn(dept, "\n")] = '\0';
    printf("\nSyllabus for %s:\n", dept);
    if (strcasecmp(dept, "CSE") == 0) {
        printf("- Programming in C\n- Data Structures\n- DBMS\n- Operating Systems\n");
    } else if (strcasecmp(dept, "IT") == 0) {
        printf("- Web Technologies\n- Database Management\n- Networks\n- Software Engineering\n");
    } else if (strcasecmp(dept, "ECE") == 0) {
        printf("- Circuit Theory\n- Digital Electronics\n- Communication Systems\n- Microprocessors\n");
    } else {
        printf("- Basic Mathematics\n- Core department subjects\n- Electives and lab courses\n");
    }
}


/* ------------------- calculateAttendance ------------------- */
void calculateAttendance() {
    struct Student arr[MAX_STUDENTS];
    int n, roll;
    const int total_days = 100;  // assume 100 working days

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    printf("\n--- Attendance Calculation ---\n");
    printf("Enter Roll No: ");
    scanf("%d", &roll);

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].rollNo == roll) {
            found = 1;
            int absent = arr[i].days_absent;
            int present = total_days - absent;
            if (present < 0) present = 0;
            float attendance = (present * 100.0f) / total_days;
            printf("Roll No   : %d\n", arr[i].rollNo);
            printf("Name      : %s\n", arr[i].name);
            printf("Total Days: %d\n", total_days);
            printf("Absent    : %d\n", absent);
            printf("Attendance: %.2f%%\n", attendance);
            break;
        }
    }

    if (!found) {
        printf("Record not found.\n");
    }
}

/* ------------------- loginAndShowDetails ------------------- */
void loginAndShowDetails() {
    struct Student arr[MAX_STUDENTS];
    int n;
    char uname[50], pwd[30];
    int found = 0;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    printf("\n--- Student Login ---\n");
    printf("Username (Name): ");
    fgets(uname, sizeof(uname), stdin);
    uname[strcspn(uname, "\n")] = '\0';

    printf("Password (DOB): ");
    fgets(pwd, sizeof(pwd), stdin);
    pwd[strcspn(pwd, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].name, uname) == 0 &&
            strcmp(arr[i].dob, pwd) == 0) {
            found = 1;
            printf("\nLogin successful. Your details:\n");
            printf("Roll No      : %d\n", arr[i].rollNo);
            printf("Name         : %s\n", arr[i].name);
            printf("Department   : %s\n", arr[i].department);
            printf("Year Joining : %d\n", arr[i].yearOfJoining);
            printf("Marks        : ");
            for (int k = 0; k < SUBJECTS; k++)
                printf("%.0f ", arr[i].marks[k]);
            printf("\nAverage      : %.2f\n", arr[i].avg);
            printf("Grade        : %c\n", arr[i].grade);
            printf("Date of Birth: %s\n", arr[i].dob);
            printf("Days Absent  : %d\n", arr[i].days_absent);
            break;
        }
    }

    if (!found) {
        printf("Invalid username or password.\n");
    }
}

/* ------------------- searchByYearOfJoining ------------------- */
void searchByYearOfJoining() {
    struct Student arr[MAX_STUDENTS];
    int n, year, found = 0;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    printf("\n--- Search by Year of Joining ---\n");
    printf("Enter Year: ");
    scanf("%d", &year);
    getchar();

    for (int i = 0; i < n; i++) {
        if (arr[i].yearOfJoining == year) {
            if (!found) {
                printf("\nStudents who joined in %d:\n", year);
                printf("%-6s %-20s %-10s %-4s %-4s\n", "Roll", "Name", "Dept", "Avg", "Grd");
            }
            printf("%-6d %-20s %-10s %-4.1f %-4c\n",
                   arr[i].rollNo, arr[i].name, arr[i].department,
                   arr[i].avg, arr[i].grade);
            found = 1;
        }
    }

    if (!found) {
        printf("No students found for year %d.\n", year);
    }
}

/* ------------------- topPerformersPerDepartment ------------------- */
void topPerformersPerDepartment() {
    struct Student arr[MAX_STUDENTS];
    int n;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    char dept[30];
    printf("\n--- Top 3 Performers per Department ---\n");
    printf("Enter Department name: ");
    fgets(dept, sizeof(dept), stdin);
    dept[strcspn(dept, "\n")] = '\0';

    struct Student deptArr[MAX_STUDENTS];
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].department, dept) == 0) {
            deptArr[count++] = arr[i];
        }
    }

    if (count == 0) {
        printf("No students found in department: %s\n", dept);
        return;
    }

    // sort by avg descending
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (deptArr[j].avg > deptArr[i].avg) {
                struct Student temp = deptArr[i];
                deptArr[i] = deptArr[j];
                deptArr[j] = temp;
            }
        }
    }

    int top = (count < 3) ? count : 3;
    printf("\nTop %d performers in %s:\n", top, dept);
    printf("%-6s %-20s %-10s %-4s %-4s\n",
           "Roll", "Name", "Dept", "Avg", "Grd");
    for (int i = 0; i < top; i++) {
        printf("%-6d %-20s %-10s %-4.1f %-4c\n",
               deptArr[i].rollNo, deptArr[i].name,
               deptArr[i].department, deptArr[i].avg, deptArr[i].grade);
    }
}

/* ------------------- failListByDepartment ------------------- */
void failListByDepartment() {
    struct Student arr[MAX_STUDENTS];
    int n;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    char dept[30];
    float threshold;

    printf("\n--- Fail List (by Department) ---\n");
    printf("Enter Department name: ");
    fgets(dept, sizeof(dept), stdin);
    dept[strcspn(dept, "\n")] = '\0';

    printf("Enter average threshold (e.g., 40): ");
    scanf("%f", &threshold);
    getchar();

    int found = 0;
    printf("\nStudents in %s with Grade F or average < %.2f:\n", dept, threshold);
    printf("%-6s %-20s %-10s %-4s %-4s\n",
           "Roll", "Name", "Dept", "Avg", "Grd");

    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].department, dept) == 0 &&
           (arr[i].grade == 'F' || arr[i].avg < threshold)) {
            printf("%-6d %-20s %-10s %-4.1f %-4c\n",
                   arr[i].rollNo, arr[i].name, arr[i].department,
                   arr[i].avg, arr[i].grade);
            found = 1;
        }
    }

    if (!found) {
        printf("No failing students found for this department and threshold.\n");
    }
}

/* ------------------- attendanceWarnings ------------------- */
void attendanceWarnings() {
    struct Student arr[MAX_STUDENTS];
    int n;
    const int total_days = 100;
    float limit = 75.0f;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    printf("\n--- Attendance Warnings (< %.2f%%) ---\n", limit);
    printf("%-6s %-20s %-10s %-10s\n", "Roll", "Name", "Dept", "Attendance");
    int found = 0;

    for (int i = 0; i < n; i++) {
        int present = total_days - arr[i].days_absent;
        if (present < 0) present = 0;
        float attendance = (present * 100.0f) / total_days;

        if (attendance < limit) {
            printf("%-6d %-20s %-10s %-9.2f%%\n",
                   arr[i].rollNo, arr[i].name,
                   arr[i].department, attendance);
            found = 1;
        }
    }

    if (!found) {
        printf("No students below %.2f%% attendance.\n", limit);
    }
}

/* ------------------- exportReport ------------------- */
void exportReport() {
    struct Student arr[MAX_STUDENTS];
    int n;

    loadAll(arr, &n);
    if (n == 0) {
        printf("No records available.\n");
        return;
    }

    FILE *rp = fopen("report.txt", "w");
    if (rp == NULL) {
        printf("Error creating report file!\n");
        return;
    }

    fprintf(rp, "STUDENT REPORT\n");
    fprintf(rp, "==============\n\n");

    for (int i = 0; i < n; i++) {
        fprintf(rp, "Roll No      : %d\n", arr[i].rollNo);
        fprintf(rp, "Name         : %s\n", arr[i].name);
        fprintf(rp, "Department   : %s\n", arr[i].department);
        fprintf(rp, "Year Joining : %d\n", arr[i].yearOfJoining);
        fprintf(rp, "Marks        : ");
        for (int j = 0; j < SUBJECTS; j++)
            fprintf(rp, "%.0f ", arr[i].marks[j]);
        fprintf(rp, "\nAverage      : %.2f\n", arr[i].avg);
        fprintf(rp, "Grade        : %c\n", arr[i].grade);
        fprintf(rp, "DOB          : %s\n", arr[i].dob);
        fprintf(rp, "Days Absent  : %d\n", arr[i].days_absent);
        fprintf(rp, "--------------------------------------------\n");
    }

    fclose(rp);
    printf("Report exported successfully to report.txt\n");
}
