/* ============================================================
   print_gantt_chart.c  -  Gantt Chart Printer
   Group AG  |  Assignment 2  |  Comp 10050
   ============================================================
   gantt.h gives this file access to MAX_TASKS, NUM_MONTHS,
   the Gantt_Task struct, the tasks[] extern, and all standard
   library headers — so VS Code and the compiler both understand
   every identifier used in this file.
*/
#include "gantt.h"

/*

   Every row looks like this:

   Task_name_here___________|  January |  February|  March  | ... | 1 2 3   |
   ^                         ^          ^                           ^
   32 chars (task name)      10 chars   10 chars per month         18 chars
                             per month  column                     (dependencies)

   Each month cell is exactly 10 characters wide:
     "  XXXXX  |"  — task is active this month
     "         |"  — task is not active this month

   The dashed separator line is printed before each task row
   and once more after the last task to close the table.

   This file uses:
     - tasks[]     global array defined in main.c
     - NUM_MONTHS  constant defined in main.c (= 12)
   Both are available because this file is #included into
   main.c, not compiled separately. */


/* ── Month name array ─────────────────────────────────────────
   Stores the display name for each of the 12 months.
   Index 0 = January, index 11 = December.
   Each string is manually padded with leading spaces so that
   when printed with %-9s (left-aligned, 9 wide) the name sits
   neatly centred inside its 10-character column (9 chars + "|").

   ROW_WIDTH breakdown:
     32  — task name column
      1  — separator "|" after task name
     10  — each month column (9 chars + "|") x 12 months = 120
     19  — dependencies column (18 chars + "|")
   Total: 32 + 1 + 120 + 19 = 172
   ──────────────────────────────────────────────────────────── */

/*
   FIX: Moved ROW_WIDTH out as a named constant so the dash-line
   loop is self-documenting and easy to adjust.
*/
#define ROW_WIDTH 172

const char* month_names[NUM_MONTHS] = {
    " January ",   /* 9 chars — January   is 7, padded to 9 */
    " February",   /* 9 chars — February  is 8, padded to 9 */
    "  March  ",   /* 9 chars — March     is 5, padded to 9 */
    "  April  ",   /* 9 chars — April     is 5, padded to 9 */
    "   May   ",   /* 9 chars — May       is 3, padded to 9 */
    "   June  ",   /* 9 chars — June      is 4, padded to 9 */
    "   July  ",   /* 9 chars — July      is 4, padded to 9 */
    "  August ",   /* 9 chars — August    is 6, padded to 9 */
    "September",   /* 9 chars — September is 9, fits exactly */
    " October ",   /* 9 chars — October   is 7, padded to 9 */
    " November",   /* 9 chars — November  is 8, padded to 9 */
    " December"    /* 9 chars — December  is 8, padded to 9 */
};


/* ── print_gantt ──────────────────────────────────────────────
   Parameter:
     number_tasks — how many tasks to display (1–MAX_TASKS).Why the flag is passed by pointer
                    Passed in from main() as num_tasks so we
                    only draw the rows that actually exist.
   ──────────────────────────────────────────────────────────── */
