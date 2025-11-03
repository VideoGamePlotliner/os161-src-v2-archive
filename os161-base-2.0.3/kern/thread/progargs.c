/* This file was created on 29 Oct 2025. */

#include <progargs.h>

struct progargs *progargs_create(int nargs, char **args)
{
	struct progargs *pa;

	pa = kmalloc(sizeof(*pa));
	if (!pa)
	{
		return NULL;
	}

	pa->pa_sem = sem_create(__func__, 0);
	if (!pa->pa_sem)
	{
		kfree(pa);
		return NULL;
	}

	pa->pa_args = stringarray_create();
	if (!pa->pa_args)
	{
		sem_destroy(pa->pa_sem);
		kfree(pa);
		return NULL;
	}

	for (int i = 0; i < nargs; i++)
	{
		char *s = kstrdup(args[i]);
		if (!s || stringarray_add(pa->pa_args, s, NULL))
		{
			unsigned num = stringarray_num(pa->pa_args);
			for (unsigned j = 0; j < num; j++)
			{
				kfree(stringarray_get(pa->pa_args, j));
			}
			stringarray_destroy(pa->pa_args);
			sem_destroy(pa->pa_sem);
			kfree(pa);
			return NULL;
		}
	}

    spinlock_init(&pa->pa_exitcodelock);
    pa->pa_exitcode = 67413; /* dummy value */
	return pa;
}

void progargs_destroy(struct progargs *pa)
{
    spinlock_cleanup(&pa->pa_exitcodelock);
	unsigned num = stringarray_num(pa->pa_args);
	for (unsigned i = 0; i < num; i++)
	{
		kfree(stringarray_get(pa->pa_args, i));
	}
    stringarray_setsize(pa->pa_args, 0);
	stringarray_destroy(pa->pa_args);
	sem_destroy(pa->pa_sem);
	kfree(pa);
}
