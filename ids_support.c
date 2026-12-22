/* ids_support.c
 * Jacob Reese Daniel
 * jrdnl
 * jrdnl0
 * ECE 2230 Fall 2025
 * MP2
 *
 * Purpose: This file serves as the implementation of the IDS library when
 *          used with the linked list library developed for MP2. It is very
 *          similar to the MP1 interface, but leverages the linked list
 *          ADT.
 *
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

/* ==== PRIVATE FUNCTIONS FOR USE IN IDS_SUPPORT.C ONLY ==== */
void ids_record_fill(alert_t *rec);
void ids_print_alert_rec(alert_t *rec);


/* ids_compare_genid is required by the list ADT for sorted lists.
 *
 * This function returns
 *     1 if rec_a should be closer to the front than rec_b,
 *    -1 if rec_b is to be considered closer to the front, and
 *     0 if the records are equal for sorting.
 *
 * For the alert data we want to sort from lowest ID up, so
 * closer to the front means a smaller ID.
 *
 * The function expects pointers to two record structures, and it is an error
 * if either is NULL
 *
 * THIS FUNCTION SHOULD NOT BE CHANGED
 */
int ids_compare_genid(const alert_t *rec_a, const alert_t *rec_b)
{
    assert(rec_a != NULL && rec_b != NULL);
    if (rec_a->generator_id < rec_b->generator_id)
        return 1;
    else if (rec_a->generator_id > rec_b->generator_id)
        return -1;
    else
        return 0;
}

/* ids_match_destip is used with llist_elem_find.
 *
 * This function returns
 *     0 if the records have the same destination IP address.
 *     1 if the destination IP addresses are not equal
 *
 * The function expects pointers to two record structures, and it is an error
 * if either is NULL
 *
 * THIS FUNCTION SHOULD NOT BE CHANGED
 */
int ids_match_destip(const alert_t *rec_a, const alert_t *rec_b)
{
    assert(rec_a != NULL && rec_b != NULL);
    if (rec_a->dest_ip_addr == rec_b->dest_ip_addr)
        return 0;
    else
        return 1;
}

/* 
 * Purpose: Print one of the alert record lists
 *
 * Inputs:
 *          list_ptr: A pointer to either sorted or unsorted list.
 *          type_of_list: A charter string that must be either "List" or "Queue".
 *
 * Outputs:
 *          Prints the list in the format required for grading.
 */
void ids_print(llist_t *list_ptr, const char *list_type)
{
    assert(strcmp(list_type, "List")==0 || strcmp(list_type, "Queue")==0);
    int num_in_list = llist_entries(list_ptr);
    int index;

    if (num_in_list == 0)
    {
        printf("%s is empty\n", list_type);
    }
    else
    {
        printf("%s contains %d record%s\n", list_type, num_in_list, num_in_list==1 ? "." : "s.");
    }

    for (index = 0; index < num_in_list; index++)
    {
        printf("%d: ", index+1);
        alert_t *rec_ptr = llist_access(list_ptr, index);
        ids_print_alert_rec(rec_ptr);
    }
    printf("\n");
}


/*
 * Purpose: This function adds an alert record to the rear of the list. The list
 *          is unsorted, and it does not have any limits on the maximum size of the list.
 * 
 * Inputs:
 *          list_ptr: The linked list who is to have data appended.
 * 
 * Outputs:
 *          This function returns void but does edit the contents of list_ptr. 
 * 
*/
void ids_add_rear(llist_t * list_ptr)
{
    alert_t * new_ptr = (alert_t *)calloc(1, sizeof(alert_t));
    ids_record_fill(new_ptr);

    int new_idx;
    llist_elem_find(list_ptr, new_ptr, &new_idx, ids_match_destip);

    if(new_idx == -1)
    {
        llist_insert(list_ptr, new_ptr, LLPOSITION_BACK);
        printf("Appended %d onto queue\n", new_ptr->dest_ip_addr);
    }
    else
    {
        alert_t * RemovedData = llist_remove(list_ptr, new_idx);
        free(RemovedData);
        RemovedData = NULL;

        llist_insert(list_ptr, new_ptr, LLPOSITION_BACK);
        printf("Appended %d onto queue and removed old copy\n", new_ptr->dest_ip_addr);
    }

}



