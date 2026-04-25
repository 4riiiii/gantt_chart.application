/*
   entry point of the program.
   It handles:
     - all user input (menus, task creation, editing)
     - storing tasks in a global struct array
     - calling the print and dependency-check functions
   The other two source files are pulled in via #include below.
    */

#include "gantt.h"


/* ── Global task array ────────────────────────────────────── */

/*
   This is the central data store for the whole program.
   It is declared globally so that ALL functions in all three
   files can access and modify it without passing it around.

   It is pre-filled with a 10-task Japanese learning example.
   If the user picks option 1 (enter their own), their input
   overwrites these values from index 0 upward.

   Each task is initialised with:
     { name, start_month, end_month, number_dependencies, {dependency indices} }

   Note: dependency indices are 0-based (tasks[0] = task 1 for the user).
   The extra zeros at the end of the dependency arrays are just padding —
   they are ignored because number_dependencies tells us how many to read.
*/
struct Gantt_Task tasks[MAX_TASKS] = {

    /* tasks[0]: no dependencies — can start immediately */
    { {"Learn_basic_vocab"}, jan, jan, 0,
        {0,0,0,0,0,0,0,0,0,0} },

    /* tasks[1]: no dependencies */
    { {"Learn_hiragana"}, jan, jan, 0,
        {0,0,0,0,0,0,0,0,0,0} },

    /* tasks[2]: no dependencies */
    { {"Learn_katakana"}, jan, jan, 0,
        {0,0,0,0,0,0,0,0,0,0} },

    /* tasks[3]: depends on tasks[0] (Learn_basic_vocab) */
    { {"Learn_common_kanji"}, feb, feb, 1,
        {0,0,0,0,0,0,0,0,0,0} },

    /* tasks[4]: no dependencies */
    { {"Learn_grammatical_rules"}, jan, mar, 0,
        {0,0,0,0,0,0,0,0,0,0} },

    /* tasks[5]: depends on tasks[0,1,2,3,4] — all 5 basics must be done first */
    { {"Practice_reading"}, may, oct, 5,
        {0,1,2,3,4,0,0,0,0,0} },

    /* tasks[6]: depends on tasks[0] and tasks[4] */
    { {"Listen_to_spoken_Japanese"}, aug, sep, 2,
        {0,4,0,0,0,0,0,0,0,0} },

    /* tasks[7]: depends on tasks[0,1,2,4] */
    { {"Practice_sentence_construction"}, apr, jun, 4,
        {0,1,2,4,0,0,0,0,0,0} },

    /* tasks[8]: depends on tasks[0,1,2,4,7] */
    { {"Practice_writing"}, jul, nov, 5,
        {0,1,2,4,7,0,0,0,0,0} },

    /* tasks[9]: depends on tasks[0,4,6,7] — needs grammar, listening, sentences */
    { {"Practice_conversing"}, oct, dec, 4,
        {0,4,6,7,0,0,0,0,0,0} }
};

/*
   Normally in C you compile .c files separately and link them.
   Here the other files are #included directly, which means the
   preprocessor literally copy-pastes their contents here before
   compilation. This is unusual but works fine for a small project.
*/
#include "recursive_check.c"
#include "print_gantt_chart.c"

