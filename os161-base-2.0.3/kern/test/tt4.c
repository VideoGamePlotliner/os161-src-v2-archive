/* This file was created on 26 Oct 2025. */

#include <types.h>
#include <lib.h>
#include <test.h>
#include <thread.h>
#include <synch.h>
#include <kern/errno.h>

/* The only acceptable values for `args[1]` in `threadtest4()`. */
#define TT4_PASS "pass"
#define TT4_FAIL "fail"

struct threaddata1
{
    int td1_nargs;
    char **td1_args;

    struct semaphore *td1_sem;

    int td1_ret;
    struct lock *td1_retlk; /* Lock for td1_ret */
};

static void threaddata1_destroy(struct threaddata1 *td1)
{
    KASSERT(td1 != NULL);

    for (int i = 0; i < td1->td1_nargs; i++)
    {
        kfree(td1->td1_args[i]);
    }
    kfree(td1->td1_args);
    lock_destroy(td1->td1_retlk);
    sem_destroy(td1->td1_sem);
    kfree(td1);
}

static struct threaddata1 *threaddata1_create(int nargs, char **args)
{
    KASSERT(nargs >= 0);
    KASSERT(args != NULL);
    for (int i = 0; i < nargs; i++)
    {
        KASSERT(args[i] != NULL);
    }

    struct threaddata1 *td1;

    td1 = kmalloc(sizeof(*td1));
    if (!td1)
    {
        return NULL;
    }

    td1->td1_sem = sem_create("td1_sem", 0);
    if (!td1->td1_sem)
    {
        kfree(td1);
        return NULL;
    }

    td1->td1_retlk = lock_create("td1_retlk");
    if (!td1->td1_retlk)
    {
        sem_destroy(td1->td1_sem);
        kfree(td1);
        return NULL;
    }

    td1->td1_args = kmalloc(nargs * sizeof(char *));
    if (!td1->td1_args)
    {
        lock_destroy(td1->td1_retlk);
        sem_destroy(td1->td1_sem);
        kfree(td1);
        return NULL;
    }

    for (int i = 0; i < nargs; i++)
    {
        td1->td1_args[i] = kstrdup(args[i]);
        if (!td1->td1_args[i])
        {
            for (int j = 0; j < i; j++)
            {
                kfree(td1->td1_args[j]);
            }
            kfree(td1->td1_args);
            lock_destroy(td1->td1_retlk);
            sem_destroy(td1->td1_sem);
            kfree(td1);
            return NULL;
        }
    }

    td1->td1_nargs = nargs;
    td1->td1_ret = 84623; /* dummy value */

    // Double-check that everything that happens
    // in this function works correctly.
    KASSERT(td1 != NULL);
    KASSERT(td1->td1_nargs == nargs);
    KASSERT(td1->td1_args != NULL);
    KASSERT(td1->td1_sem != NULL);
    KASSERT(td1->td1_retlk != NULL);

    // Last bit of double-checking.
    for (int i = 0; i < nargs; i++)
    {
        KASSERT(td1->td1_args[i] != NULL);
        KASSERT(!strcmp(td1->td1_args[i], args[i]));
    }

    return td1;
}

static void threadtest4_thread(void *data1, unsigned long junk)
{
    (void)junk;
    struct threaddata1 *td1 = data1;

    KASSERT(td1 != NULL);
    KASSERT(td1->td1_nargs == 2);

    char *args_1 = td1->td1_args[1];
    bool is_pass = !strcmp(args_1, TT4_PASS);
    bool is_fail = !strcmp(args_1, TT4_FAIL);

    KASSERT(is_pass || is_fail);

    int ret = is_pass ? 0 : 2;

    lock_acquire(td1->td1_retlk);
    td1->td1_ret = ret;
    lock_release(td1->td1_retlk);

    V(td1->td1_sem);
}

/* Corresponds to the OS/161 command "tt4". */
int threadtest4(int nargs, char **args)
{
    if ((nargs != 2) || (strcmp(args[1], TT4_PASS) && strcmp(args[1], TT4_FAIL)))
    {
        // That is, if `nargs` is not 2, or if it is but `args[1]` is neither
        // `TT4_PASS` nor `TT4_FAIL`, then display the usage and return `EINVAL`.
        kprintf("Usage 1: tt4 %s\n"
                "Usage 2: tt4 %s\n"
                "  The former usage returns 0. The latter usage returns 2.\n",
                TT4_PASS, TT4_FAIL);
        return EINVAL;
    }

    int ret;
    struct threaddata1 *td1;

    td1 = threaddata1_create(nargs, args);
    if (!td1)
    {
        return ENOMEM;
    }

    ret = thread_fork(__func__, NULL, threadtest4_thread, td1, 0);
    if (ret)
    {
        threaddata1_destroy(td1);
        return ret;
    }

    P(td1->td1_sem);

    lock_acquire(td1->td1_retlk);
    ret = td1->td1_ret;
    lock_release(td1->td1_retlk);

    threaddata1_destroy(td1);

    return ret;
}