void print_gantt(int number_tasks)
{
    /* ── Header row ─────────────────────────────────────────
       Print the top row of the table:
         "Task" label | month names across | "Dependencies"

       %-32s means: print the string left-aligned ('-'),
                    padded to exactly 32 characters wide.
       This matches the width of the task name column below.
    */
    printf("\n\n%-32s|", "Task");

    /*
       Loop through all 12 months and print each name.
       %-9s: left-aligned, 9 characters wide.
       The "|" after it acts as the column border.
       Together "%-9s|" = 10 characters per column.
    */
    for (int i = 0; i < NUM_MONTHS; i++)
    {
        printf("%-9s|", month_names[i]);
    }

    /*
       Print the Dependencies header at the end.
       %-18s: left-aligned, 18 characters wide, then "|".
    */
    printf("%-18s|\n", "   Dependencies");


    /* ── Task rows ──────────────────────────────────────────
       Loop once per task. For each task we:
         1. Print a dashed separator line
         2. Print the task name
         3. Print blank cells for months before the task starts
         4. Print XXXXX cells for months the task is active
         5. Print blank cells for months after the task ends
         6. Print the dependency numbers
    */
    for (int i = 0; i < number_tasks; i++)
    {
        /* ── Step 1: Dashed separator line ─────────────────
           Print ROW_WIDTH dashes to visually separate rows.
           ROW_WIDTH is defined above based on actual column
           widths so this always spans the full table.
        */
        for (int k = 0; k < ROW_WIDTH; k++)
        {
            printf("-");
        }
        printf("\n");

        /* ── Step 2: Task name ──────────────────────────────
           %-32s: left-aligned, exactly 32 chars wide.
           If the name is shorter than 32 chars, spaces are
           added on the right to pad it out.
           The "|" after is the border between name and months.
        */
        printf("%-32s|", tasks[i].name);

        /* ── Step 3: Blank cells BEFORE the task starts ────
           tasks[i].start_month is 1-based (January = 1).
           The loop runs from 0 up to start_month-1, so it
           prints one blank cell for each month before the
           task begins.

           Example: start_month = 3 (March)
             j=0 (Jan): print blank
             j=1 (Feb): print blank
             loop ends before j=2 (Mar) — task starts here
        */
        for (int j = 0; j < tasks[i].start_month - 1; j++)
        {
            printf("         |");   /* 9 spaces + "|" = 10 chars */
        }

        /* ── Step 4: XXXXX cells for the task duration ─────
           Loop from start_month-1 to end_month-1 (both
           inclusive). The -1 converts from 1-based month
           numbers to 0-based loop indices.
        */
        for (int j = tasks[i].start_month - 1; j <= tasks[i].end_month - 1; j++)
        {
            printf("  XXXXX  |");   /* 2 spaces + XXXXX + 2 spaces + "|" = 10 chars */
        }

        /* ── Step 5: Blank cells AFTER the task ends ───────
           Loop from end_month to NUM_MONTHS-1 (0-based).
           tasks[i].end_month is 1-based, and since we don't
           subtract 1, the loop naturally starts at the month
           AFTER the last active month.
        */
        for (int j = tasks[i].end_month; j < NUM_MONTHS; j++)
        {
            printf("         |");   /* 9 spaces + "|" = 10 chars */
        }

        /* ── Step 6: Print dependency list ─────────────────
           Print the task numbers this task depends on.
           We track how many characters we have printed
           (charcount) so we can pad the column to exactly
           18 characters wide to match the header.

           tasks[i].dependencies_index[p] is a 0-based index.
           We add +1 to display it as a 1-based task number
           (matching what the user sees everywhere else).

           Each number takes 2 characters (" 1", " 2" etc.)
           so charcount increases by 2 per dependency printed.

           FIX: The original charcount logic assumed every
           dependency number is exactly 1 digit wide (2 chars
           with the space). For task numbers 10+ this would
           print 3 chars (" 10") but only count 2, causing the
           column to overflow. Fixed by using the actual printed
           width via a helper approach — since MAX_TASKS is 10
           the maximum number is 10 (2 digits), so we handle
           both cases explicitly.
        */
        int p = 0;
        int charcount = 0;
        while (p < tasks[i].number_dependencies)
        {
            int dep_num = tasks[i].dependencies_index[p] + 1; /* convert to 1-based */

            if (dep_num >= 10)
            {
                /* two-digit number: " 10" = 3 chars */
                printf(" %d", dep_num);
                charcount += 3;
            }
            else
            {
                /* one-digit number: " 1" = 2 chars */
                printf(" %d", dep_num);
                charcount += 2;
            }
            p++;
        }

        /*
           Pad the rest of the dependencies column with spaces
           until we have printed exactly 18 characters total,
           then close with "|" and a newline.
        */
        while (charcount < 18)
        {
            printf(" ");    /* FIX: original printed 2 spaces per iteration  */
            charcount++;    /* which could overshoot 18 by 1. Printing 1     */
        }                   /* space at a time is precise.                   */
        printf("|\n");

    } /* end for each task */


    /* ── Closing dashed line ────────────────────────────────
       Print one final separator after the last task row
       to close the bottom of the table.
    */
    for (int k = 0; k < ROW_WIDTH; k++)
    {
        printf("-");
    }
    printf("\n");

} /* end print_gantt()
The print function draws the Gantt chart as a text table in the terminal.
It loops through every task and for each one prints three things — the task name padded to a fixed width so columns stay aligned,
then 12 month cells where each cell is either XXXXX if the task is active that month or blank if it isn't, and finally the list of
dependency numbers at the end of the row. The month logic works by running three loops back to back — one for blank cells before the task,
one for X cells during the task, one for blank cells after. Every cell is exactly 10 characters wide so the table stays lined up regardless
of what data is in it. Dashed lines are printed between every row to make it readable.

*/