int main(void) {

    /* ── Local variables ──────────────────────────────────── */
    int choice;          /* stores the user's first menu choice (1 or 2)          */
    int num_tasks;       /* how many tasks are active (set by user or preset = 10) */
    int choice_2;        /* stores the action choice: 1=edit, 2=test, 3=quit       */
    char text_input[6];  /* buffer for "edit"/"test"/"quit" — 5 chars + '\0'       */
    int running = 1;     /* controls the main while loop; set to 0 to exit         */


    /* ════════════════════════════════════════════════════════
       SECTION 1: Initial menu — preset or custom?
       ════════════════════════════════════════════════════════ */


    /*
       The START: label is a goto target.
       If the user enters invalid input, we jump back here
       to show the menu again. (A do-while loop would be cleaner,
       but goto works fine here.)
    */
    START:
    printf("Welcome to the Gantt Generator\n");
    printf("Would you like to create your own Gantt or use the test example 22"
           "from scratch? (Please type 1 for the first option or 2 for the second)\n");

    scanf("%d", &choice);   /* read an integer from the user into 'choice' */

    /* validate — only 1 or 2 are acceptable */
    if (choice != 1 && choice != 2)
    {
        printf("Invalid choice.\nPress ENTER to return to the start\n");
        getchar();  /* consume the '\n' that scanf left in the input buffer */
        getchar();  /* wait for the user to press ENTER                     */
        CLEAR_SCREEN;
        goto START; /* jump back to the top and ask again                   */
    }
    printf("\n");


    /* ════════════════════════════════════════════════════════
       SECTION 2A: User-defined Gantt (choice == 1)
       ════════════════════════════════════════════════════════ */

    if (choice == 1)
    {
        /* ── Ask how many tasks ───────────────────────────── */

        /*
           USER_DEFINED_GANTT: is another goto label.
           We jump back here if the number entered is out of range.
        */
        USER_DEFINED_GANTT:
        printf("How many tasks do you want to add? (up to %d)\n", MAX_TASKS);
        scanf("%d", &num_tasks);

        /* keep asking until the user gives a valid number (1–10) */
        while (num_tasks < 1 || num_tasks > 10)
        {
            printf("Invalid choice\n\n");
            goto USER_DEFINED_GANTT;  /* re-prompt for the number of tasks */
        }

        /* ── Collect info for each task ───────────────────── */

        for (int i = 0; i < num_tasks; i++)
        {
            /* --- Task name --- */
            printf("Enter task name (no whitespace, or repeating task names, thanks!):\n");
            scanf("%31s", tasks[i].name);
            /*
               %31s reads at most 31 characters (leaving room for '\0').
               It stops at whitespace, so multi-word names aren't supported.
               The result is stored directly into tasks[i].name.
            */

            /* --- Start and end months --- */

            /*
               MONTHS: label lets us jump back here if the months are invalid.
            */
            MONTHS:
            printf("Enter start month (1-12):\n");
            scanf("%d", &tasks[i].start_month);

            printf("Enter end month (1-12):\n");
            scanf("%d", &tasks[i].end_month);

            /*
               Validate the month combination:
                 - start must be <= end (can't finish before you begin)
                 - start must be >= 1
                 - end must be <= 12
            */
            if (tasks[i].start_month > tasks[i].end_month ||
                tasks[i].start_month < 1 ||
                tasks[i].end_month   > 12)
            {
                printf("Invalid start/end month combination, please enter again\n\n");
                goto MONTHS;  /* go back and ask for months again */
            }

            /* --- Number of dependencies --- */

            /*
               DEPENDENCIES: label for re-prompting on invalid input.
            */
            DEPENDENCIES:
            printf("Enter number of dependencies (up to %d):\n", num_tasks - 1);
            scanf("%d", &tasks[i].number_dependencies);

            /* a task can't have more dependencies than there are other tasks */
            if (tasks[i].number_dependencies > num_tasks)
            {
                printf("More dependencies than tasks!   =><= \n"
                       "Please enter a valid number\n\n");
                goto DEPENDENCIES;
            }
            /* dependencies can't be negative */
            if (tasks[i].number_dependencies < 0)
            {
                printf("Number of dependencies must be at least 0!\n"
                       "Please enter a valid number\n\n");
                goto DEPENDENCIES;
            }

            /* --- Collect each dependency (if any) --- */

            if (tasks[i].number_dependencies > 0)
            {
                for (int j = 0; j < tasks[i].number_dependencies; j++)
                {
                    /*
                       DEPENDANT: label lets us re-ask if the task number is invalid.
                    */
                    DEPENDANT:
                    printf("Please enter dependant task number %d:\n", j + 1);
                    scanf("%d", &tasks[i].dependencies_index[j]);

                    /* the user enters task numbers starting at 1, validate that range */
                    if (tasks[i].dependencies_index[j] < 1 ||
                        tasks[i].dependencies_index[j] > num_tasks)
                    {
                        printf("This number doesn't correspond to a task. "
                               "Please enter again\n\n");
                        goto DEPENDANT;
                    }

                    /*
                       CRITICAL CONVERSION:
                       The user thinks in 1-based numbers (task 1, task 2...).
                       The array uses 0-based indices (tasks[0], tasks[1]...).
                       Subtract 1 to convert before storing.
                    */
                    tasks[i].dependencies_index[j] -= 1;
                }
            }
        } /* end for loop — all tasks collected */

    } /* end if (choice == 1) */


    /* ════════════════════════════════════════════════════════
       SECTION 2B: Preset Gantt (choice == 2)
       ════════════════════════════════════════════════════════ */

    else if (choice == 2)
    {
        /*
           The tasks[] array is already filled with the Japanese
           learning example at the top of this file.
           We just need to tell the rest of the program how many
           tasks there are.
        */
        num_tasks = 10;
    }


    /* ════════════════════════════════════════════════════════
       SECTION 3: Main loop — display chart and handle actions
       ════════════════════════════════════════════════════════ */

    /*
       This loop keeps the program running until the user types "quit".
       Each iteration: clear screen → print chart → ask what to do next.
    */
    while (running == 1)
    {
        /*
           RUN_START: is a goto target used when the user enters
           an invalid action (not edit/test/quit).
           We jump back here to reprint the chart and re-ask.
        */
        RUN_START:
        CLEAR_SCREEN;
        print_gantt(num_tasks);   /* draw the Gantt table — defined in print_gantt_chart.c */

        /* prompt the user for their next action */
        printf("If you wish to edit the Gantt please type \"edit\". "
               "If you wish to run a test, please type \"test\", "
               " or to exit, type \"quit\", then press ENTER:\n");

        scanf("%5s", text_input);
        /*
           %5s reads at most 5 characters (room for "edit\0" or "test\0" or "quit\0").
           Longer input is truncated/left in the buffer.
        */

        /* ── Parse the text input into a numeric choice ───── */

        choice_2 = 0;   /* default = invalid, will be overwritten if a match is found */

        /*
           strstr(haystack, needle) returns a pointer to where needle
           is found inside haystack, or NULL if not found.
           We use it to detect if the typed word matches our keywords.
           The "\0" in the needle string is redundant (all strings end
           with \0 already) but harmless.
        */
        if (strstr(text_input, "edit\0") != NULL) choice_2 = 1;
        if (strstr(text_input, "test\0") != NULL) choice_2 = 2;
        if (strstr(text_input, "quit\0") != NULL) choice_2 = 3;

        /* if none matched, choice_2 is still 0 — invalid */
        if (choice_2 < 1)
        {
            printf("Invalid choice.\nPress ENTER to return to Gantt chart\n");
            getchar();  /* consume '\n' left in buffer by scanf */
            getchar();  /* wait for ENTER                       */
            goto RUN_START;
        }

        /* ── Variables for the edit case (declared here so they're
              in scope for the whole switch block) ───────────────── */
        int task_num;         /* index of the task being edited              */
        int start_month;      /* new start month                             */
        int end_month;        /* new end month                               */
        int num_dependencies; /* new number of dependencies                  */
        int dep[10];          /* temporary array for new dependency indices  */
        char name[32];        /* temporary buffer for task name input        */


        /* ════════════════════════════════════════════════════
           SECTION 4: Switch — handle the chosen action
           ════════════════════════════════════════════════════ */

        switch (choice_2)
        {

            /* ── CASE 1: Edit a task ──────────────────────── */
            case 1:

                getchar(); /* consume the '\n' that scanf left in the buffer
                              (necessary before using scanf for a string below) */

                /* ask which task to edit, by its exact name */
                printf("Please enter the exact name of the task you wish to change:\n");
                scanf("%31s", name);

                /* search for a task with that name */
                int found = 0;
                for (int y = 0; y < num_tasks; y++)
                {
                    /*
                       strcmp(a, b) returns 0 if the two strings are identical.
                       We loop through all tasks and check each name.
                    */
                    if (strcmp(tasks[y].name, name) == 0)
                    {
                        task_num = y;   /* remember which index matched */
                        found = 1;      /* set the flag so we know a match was found */
                        break;          /* stop searching, we found it */
                    }
                }

                /* if no match was found, report and bail out of this case */
                if (found == 0)
                {
                    printf("No task with that (exact) name found.\n"
                           "Press ENTER to return to Gantt chart\n");
                    getchar();
                    getchar();
                    break;  /* exits the switch, goes back to top of while loop */
                }

                /* ── Collect the new field values for the task ── */

                /* new name (user can keep the old one by typing it again) */
                printf("Please enter the new task name (no whitespace!), "
                       "or type its old one:\n");
                scanf("%31s", name);

                /* new start month */
                printf("Enter start month (1-12):\n");
                scanf("%d", &start_month);
                if (start_month < 1 || start_month > 12)
                {
                    printf("Invalid start month.\nPress ENTER to return to Gantt chart\n");
                    getchar();
                    getchar();
                    break;
                }

                /* new end month */
                printf("Enter end month (1-12):\n");
                scanf("%d", &end_month);
                if (end_month < 1 || end_month > 12)
                {
                    printf("Invalid end month.\nPress ENTER to return to Gantt chart\n");
                    getchar();
                    getchar();
                    break;
                }

                /* end must not be before start */
                if (start_month > end_month)
                {
                    printf("Invalid start/end month combination.\n"
                           "Press ENTER to return to Gantt chart\n");
                    getchar();
                    getchar();
                    break;
                }

                /* new number of dependencies */
                printf("Enter number of dependencies (up to %d):\n", num_tasks - 1);
                scanf("%d", &num_dependencies);
                if (num_dependencies > num_tasks - 1 || num_dependencies < 0)
                {
                    printf("Invalid number of dependencies.\n"
                           "Press ENTER to return to Gantt chart\n");
                    getchar();
                    getchar();
                    break;
                }

                /* collect each dependency index if there are any */
                if (num_dependencies > 0)
                {
                    for (int j = 0; j < num_dependencies; j++)
                    {
                        printf("Please enter dependant task number %d:\n", j + 1);

                        /*
                           EDIT_TASK_DEP: label — re-ask if the number is invalid.
                           Note: this is inside a for loop; goto-ing back to the
                           label re-runs the scanf without incrementing j.
                        */
                        EDIT_TASK_DEP:
                        scanf("%d", &dep[j]);

                        if (dep[j] < 1 || dep[j] > num_tasks)
                        {
                            printf("This number doesn't correspond to a task. "
                                   "Please enter again\n\n");
                            goto EDIT_TASK_DEP;
                        }

                        dep[j] -= 1;  /* convert from 1-based user input to 0-based index */
                    }
                }

                /* ── Write the new values into the global tasks array ── */

                /*
                   strcpy(destination, source) copies the string from 'name'
                   into the task's name field, overwriting the old name.
                */
                strcpy(tasks[task_num].name, name);
                tasks[task_num].start_month         = start_month;
                tasks[task_num].end_month           = end_month;
                tasks[task_num].number_dependencies = num_dependencies;

                /*
                   Copy the new dependency indices from the temporary dep[]
                   array into the task's dependencies_index array.
                   Note: old dependency values beyond num_dependencies are NOT
                   cleared — they're just ignored because number_dependencies
                   controls how many are read elsewhere.
                */
                if (num_dependencies > 0)
                {
                    for (int k = 0; k < num_dependencies; k++)
                    {
                        tasks[task_num].dependencies_index[k] = dep[k];
                    }
                }

                printf("Task %d updated!\nPress ENTER to return to the updated Gantt chart\n",
                       task_num + 1);   /* +1 to display as 1-based for the user */
                getchar();  /* consume '\n' */
                getchar();  /* wait for ENTER */
                break;      /* exit switch, loop back to top of while */


            /* ── CASE 2: Run dependency test ──────────────── */
            case 2:

                /*
                   Loop through every task and call dependencies() on each one.
                   dependencies() is defined in recursive_check.c.
                   It prints the resolution order and warns if a circular
                   dependency is detected.
                */
                printf("Testing each task of the above Gantt Chart:\n");
                for (int x = 0; x < num_tasks; x++)
                {
                    printf("\nTask %d\n", x + 1);  /* 1-based display */
                    dependencies(x);               /* pass 0-based index to function */
                }

                printf("\nPress ENTER to return to the Gantt chart "
                       "(you can choose to edit from there if you wish)\n");
                getchar();  /* consume '\n' */
                getchar();  /* wait for ENTER */
                break;


            /* ── CASE 3: Quit ─────────────────────────────── */
            case 3:

                CLEAR_SCREEN;
                running = 0;    /* set running to 0 → while loop condition fails → program ends */

                /* ASCII art 
                   (aligned for command prompt; may look off in some IDEs
                    due to different font rendering) */
                printf("\n\n\n\n|\\___/|\n");
                printf("| x x |\n");
                printf(" \\___/ \n\n\n");


                break;

        } /* end switch */

    } /* end while (running == 1) */

    /*
       return 0 tells the operating system the program finished
       successfully. Non-zero return values indicate errors.
    */
    return 0;

} /* end main() */