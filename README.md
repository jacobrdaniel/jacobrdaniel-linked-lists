# Linked Lists in C

A doubly linked list library in C, used to build a small manager for network intrusion alerts. Written for ECE 2230 at Clemson University (Fall 2025).

## Features

- Insert, remove and access items by position, from either end or the middle
- Sorted insertion and searching with a comparison function you supply
- An alert manager that keeps a list sorted by generator ID and a first-in, first-out queue with no duplicate destinations

## Build and run

You need Linux with GCC and Make.

```sh
git clone https://github.com/jacobrdaniel/jacobrdaniel-linked-lists.git
cd jacobrdaniel-linked-lists
make
./lab2 < testinput   # run the sample commands
./lab2               # or type your own
```

An alert has eight numbers: generator ID, signature ID, revision, destination IP, source IP, destination port, source port and time. `ALERT` and `ADDREAR` ask for them one per line. IP addresses are plain integers here.

| Command | What it does |
|---|---|
| `ALERT` | Add an alert to the sorted list |
| `LISTGEN x`, `LISTIP x` | Show alerts from generator `x` or to destination IP `x` |
| `DELGEN x`, `DELIP x` | Delete those alerts |
| `SCANGEN x` | Show generators that have at least `x` alerts |
| `PRINT` | Print the sorted list |
| `ADDREAR` | Add an alert to the back of the queue, replacing any with the same destination IP |
| `RMFRONT` | Remove the alert at the front of the queue |
| `PRINTQ` | Print the queue |
| `STATS` | Show the size of the list and the queue |
| `QUIT` | Free all memory and exit |

## Using the library

```c
#include <stdio.h>
#include <stdlib.h>
#include "llist.h"

static int by_generator(const data_t *a, const data_t *b)
{
    if (a->generator_id == b->generator_id) return 0;
    return a->generator_id < b->generator_id ? 1 : -1;   /* 1 puts a first */
}

int main(void)
{
    llist_t *list = llist_construct(by_generator);

    int ids[] = {45, 12, 27};
    for (int i = 0; i < 3; i++)
    {
        data_t *alert = calloc(1, sizeof(data_t));
        alert->generator_id = ids[i];
        llist_insert_sorted(list, alert);
    }

    printf("%d\n", llist_access(list, LLPOSITION_FRONT)->generator_id);   /* 12 */

    free(llist_remove(list, LLPOSITION_BACK));   /* the caller frees removed items */
    llist_destruct(list);                        /* frees everything still in the list */
    return 0;
}
```

To store something other than alerts, change `data_t` in [datatypes.h](datatypes.h). The full interface is in [llist.h](llist.h).

## Tests

```sh
sh run.sh       # run the 20 test cases
perl check.pl   # compare the results with the expected output
sh valrun.sh    # run the same cases under Valgrind
make clean      # remove the output files and the built program
```

## Files

| File | Contents |
|---|---|
| `llist.c`, `llist.h` | The linked list library |
| `ids_support.c`, `ids_support.h`, `datatypes.h` | The alert manager and its records |
| `lab2.c` | The command-line program |
| `driver.c` | A short example provided by the course |
| `testinput`, `expectedoutput`, `tests/` | Test cases and expected output, mostly from the course |
| `run.sh`, `check.pl`, `valrun.sh` | Test scripts |

My [sorting project](https://github.com/jacobrdaniel/jacobrdaniel-sorting-algorithms) builds on this list.

## License

[MIT](LICENSE)
