/*
 * Copyright (c) 2000, 2001, 2002, 2003, 2004, 2005, 2008, 2009
 *	The President and Fellows of Harvard College.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE UNIVERSITY AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE UNIVERSITY OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

/*
 * Sample/test code for running a user program.  You can use this for
 * reference when implementing the execv() system call. Remember though
 * that execv() needs to do more than runprogram() does.
 */

#include <types.h>
#include <kern/errno.h>
#include <kern/fcntl.h>
#include <lib.h>
#include <proc.h>
#include <current.h>
#include <addrspace.h>
#include <vm.h>
#include <vfs.h>
#include <syscall.h>
#include <test.h>
#include <copyinout.h>

/*
 * This function must not change `*argv` unless this
 * function's return value is going to be zero.
 *
 * Edge cases:
 * - stringarray_num(pa->pa_args) is 0
 * - stringarray_get(pa->pa_args, i) is NULL
 * - stringarray_get(pa->pa_args, i) is ""
 *
 * Example:
 *
 * Let's say that argc is 3, argv[0] is "testbin/argtest",
 * argv[1] is "foo", and argv[2] is "bars".
 *
 * Let *argv_str become USERSTACK - 3 * sizeof(char *). Then...
 *
 * Kernel Address   User Address                          User Address's Value
 * ---------------- ------------------------------------- -------------------------------------
 * argv[2][0]       USERSTACK - 3 * sizeof(char *) - 25   'b'
 * argv[2][1]       USERSTACK - 3 * sizeof(char *) - 24   'a'
 * argv[2][2]       USERSTACK - 3 * sizeof(char *) - 23   'r'
 * argv[2][3]       USERSTACK - 3 * sizeof(char *) - 22   's'
 * argv[2][4]       USERSTACK - 3 * sizeof(char *) - 21   '\0'
 * argv[1][0]       USERSTACK - 3 * sizeof(char *) - 20   'f'
 * argv[1][1]       USERSTACK - 3 * sizeof(char *) - 19   'o'
 * argv[1][2]       USERSTACK - 3 * sizeof(char *) - 18   'o'
 * argv[1][3]       USERSTACK - 3 * sizeof(char *) - 17   '\0'
 * argv[0][0]       USERSTACK - 3 * sizeof(char *) - 16   't'
 * argv[0][1]       USERSTACK - 3 * sizeof(char *) - 15   'e'
 * argv[0][2]       USERSTACK - 3 * sizeof(char *) - 14   's'
 * argv[0][3]       USERSTACK - 3 * sizeof(char *) - 13   't'
 * argv[0][4]       USERSTACK - 3 * sizeof(char *) - 12   'b'
 * argv[0][5]       USERSTACK - 3 * sizeof(char *) - 11   'i'
 * argv[0][6]       USERSTACK - 3 * sizeof(char *) - 10   'n'
 * argv[0][7]       USERSTACK - 3 * sizeof(char *) - 9    '/'
 * argv[0][8]       USERSTACK - 3 * sizeof(char *) - 8    'a'
 * argv[0][9]       USERSTACK - 3 * sizeof(char *) - 7    'r'
 * argv[0][10]      USERSTACK - 3 * sizeof(char *) - 6    'g'
 * argv[0][11]      USERSTACK - 3 * sizeof(char *) - 5    't'
 * argv[0][12]      USERSTACK - 3 * sizeof(char *) - 4    'e'
 * argv[0][13]      USERSTACK - 3 * sizeof(char *) - 3    's'
 * argv[0][14]      USERSTACK - 3 * sizeof(char *) - 2    't'
 * argv[0][15]      USERSTACK - 3 * sizeof(char *) - 1    '\0'
 * argv[0]          USERSTACK - 3 * sizeof(char *)        USERSTACK - 3 * sizeof(char *) - 16
 * argv[1]          USERSTACK - 2 * sizeof(char *)        USERSTACK - 3 * sizeof(char *) - 20
 * argv[2]          USERSTACK - 1 * sizeof(char *)        USERSTACK - 3 * sizeof(char *) - 25
 * (n/a)            USERSTACK                             (n/a)
 */
