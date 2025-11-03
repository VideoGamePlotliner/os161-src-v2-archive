/* This file was created on 29 Oct 2025. */

#include <types.h>
#include <thread.h>
#include <syscall.h>

int sys__exit(int exitcode, int errnovalue)
{
    thread_exit_pa(exitcode, errnovalue);
}
