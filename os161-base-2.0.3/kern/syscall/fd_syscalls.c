/* This file was created on 1 Nov 2025. */

#include <types.h>
#include <syscall.h>
#include <kern/errno.h>
#include <lib.h>
#include <kern/unistd.h>
#include <copyinout.h>

ssize_t sys_write(int fd, const_userptr_t buf, size_t nbytes, int32_t *retval)
{
    KASSERT(retval != NULL);

    int result;
    void *kernbuf;

    if (fd != STDOUT_FILENO && fd != STDERR_FILENO)
    {
        return 2; /* This function is a work in progress. */
    }

    kernbuf = kmalloc(nbytes + 1);
    if (!kernbuf)
    {
        return ENOMEM;
    }

    result = copyin(buf, kernbuf, nbytes);
    if (result)
    {
        kfree(kernbuf);
        return result;
    }

    bzero(kernbuf + nbytes, 1);
    *retval = kprintf("%s", (char *)kernbuf);
    kfree(kernbuf);
    return 0;
}
