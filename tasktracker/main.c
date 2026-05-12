#include <stdio.h>
#include "functions.h"

int main() {
    int choice;

    loadTasks();

    do {
        printf("\n=====================================\n");
        printf("     Student Task Tracker System\n");
        printf("=====================================\n");
        printf("1. Add Task\n");
        printf("2. View All Tasks\n");
        printf("3. Update Task\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                viewTasks();
                break;
            case 3:
                updateTask();
                break;
            case 4:
                deleteTask();
                break;
            case 5:
                printf("\nExiting Program...\n");
                break;
            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}