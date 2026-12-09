#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
 
#define MAX 100
 
typedef struct {
   int emp_no;
   char name[50];
   char designation[50];
   char department[50];
   int is_active;
} Employee;
 
typedef struct {
   int emp_no;
   int record_idx;
} IndexEntry;
 
Employee dataFile[MAX];
IndexEntry indexTable[MAX];
int totalRecords = 0;
int indexCount = 0;
 
int caseInsensitiveCompare(const char *s1, const char *s2) {
   while (*s1 && *s2) {
       if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2)) {
           return (tolower((unsigned char)*s1) - tolower((unsigned char)*s2));
       }
       s1++;
       s2++;
   }
   return (tolower((unsigned char)*s1) - tolower((unsigned char)*s2));
}
 
void insertIntoIndexTable(int emp_no, int record_idx) {
   int i = indexCount - 1;
   while (i >= 0 && indexTable[i].emp_no > emp_no) {
       indexTable[i + 1] = indexTable[i];
       i--;
   }
   indexTable[i + 1].emp_no = emp_no;
   indexTable[i + 1].record_idx = record_idx;
   indexCount++;
}
 
int searchIndex(int emp_no) {
   int low = 0, high = indexCount - 1;
   while (low <= high) {
       int mid = low + (high - low) / 2;
       if (indexTable[mid].emp_no == emp_no) {
           return mid;
       } else if (indexTable[mid].emp_no < emp_no) {
           low = mid + 1;
       } else {
           high = mid - 1;
       }
   }
   return -1;
}
 
void addEmployee() {
   if (totalRecords >= MAX) {
       printf("Store full! Cannot add more.\n");
       return;
   }
 
   int emp_no;
   printf("\nEnter Employee Number (emp-no): ");
   if (scanf("%d", &emp_no) != 1) return;
 
   if (searchIndex(emp_no) != -1) {
       printf("Error: Employee with emp-no %d already exists!\n", emp_no);
       return;
   }
 
   Employee emp;
   emp.emp_no = emp_no;
 
   printf("Enter Name: ");
   scanf(" %[^\n]", emp.name);
   printf("Enter Designation: ");
   scanf(" %[^\n]", emp.designation);
   printf("Enter Department: ");
   scanf(" %[^\n]", emp.department);
   emp.is_active = 1;
 
   dataFile[totalRecords] = emp;
   insertIntoIndexTable(emp.emp_no, totalRecords);
   totalRecords++;
 
   printf("Employee added and indexed successfully.\n");
}
 
void searchEmployee() {
   int emp_no;
   printf("\nEnter emp-no to search: ");
   if (scanf("%d", &emp_no) != 1) return;
 
   int idxPos = searchIndex(emp_no);
   if (idxPos == -1) {
       printf("Employee with emp-no %d not found.\n", emp_no);
       return;
   }
 
   int recPos = indexTable[idxPos].record_idx;
   Employee emp = dataFile[recPos];
 
   printf("\n--- Employee Found ---\n");
   printf("Emp No      : %d\n", emp.emp_no);
   printf("Name        : %s\n", emp.name);
   printf("Designation : %s\n", emp.designation);
   printf("Department  : %s\n", emp.department);
}
 
void removeEmployee() {
   int emp_no;
   printf("\nEnter emp-no to remove: ");
   if (scanf("%d", &emp_no) != 1) return;
 
   int idxPos = searchIndex(emp_no);
   if (idxPos == -1) {
       printf("Employee with emp-no %d not found.\n", emp_no);
       return;
   }
 
   int recPos = indexTable[idxPos].record_idx;
   dataFile[recPos].is_active = 0;
 
   for (int i = idxPos; i < indexCount - 1; i++) {
       indexTable[i] = indexTable[i + 1];
   }
   indexCount--;
 
   printf("Employee with emp-no %d removed successfully.\n", emp_no);
}
 
void displayByDepartment() {
   char dept[50];
   printf("\nEnter Department name: ");
   scanf(" %[^\n]", dept);
 
   int found = 0;
   printf("\n%-10s %-25s %-20s %-15s\n", "Emp No", "Name", "Designation", "Department");
   printf("----------------------------------------------------------------------\n");
 
   for (int i = 0; i < indexCount; i++) {
       int recPos = indexTable[i].record_idx;
       if (dataFile[recPos].is_active && caseInsensitiveCompare(dataFile[recPos].department, dept) == 0) {
           printf("%-10d %-25s %-20s %-15s\n",
                  dataFile[recPos].emp_no,
                  dataFile[recPos].name,
                  dataFile[recPos].designation,
                  dataFile[recPos].department);
           found = 1;
       }
   }
 
   if (!found) {
       printf("No active employees found in department: %s\n", dept);
   }
}
 
int main() {
 
   int choice;
 
   while (1) {
       printf("\n======= EMPLOYEE INDEXED RECORD SYSTEM =======\n");
       printf("1. Add Employee\n");
       printf("2. Search Employee by emp-no\n");
       printf("3. Remove Employee by emp-no\n");
       printf("4. Display Employees by Department\n");
       printf("5. Exit\n");
       printf("Enter choice (1-5): ");
 
       if (scanf("%d", &choice) != 1) {
           printf("Invalid input! Goodbye!\n");
           break;
       }
 
       switch (choice) {
           case 1:
               addEmployee();
               break;
           case 2:
               searchEmployee();
               break;
           case 3:
               removeEmployee();
               break;
           case 4:
               displayByDepartment();
               break;
           case 5:
               printf("Exiting system. Goodbye!\n");
               return 0;
           default:
               printf("Invalid choice! Enter 1-5.\n");
       }
   }
 
   return 0;
}