/*
 * Purpose: This function removes the alert record at the front of the queue.  The
 *          queue is unsorted, and there is no limit on the maximum size of the list.
 *
 * Inputs:
 *         list_ptr: Pointer to the linked list whose contents are to be edited.
 * 
 * Outputs:
 *          This function returns void, but does edit the linked list input by removing the head
 *          of the list itself.
 * 
 */
void ids_remove_front(llist_t *list_ptr)
{
    alert_t *rec_ptr = llist_remove(list_ptr, LLPOSITION_FRONT);

    if (rec_ptr != NULL)
    {
        printf("Deleted front with IP addr: %d\n", rec_ptr->dest_ip_addr);
        free(rec_ptr);
        rec_ptr = NULL;
    }
    else
    {
        printf("Queue empty, did not remove\n");
    }
}

/* 
 * Purpose: This creates a list and it can be either a sorted or unsorted list.
 *          If the list is unsorted, a comparison function is not needed.
 *
 * Inputs:
 *          list_type: A character string which must be either "List" or "Queue"
 *
 * Outputs:
 *          This function returns a pointer to the newly constructed linked list.
 * 
 */
llist_t *ids_create(const char *list_type)
{
    assert(strcmp(list_type, "List")==0 || strcmp(list_type, "Queue")==0);
    if (strcmp(list_type, "List") == 0)
    {
        return llist_construct(ids_compare_genid);
    }
    else if (strcmp(list_type, "Queue") == 0)
    {
        return llist_construct(NULL);
    }
    else
    {
        printf("ERROR, invalid list type %s\n", list_type);
        exit(1);
    }
}

/*
 * Purpose: This function adds an alert to the sorted list. If the new alert
 *          has the same generator ID as one or more of the alerts in the list,
 *          them the new alert is placed after all the existing alerts with the same ID.
 * 
 * Inputs:
 *          list_ptr: Pointer to the linked list who is to have a new alert inserted.
 * 
 * Outputs:
 *          This function returns void, but DOES edit the contents of the linked list input to the function.
 * 
*/
void ids_add(llist_t *list_ptr)
{
    alert_t *new_ptr = (alert_t *)calloc(1, sizeof(alert_t));
    ids_record_fill(new_ptr);
    llist_insert_sorted(list_ptr, new_ptr);
    // after the alert is added you must print
    printf("Inserted %d into list\n", new_ptr->generator_id);
}

 /*
  * Purpose: This function prints all alerts with the matching generator ID in the sorted list.
  *          Print all matching alerts, and after the last print the number found.
  *
  * Inputs:
  *         list_ptr: Pointer to the linked list structure whose contents are to be iterated through and displayed.
  *         gen_id:   The generator ID whose value is to be compared to the alert records accessed through the linked list.
  * 
  * Outputs:
  *         This function returns void, but DOES print to stdout the alert_t types accessed which meet the criteria
  *         explained above.
 */
void ids_list_gen(llist_t *list_ptr, int gen_id)
{
    int count = 0;

    alert_t * current_alert;
    for(int i = 0; i < llist_entries(list_ptr); i++)
    {
        current_alert = llist_access(list_ptr, i);
        if(current_alert->generator_id == gen_id)
        {
            ids_print_alert_rec(current_alert);
            count++;
        }

    }


    if (count > 0)
    {
        printf("Found %d alerts matching generator %d\n", count, gen_id);
    }
    else
    {
        printf("Did not find alert: %d\n", gen_id);
    }
}

 /*
  * Purpose: This function prints all alerts with the matching dest_ip_addr in the sorted list.
  *          Print all matching alerts, and after iterating through the list print the 
  *          total number found.
  * 
  * Inputs:
  *         list_ptr: Pointer to the linked list structure whose contents are to be iterated through and displayed.
  *         dest_ip:  The number to compare the alert records' dest_ip_addr to in order to determine which alerts are displayed.
  * 
  * Outputs:
  *         This function returns void, but DOES print to stdout the alert_t types accessed which meet the criteria 
  *         explained above.
 */
