#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define MAX 100

typedef struct {
    int id;
    char taskName[100];
    char deadline[20];
    char priority[20];
} Task;

/* Global variables */
extern Task tasks[MAX];
extern int count;

/* File Handling */
void saveTasks();
void loadTasks();

/* Sorting */
int priorityValue(char priority[]);
void swap(Task *a, Task *b);
int partition(int low, int high);
void quickSort(int low, int high);

/* Task Operations */
void addTask();
void viewTasks();
void updateTask();
void deleteTask();

#endif