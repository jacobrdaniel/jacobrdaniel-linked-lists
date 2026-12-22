/* datatypes.h 
 * Jacob Reese Daniel
 * jrdnl
 * jrdnl0
 * ECE 2230 Fall 2025
 * MP2
 * 
 * Purpose: This is the header file which defines the aler_t struct type as well as the data_t type which
 *          serves as an alias / alternate nomenclature for this struct when interacting with the linked
 *          list data type.
 *
 * Assumptions: N/A
 *
 * Bugs: N/A
 */

typedef struct alert_tag 
{
    int generator_id;   // ID of component generating alert
    int signature_id;   // ID of detection rule
    int revision_id;    // revision number of detection rule
    int dest_ip_addr;   // IP address of destination
    int src_ip_addr;    // IP address of source 
    int dest_port_num;  // port number at destination
    int src_port_num;   // port number at source host
    int timestamp;      // time in seconds alert received
} 
alert_t;

/* the list ADT works on alert data of this type */
typedef alert_t data_t;