void ids_list_ip(llist_t *list_ptr, int dest_ip)
{
    int count = 0;

    alert_t * current_alert;
    for(int i = 0; i < llist_entries(list_ptr); i++)
    {
        current_alert = llist_access(list_ptr, i);
        if(current_alert->dest_ip_addr == dest_ip)
        {
            ids_print_alert_rec(current_alert);
            count++;
        }
    }

    if (count > 0)
    {
        printf("Found %d alerts matching IP %d\n", count, dest_ip);
    }
    else
    {
        printf("Did not find destination IP: %d\n", dest_ip);
    }
}

/*
 * Purpose: This functioin removes all alerts from the sorted linked list with the matching generator id.
 *
 * Inputs
 *          list_ptr: Pointer to the linked list structure whose contents are to be searched and edited by this function.
 *          gen_id:   The generator ID number which determines the alert records to be removed.
 *
 * Outputs
 *          This function returns void, however, it CAN edit the contents of list_ptr.
 *
*/
void ids_remove_gen(llist_t * list_ptr, int gen_id)
{
    int count = 0;

    data_t * dummy_data = (data_t *)calloc(1, sizeof(data_t));
    dummy_data->generator_id = gen_id;

    int last_index = 0;

    while(1)
    {
        data_t * FoundData = llist_elem_find(list_ptr, dummy_data, &last_index, ids_compare_genid);
        if(FoundData == NULL || last_index == -1)
        {
            break;
        }
        else
        {
            data_t * TrashCopy = llist_remove(list_ptr, last_index);
            free(TrashCopy);
            TrashCopy = NULL;

            count++;
        }
    }

    free(dummy_data);
    dummy_data = NULL;

    if (count > 0)
    {
        printf("Removed %d alerts matching generator %d\n", count, gen_id);
    }
    else
    {
        printf("Did not remove alert with generator: %d\n", gen_id);
    }
}


/*
 * Purpose: This function removes all alert_t types with a linked list which have a dest_ip_addr
 *          equal to the input of dest_ip
 *
 * Inputs
 *         list_ptr: Pointer the linked list structure whose contents are to be edited.
 *         dest_ip:  The IP address to be compared to the records within list_ptr to determine which will be removed.
 *
 * Outputs
 *         This function returns void, but does edit the contents of list_ptr by removing all of the data_t
 *         structures which are liable to be removed.
 *
*/
void ids_remove_ip(llist_t * list_ptr, int dest_ip)
{
    int count = 0;

    data_t * dummy_data = (data_t *)calloc(1, sizeof(data_t));
    dummy_data->dest_ip_addr = dest_ip;

    int last_index = 0;

    while(1)
    {
        data_t * FoundData = llist_elem_find(list_ptr, dummy_data, &last_index, ids_match_destip);
        if(FoundData == NULL || last_index == -1)
        {
            break;
        }
        else
        {
            data_t * TrashCopy = llist_remove(list_ptr, last_index);
            free(TrashCopy);
            TrashCopy = NULL;

            count++;
        }

    }

    free(dummy_data);
    dummy_data = NULL;


    if (count > 0)
    {
        printf("Removed %d alerts matching IP %d\n", count, dest_ip);
    }
    else
    {
        printf("Did not remove alert with IP : %d\n", dest_ip);
    }
}

