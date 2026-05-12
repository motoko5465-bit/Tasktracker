#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

/* Global variables */
Task tasks[MAX];
int count = 0;

/* FILE HANDLING */
void saveTasks() {
    FILE *fp = fopen("tasks.txt", "w");

    if (fp == NULL) {
        printf("Error saving file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%s\n",
                tasks[i].id,
                tasks[i].taskName,
                tasks[i].deadline,
                tasks[i].priority);
    }

    fclose(fp);
}

void loadTasks() {
    FILE *fp = fopen("tasks.txt", "r");

    if (fp == NULL) {
        return;
    }

    while (count < MAX &&
           fscanf(fp, "%d|%99[^|]|%19[^|]|%19[^\n]\n",
                  &tasks[count].id,
                  tasks[count].taskName,
                  tasks[count].deadline,
                  tasks[count].priority) == 4) {
        count++;
    }

    fclose(fp);
}

/* QUICK SORT BY PRIORITY */
int priorityValue(char priority[]) {
    if (strcmp(priority, "High") == 0)
        return 1;
    else if (strcmp(priority, "Medium") == 0)
        return 2;
    else
        return 3;
}

void swap(Task *a, Task *b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int low, int high) {
    int pivot = priorityValue(tasks[high].priority);
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (priorityValue(tasks[j].priority) < pivot) {
            i++;
            swap(&tasks[i], &tasks[j]);
        }
    }

    swap(&tasks[i + 1], &tasks[high]);
    return i + 1;
}

void quickSort(int low, int high) {
    if (low < high) {
        int pi = partition(low, high);
        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}

/* ADD TASK */
void addTask() {
    if (count >= MAX) {
        printf("\nTask list is full!\n");
        return;
    }

    printf("\n-----------------------------------\n");
    getchar();

    printf("Enter Task Name: ");
    fgets(tasks[count].taskName, sizeof(tasks[count].taskName), stdin);
    tasks[count].taskName[strcspn(tasks[count].taskName, "\n")] = '\0';

    printf("Enter Deadline (MM/DD/YYYY): ");
    fgets(tasks[count].deadline, sizeof(tasks[count].deadline), stdin);
    tasks[count].deadline[strcspn(tasks[count].deadline, "\n")] = '\0';

    printf("Set Priority (High/Medium/Low): ");
    fgets(tasks[count].priority, sizeof(tasks[count].priority), stdin);
    tasks[count].priority[strcspn(tasks[count].priority, "\n")] = '\0';

    tasks[count].id = count + 1;
    count++;

    saveTasks();

    printf("\nTask saved successfully!\n");
}

/* VIEW TASKS */
void viewTasks() {
    if (count == 0) {
        printf("\nNo tasks available.\n");
        return;
    }

    quickSort(0, count - 1);

    for (int i = 0; i < count; i++) {
        tasks[i].id = i + 1;
    }

    printf("\n---------------- TASK LIST ----------------\n");
    printf("%-5s %-20s %-15s %-10s\n",
           "NO", "TASK NAME", "DEADLINE", "PRIORITY");

    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-15s %-10s\n",
               tasks[i].id,
               tasks[i].taskName,
               tasks[i].deadline,
               tasks[i].priority);
    }
}

/* UPDATE TASK */
void updateTask() {
    int num, choice;

    viewTasks();

    if (count == 0)
        return;

    printf("\nEnter Task Number to Update: ");
    scanf("%d", &num);

    if (num < 1 || num > count) {
        printf("Invalid task number!\n");
        return;
    }

    printf("\n1. Edit Task Name\n");
    printf("2. Edit Deadline\n");
    printf("3. Edit Priority\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    getchar();

    switch (choice) {
        case 1:
            printf("Enter New Task Name: ");
            fgets(tasks[num - 1].taskName,
                  sizeof(tasks[num - 1].taskName), stdin);
            tasks[num - 1].taskName[
                strcspn(tasks[num - 1].taskName, "\n")] = '\0';
            break;

        case 2:
            printf("Enter New Deadline: ");
            fgets(tasks[num - 1].deadline,
                  sizeof(tasks[num - 1].deadline), stdin);
            tasks[num - 1].deadline[
                strcspn(tasks[num - 1].deadline, "\n")] = '\0';
            break;

        case 3:
            printf("Enter New Priority: ");
            fgets(tasks[num - 1].priority,
                  sizeof(tasks[num - 1].priority), stdin);
            tasks[num - 1].priority[
                strcspn(tasks[num - 1].priority, "\n")] = '\0';
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    saveTasks();

    printf("\nTask updated successfully!\n");
}

/* DELETE TASK */
void deleteTask() {
    int num;

    viewTasks();

    if (count == 0)
        return;

    printf("\nEnter Task Number to Delete: ");
    scanf("%d", &num);

    if (num < 1 || num > count) {
        printf("Invalid task number!\n");
        return;
    }

    for (int i = num - 1; i < count - 1; i++) {
        tasks[i] = tasks[i + 1];
    }

    count--;

    for (int i = 0; i < count; i++) {
        tasks[i].id = i + 1;
    }

    saveTasks();

    printf("\nTask deleted successfully!\n");
}