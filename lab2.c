/* lab2.c
 * Jacob Reese Daniel
 * jrdnl
 * jrdnl0
 * ECE 2230 Fall 2025
 * MP2
 *
 *
 * Purpose: This serves the function with the "main" file where the user / file IO is input.
 *          Within the main function specifically, the linked list ADT interface and functionality
 *          is tested by performing many of the same tasks / actions as the IDS interface developed
 *          in MP1, however with the leverage of the new ADT being used within this project.
 *
 * Assumptions: N/A
 *
 * Bugs: N/A
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "llist.h"
#include "ids_support.h"

#define MAXLINE 256

int main(int argc, char *argv[])
{
    char line[MAXLINE];
    char command[MAXLINE];
    char junk[MAXLINE];
    int command_number;   // number found with command
    int token_count;
    llist_t *unsorted_list = NULL;  // Pointer to unsorted list
    llist_t *sorted_list = NULL;  // Pointer to sorted list

    if (argc != 1)
    {
        printf("Error with input paramters.  Usage: ./lab2\n");
        exit(1);
    }
    printf("Welcome to lab2.\n");
    printf("Sorted list: ALERT; LISTGEN x; LISTIP x; DELGEN x; DELIP x; SCANGEN x; PRINT\n");
    printf("Queue      : ADDREAR; RMFRONT; PRINTQ\n");
    printf("           : STATS; QUIT\n");

    // this list is sorted
    sorted_list = ids_create("List");

    // this list is unsorted and has no duplicates
    unsorted_list = ids_create("Queue");

    assert(sorted_list != NULL && "failed to construct the sorted list");
    assert(unsorted_list != NULL && "failed to construct the unsorted list");

    // remember fgets includes newline \n unless line too long
    while (fgets(line, MAXLINE, stdin) != NULL)
    {
        token_count = sscanf(line, "%s%d%s", command, &command_number, junk);
        if (token_count == 1 && strcmp(command, "ALERT") == 0)
        {
            ids_add(sorted_list);
        }
        else if (token_count == 2 && strcmp(command, "LISTGEN") == 0)
        {
            ids_list_gen(sorted_list, command_number);
        }
        else if (token_count == 2 && strcmp(command, "LISTIP") == 0)
        {
            ids_list_ip(sorted_list, command_number);
        }
        else if (token_count == 2 && strcmp(command, "DELGEN") == 0)
        {
            ids_remove_gen(sorted_list, command_number);
        }
        else if (token_count == 2 && strcmp(command, "DELIP") == 0)
        {
            ids_remove_ip(sorted_list, command_number);
        }
        else if (token_count == 2 && strcmp(command, "SCANGEN") == 0)
        {
            ids_scan(sorted_list, command_number);
        }
        else if (token_count == 1 && strcmp(command, "PRINT") == 0)
        {
            ids_print(sorted_list, "List");
        }
        else if (token_count == 1 && strcmp(command, "ADDREAR") == 0)
        {
            ids_add_rear(unsorted_list);
        }
        else if (token_count == 1 && strcmp(command, "RMFRONT") == 0)
        {
            ids_remove_front(unsorted_list);
        }
        else if (token_count == 1 && strcmp(command, "PRINTQ") == 0)
        {
            ids_print(unsorted_list, "Queue");
        }
        else if (token_count == 1 && strcmp(command, "STATS") == 0)
        {
            ids_stats(sorted_list, unsorted_list);
        }
        else if (token_count == 1 && strcmp(command, "QUIT") == 0)
        {
            ids_cleanup(sorted_list);
            ids_cleanup(unsorted_list);
            printf("Goodbye\n");
            break;
        }
        else
        {
            printf("# %s", line);
        }
    }
    exit(0);
}