/*
 * Purpose: This scans a linked list for any generator IDs with a threshold number of occurences. 
 *          For each generator ID with a number of occurences >= threshold, the specific generator
 *          ID is printed along with the number of alerts which share that ID. Afterwards, the total
 *          number of "groups" of these alerts are printed.
 * 
 * Inputs:
 *          list_ptr: Pointer to the linked list whose contents are to be scanned by the function.
 *          thresh:   The threshold amount of alerts with a shared generator ID for these alerts to be
 *                    classified as a "group".
 * 
 * Outputs:
 *          This function retuns void, but DOES print to stdout information regarding the list itself.
 * 
*/
void ids_scan(llist_t *list_ptr, int thresh)
{

    int GroupSize   = 0;
    int * GenGroups = (int *)calloc(GroupSize, sizeof(int));

    for(int i = 0; i < llist_entries(list_ptr); i++)
    {
        int currentID  = llist_access(list_ptr, i)->generator_id;
        int UniqueFlag = 1;
        int IDCount = 0;

        for(int k = 0; k < llist_entries(list_ptr); k++) IDCount += (currentID == llist_access(list_ptr, k)->generator_id) ? 1 : 0;

        for(int j = 0; j < GroupSize; j++)
        {
            if(GenGroups[j] == currentID)
            {
                UniqueFlag = 0;
                break;
            }
        }

        if(UniqueFlag == 1 && IDCount >= thresh)
        {
            GroupSize ++;
            GenGroups = (int *)realloc(GenGroups, GroupSize * sizeof(int));
            GenGroups[GroupSize - 1] = currentID;
            printf("A set with generator %d has %d alerts\n", currentID, IDCount);
        }
    }


    if (GroupSize > 0)
    {
        printf("Scan found %d sets\n", GroupSize);
    }
    else
    {
        printf("Scan found no alerts with >= %d matches\n", thresh);
    }

    free(GenGroups);
    GenGroups = NULL;
}


/*
 * Purpose: This function takes a pointer to two linked lists
 *          and prints the number of items in each list.
 * 
 * Inputs:
 *          sorted:    A pointer to a sorted linked list whose length is to be displayed.
 *          unsorted:  A pointed to an unsorted linked list whose length is to be displayed.
 * 
 * Outputs:
 *          This function returns void but DOES print to stdout information regarding the
 *          linked lists input to the function itself.
 * 
*/
void ids_stats(llist_t *sorted, llist_t *unsorted)
{
    // get the number in list and size of the list
    int num_in_sorted_list = llist_entries(sorted);
    int num_in_unsorted_list = llist_entries(unsorted);
    printf("Number records in list: %d, queue size: %d\n", num_in_sorted_list, num_in_unsorted_list);
}

/*
 * Purpose: This function frees the memory for either a sorted or an unsorted linked list.
 * 
 * Inputs:
 *          list_ptr: Pointer to the linked list whose memory is to be freed and recycled back to dynamic memory.
 * 
 * Outputs:
 *          This function returns void but DOES free the memory at the address referenced by the argued pointer. 
 * 
*/
void ids_cleanup(llist_t *list_ptr)
{
    llist_destruct(list_ptr);
}


/*
 * Purpose: Prompts the user for alert record input starting with the generator ID.
 *          The input is not checked for errors but will default to an acceptable value
 *          if the input is incorrect or missing.
 * 
 * Inputs:
 *          rec: Pointer to the alert_t struct whose data is to be "filled" by 
 *               the corresponding user inputs.
 * 
 * Outputs:
 *          This function returns void but DOES edit the contents of rec.
 * 
 * 
*/
void ids_record_fill(alert_t *rec)
{
    char line[MAXLINE];
    assert(rec != NULL);

    printf("Generator component:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->generator_id);
    printf("Signature:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->signature_id);
    printf("Revision:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->revision_id);
    printf("Dest IP address:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->dest_ip_addr);
    printf("Source IP address:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->src_ip_addr);
    printf("Destination port number:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->dest_port_num);
    printf("Source port number:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->src_port_num);
    printf("Time:");
    fgets(line, MAXLINE, stdin);
    sscanf(line, "%d", &rec->timestamp);
    printf("\n");
}

/* print the information for a particular alert record
 *
 * Input is a pointer to a record, and no entries are changed.
 *
 * Do not change any of these lines and grading depends on this
 * format.
 */
void ids_print_alert_rec(alert_t *rec)
{
    assert(rec != NULL);
    printf("[%d:%d:%d] (gen, sig, rev): ", rec->generator_id, rec->signature_id,
           rec->revision_id);
    printf("Dest IP: %d, Src: %d, Dest port: %d,", rec->dest_ip_addr,
           rec->src_ip_addr, rec->dest_port_num);
    printf(" Src: %d, Time: %d\n", rec->src_port_num, rec->timestamp);
}
