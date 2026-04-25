/* ============================================================
   gantt.h  -  Shared definitions for the Gantt Chart program
   Group AG  |  Assignment 2  |  Comp 10050
   ============================================================

   This header file is included at the top of ALL three source
   files: main.c, recursive_check.c, print_gantt_chart.c

   WHY THIS FILE EXISTS:
   ─────────────────────
   The three .c files share several things:
     - constants like MAX_TASKS and NUM_MONTHS
     - the Gantt_Task struct definition
     - the extern declaration of the global tasks[] array
     - function prototypes so each file knows what the others provide

   Without this header, when VS Code (or the compiler) opens
   recursive_check.c or print_gantt_chart.c on their own, it
   has no idea what MAX_TASKS, NUM_MONTHS, tasks[], or
   Gantt_Task are — causing "identifier is undefined" errors.

   The #ifndef / #define / #endif block at the top and bottom
   is called an "include guard". It prevents this file from
   being pasted in twice if it gets #included more than once
   in the same compilation unit, which would cause duplicate
   definition errors.

   ============================================================ */

#ifndef GANTT_H      /* if GANTT_H has not been defined yet...  */
#define GANTT_H      /* define it now (just as a flag)          */
                     /* next time this file is included, the    */
                     /* #ifndef is false and the whole file is  */
                     /* skipped — preventing duplicates         */


/* ── Standard library headers ───────────────────────────────
   Included here once so all three .c files have access to
   printf, scanf, strcmp etc. without each needing to repeat
   these lines.
*/
#include <stdio.h>   /* printf, scanf, getchar                  */
#include <stdlib.h>  /* system() for screen clear               */
#include <string.h>  /* strcmp, strcpy, strstr, memset          */


/* ── Platform screen-clear macro ────────────────────────────
   Picks the right terminal clear command for the OS at
   compile time. WIN32 is defined automatically on Windows.
*/
#ifdef WIN32
#define CLEAR_SCREEN (system("cls"))
#else
#define CLEAR_SCREEN (system("clear"))
#endif


/* ── Constants ───────────────────────────────────────────────
   #define creates a simple text substitution.
   Everywhere the compiler sees MAX_TASKS it replaces it with 10.
   Defined here so all files agree on the same values.
*/
#define MAX_TASKS  10   /* maximum number of tasks supported    */
#define NUM_MONTHS 12   /* months in a year = columns in chart  */


/* ── Month enum ──────────────────────────────────────────────
   prev_year = 0 is a dummy so jan = 1, feb = 2 ... dec = 12.
   This lets us write "jan" in the task data instead of "1".
*/
enum month { prev_year, jan, feb, mar, apr, may, jun,
             jul, aug, sep, oct, nov, dec };


/* ── Gantt_Task struct ───────────────────────────────────────
   One instance of this struct = one row in the Gantt chart.
   Defined here so all three files know its shape.
*/
struct Gantt_Task {
    char name[32];               /* task name (max 31 chars + '\0') */
    int  start_month;            /* 1 = Jan, 12 = Dec               */
    int  end_month;              /* inclusive end month             */
    int  number_dependencies;    /* how many deps this task has     */
    int  dependencies_index[10]; /* 0-based indices into tasks[]    */
};


/* ── extern declaration of the global tasks[] array ─────────
   "extern" means: "this array EXISTS somewhere (in main.c),
   but I'm just telling you about it here so you can use it."
   It does NOT create a second copy of the array — it just
   lets the compiler know the array exists when compiling the
   other files.
   The actual definition (with the data) stays in main.c.
*/
extern struct Gantt_Task tasks[MAX_TASKS];


/* ── Function prototypes ─────────────────────────────────────
   Tell the compiler the name, return type, and parameter types
   of every function across all three files.
   This way each file can call functions defined in another file
   without the compiler complaining they don't exist.
*/
void print_gantt(int number_tasks);
void dependencies(int check_index);
void recursive_check(int index, int a[MAX_TASKS], int *flag);


#endif /* GANTT_H — end of include guard */