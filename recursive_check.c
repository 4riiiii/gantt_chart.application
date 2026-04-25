#include "gantt.h"

/*
   This file contains two functions that work together:

     1. recursive_check()  — the recursive engine. It walks
        down the dependency tree of a task, resolving every
        dependency before the task itself, and detects if any
        dependency loops back on itself (circular dependency).

     2. dependencies()     — the public wrapper. Called from
        main.c for each task. It sets up the tracking array
        and the flag, fires the recursion, then reports the
        result to the user.

   HOW THE THREE-STATE TRACKING ARRAY WORKS:

   Both functions share an array called was_checked[] (called
   'a' inside recursive_check). It has one slot per task.
   Each slot holds one of three values:

       0  →  Not yet visited. We haven't touched this task yet.
      -1  →  In progress.   We have STARTED processing this
                            task but have NOT finished yet
                            (still resolving its dependencies).
       1  →  Resolved.      This task and ALL of its own
                            dependencies have been fully
                            processed. Safe to skip.

   The circular dependency trick:

   When we START a task we mark it -1.
   If we ever visit a task that is already -1, it means we
   are currently inside it higher up the call stack — i.e.,
   we have gone in a circle and come back to a task we never
   finished. That is a circular dependency.

/* recursive_check:
   Parameters:
     index  — the 0-based index of the task we are currently
               checking in the global tasks[] array
     a[]    — the tracking array (0 / -1 / 1) described above,
               shared across all recursive calls
     flag   — a pointer to an int in dependencies().
               If a circular dependency is found anywhere in
               the recursion, we set *flag = -1 through this
               pointer so the result survives back to the caller.
   ──────────────────────────────────────────────────────────── */
void recursive_check(int index, int a[10], int *flag)
{

    */
    if (a[index] != 1)
    {

        if (a[index] == -1)
        {
            *flag = -1;   /* signal circular dependency to the wrapper */
        }
        else
        {

            a[index] = -1;

            int i = 0;
            while (i < tasks[index].number_dependencies)
            {

                recursive_check(tasks[index].dependencies_index[i], a, flag);
                i++;
            }

            /*
               STEP 3: All dependencies of this task have now been
               visited (or flagged as circular). Print this task's
               number. The output appears in dependency-first order:
               deepest dependencies print first, this task prints last.
               +1 converts from 0-based index to 1-based display number.
            */
            printf("%d -> ", index + 1);

            /*
               STEP 4: Mark this task as fully resolved (1).
               Any future visit to this task (from another task
               that also depends on it) will hit the first guard
               (a[index] != 1) and skip straight past — no
               redundant work, no false circular detection.
            */
            a[index] = 1;
        }
    }
    /*
       If a[index] == 1 we fall through here and do nothing.
       The task is already done — no print, no recursion.
    */
}


/* ── dependencies ─────────────────────────────────────────────
   This is the PUBLIC wrapper called from main.c.
   It is called once per task during the "test" option.

   Parameter:
     check_index — the 0-based index of the task to test.

   What it does:
     1. Creates a fresh tracking array (all zeros) for this
        particular test run. A new array is created each time
        so that each task is tested independently — state from
        one test does not bleed into the next.
     2. Creates a flag variable and passes its ADDRESS (&flag)
        into the recursion so the recursive function can set it.
     3. Calls recursive_check to do the actual work.
     4. After recursion finishes, checks the flag and prints
        either "Done!" or a circular dependency warning.
   ──────────────────────────────────────────────────────────── */
void dependencies(int check_index)
{
    /*
       Fresh tracking array — all zeros mean "not yet visited".
       Size MAX_TASKS matches the global tasks[] array size.
       Every call to dependencies() gets its own clean copy so
       tests don't interfere with each other.

       FIX: The original code used a literal initialiser
       {0,0,0,0,0,0,0,0,0,0} which is fragile — if MAX_TASKS
       ever changed you would need to manually update that list.
       Using memset() is cleaner and always sets ALL elements to
       0 regardless of array size.
    */
    int was_checked[MAX_TASKS];
    memset(was_checked, 0, sizeof(was_checked));

    /*
       flag starts at 0 (no problem detected).
       recursive_check sets it to -1 if a circular dependency
       is found at any depth. We pass &flag (the address) so
       the recursive function can modify this local variable
       directly through the pointer.
    */
    int flag = 0;

    /* launch the recursion starting at the task we want to test */
    recursive_check(check_index, was_checked, &flag);

    /*
       FIX: The original code printed the result on the SAME line
       as the last "X -> " output from recursive_check, which
       looked messy. A newline first separates the result cleanly
       from the dependency chain that was just printed.

       Check the flag:
         -1 → circular dependency was detected somewhere
          0 → all dependencies resolved cleanly
    */
    if (flag == -1)
    {
        printf("\n(  !!!! Warning: circular dependency found !!!!  )\n");
    }
    else
    {
        printf("\nDone!\n");
    }
}