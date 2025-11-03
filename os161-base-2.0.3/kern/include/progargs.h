/* This file was created on 29 Oct 2025. */

#ifndef _PROGARGS_H_
#define _PROGARGS_H_

#include <types.h>
#include <synch.h>
#include <array.h>

/* Program arguments */
struct progargs
{
    struct semaphore *pa_sem;
    struct stringarray *pa_args;

    struct spinlock pa_exitcodelock; /* Lock for following */
    int pa_exitcode;

    struct spinlock pa_errnovaluelock; /* Lock for following */
    int pa_errnovalue;
};

struct progargs *progargs_create(int nargs, char **args);
void progargs_destroy(struct progargs *pa);

#endif /* _PROGARGS_H_ */