static int runprogram_add_pa_to_stack(vaddr_t *stackptr,
									  userptr_t *argv_user /* userspace addr of argv */,
									  struct progargs *pa)
{
	KASSERT(sizeof(char) == 1);
	KASSERT(stackptr != NULL);
	KASSERT(argv_user != NULL);
	KASSERT(pa != NULL);
	KASSERT(pa->pa_args != NULL);

	int result;
	vaddr_t stackptr_newvalue;
	userptr_t argv_user_newvalue;
	unsigned argc;

	stackptr_newvalue = *stackptr;
	argv_user_newvalue = *argv_user;
	argc = stringarray_num(pa->pa_args);

	// How do we push stuff onto the stack? Well,
	// according to the comments for `USERSTACK` in
	// `kern/arch/mips/include/vm.h`, "the stack is
	// subtract-then-store".

	{
		// Push `argv` itself onto the stack.

		const size_t argv_size = argc * sizeof(char *);

		stackptr_newvalue -= argv_size;

		argv_user_newvalue = (userptr_t)stackptr_newvalue; // Don't change `argv_user_newvalue` below this line.
	}

	for (unsigned i = 0; i < argc; i++)
	{
		// Push `argv[i]` onto the stack.

		char *argv_i = stringarray_get(pa->pa_args, i);

		char failsafe[1];
		bzero(failsafe, sizeof(failsafe));

		if (!argv_i)
		{
			argv_i = failsafe;
		}

		const size_t argv_i_size = strlen(argv_i) + 1;

		size_t actual = 0 /* Dummy value */;

		stackptr_newvalue -= argv_i_size;

		userptr_t argv_i_user = (userptr_t)stackptr_newvalue;

		result = copyout(&argv_i_user, argv_user_newvalue + i * sizeof(char *), sizeof(userptr_t));
		if (result)
		{
			return result;
		}

		result = copyoutstr(argv_i, argv_i_user, argv_i_size, &actual);
		if (result)
		{
			return result;
		}

		result = (argv_i_size != actual) ? 2 : result;
		if (result)
		{
			return result;
		}
	}

	*stackptr = stackptr_newvalue;
	*argv_user = argv_user_newvalue;
	return 0;
}

/*
 * Load program "progname" and start running it in usermode.
 * Does not return except on error.
 *
 * Calls vfs_open on progname and thus may destroy it.
 */
int
runprogram(char *progname, struct progargs *pa)
{
	KASSERT(pa != NULL);

	struct addrspace *as;
	struct vnode *v;
	vaddr_t entrypoint, stackptr;
	int result;

	/* Open the file. */
	result = vfs_open(progname, O_RDONLY, 0, &v);
	if (result) {
		return result;
	}

	/* We should be a new process. */
	KASSERT(proc_getas() == NULL);

	/* Create a new address space. */
	as = as_create();
	if (as == NULL) {
		vfs_close(v);
		return ENOMEM;
	}

	/* Switch to it and activate it. */
	proc_setas(as);
	as_activate();

	/* Load the executable. */
	result = load_elf(v, &entrypoint);
	if (result) {
		/* p_addrspace will go away when curproc is destroyed */
		vfs_close(v);
		return result;
	}

	/* Done with the file now. */
	vfs_close(v);

	/* Define the user stack in the address space */
	result = as_define_stack(as, &stackptr);
	if (result) {
		/* p_addrspace will go away when curproc is destroyed */
		return result;
	}

	/* Add `argv` and each `argv[i]` to stack */
	userptr_t argv_user = NULL; /* userspace addr of argv */
	result = runprogram_add_pa_to_stack(&stackptr, &argv_user, pa);
	if (result) {
		return result;
	}

	/* Warp to user mode. */
	int argc = (int)stringarray_num(pa->pa_args);
	enter_new_process(argc, argv_user,
			  NULL /*userspace addr of environment*/,
			  stackptr, entrypoint);

	/* enter_new_process does not return. */
	panic("enter_new_process returned\n");
	return EINVAL;
}

