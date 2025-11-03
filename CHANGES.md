<!-- This file was created on 5 Oct 2025. -->

# Change log

## 4 Oct 2025
- New repo. So far, this repo only contains a [README](README.md).

## From 5 Oct 2025 to 6 Oct 2025 and from 8 Oct 2025 to 13 Oct 2025
- Create this file.
- Copy webpages from the [OS/161 website](http://os161.org/) into a new directory in this repo, [`webpages`](webpages/).
- Create a [CSS file](webpages/mips-table-style.css) for [`webpages/mips.md`](webpages/mips.md). 

## 13 Oct 2025
- Add the following to [`README.md`](README.md):
  - A comment containing the date on which [`README.md`](README.md) was created.
  - A new section, ["Webpages from OS/161 website"](README.md#webpages-from-os161-website).

## 14 Oct 2025
- Copy OS/161 2.0.3 from the [OS/161 website](http://os161.org/download/) into a new directory in this repo, [`os161-base-2.0.3`](os161-base-2.0.3/).
- Copy System/161 2.0.8 from the [OS/161 website](http://os161.org/download/) into a new directory in this repo, [`sys161-2.0.8`](sys161-2.0.8/).
- Edit [`usemtest.c`](os161-base-2.0.3/userland/testbin/usemtest/usemtest.c) to ensure the compilability of [`os161-base-2.0.3`](os161-base-2.0.3/).
- Edit [`sys161-2.0.8/main/clock.c`](sys161-2.0.8/main/clock.c), [`onsel.c`](sys161-2.0.8/main/onsel.c), and [`onsel.h`](sys161-2.0.8/include/onsel.h) to ensure the compilability of [`sys161-2.0.8`](sys161-2.0.8/).
- Add a [`.gitignore` file](.gitignore).

## 15 Oct 2025
- Copy binutils from the [OS/161 website](http://os161.org/download/) into a new directory in this repo, [`binutils-2.24+os161-2.1`](binutils-2.24+os161-2.1/).
- Copy gcc from the [OS/161 website](http://os161.org/download/) into a new directory in this repo, [`gcc-4.8.3+os161-2.1`](gcc-4.8.3+os161-2.1/).
- Rename every `.gitignore` file in [`binutils-2.24+os161-2.1`](binutils-2.24+os161-2.1/) to `__gitignore.txt`.
- Rename every `.gitignore` file in [`gcc-4.8.3+os161-2.1`](gcc-4.8.3+os161-2.1/) to `__gitignore.txt`.
- Edit [`reload1.c`](gcc-4.8.3+os161-2.1/gcc/reload1.c) to ensure the compilability of [`gcc-4.8.3+os161-2.1`](gcc-4.8.3+os161-2.1/).
- Add a [workflow file for CI](.github/workflows/ci.yml).
- Add `buildgcc/` to this repo's [`.gitignore` file](.gitignore).

## 16 Oct 2025
- Edit [`ci.yml`](.github/workflows/ci.yml) so it works properly.
- Add to [`ci.yml`](.github/workflows/ci.yml) a comment containing the date on which that file was created.
- Add `/` to the beginning of each non-empty line in this repo's [`.gitignore` file](.gitignore).
- Add to this repo's [`.gitignore` file](.gitignore) a comment containing the date on which that file was created.

## 17 Oct 2025
- Add many files in [`binutils-2.24+os161-2.1`](binutils-2.24+os161-2.1/) to this repo's [`.gitignore` file](.gitignore).

## 18 Oct 2025
- Reproduce an edit made on 23 Jan 2024 to a previous version of this repo. That edit changed the second `kprintf("The system is halted.\n");` line in [`sys_reboot()`](os161-base-2.0.3/kern/main/main.c) to `kprintf("Powering off...\n");`.
- Edit [`kmalloc()`](os161-base-2.0.3/kern/vm/kmalloc.c) to make use of [`bzero()`](os161-base-2.0.3/common/libc/string/bzero.c).
- Shorten comments added on 14 Oct 2025 that begin with "The function directly below this line..." or "The change directly below this line...". Those comments were added to the following files:
  - [`clock.c`](sys161-2.0.8/main/clock.c)
  - [`onsel.c`](sys161-2.0.8/main/onsel.c)
  - [`onsel.h`](sys161-2.0.8/include/onsel.h)
  - [`usemtest.c`](os161-base-2.0.3/userland/testbin/usemtest/usemtest.c)

## 19 Oct 2025
- Reproduce edits made from 25 Jan 2024 to 9 Feb 2024 to a previous version of this repo. Together, these edits implemented the `lock_*()` and `cv_*()` functions in [`synch.c`](os161-base-2.0.3/kern/thread/synch.c); these edits also added the members `lk_holder`, `lk_wchan`, `lk_spinlock`, `cv_wchan`, and `cv_spinlock` to [`synch.c`](os161-base-2.0.3/kern/thread/synch.c). These two reproduced files, [`synch.h`](os161-base-2.0.3/kern/include/synch.h) and [`synch.c`](os161-base-2.0.3/kern/thread/synch.c), are almost exact copies from that repo, but with the removal of all `(void)cv;` and `(void)lock;` lines from [`synch.c`](os161-base-2.0.3/kern/thread/synch.c), and with a few minor changes to whitespace and comments.
- Edit [`ci.yml`](.github/workflows/ci.yml) so that it now tests the `sy*` OS/161 commands.
- Create a copy of [`DUMBVM`](os161-base-2.0.3/kern/conf/DUMBVM) called [`DUMBVM-HANGMAN`](os161-base-2.0.3/kern/conf/DUMBVM-HANGMAN). The latter is a copy of the former, but with one change: "options hangman" is enabled in the latter and disabled in the former.
- Create a copy of [`GENERIC`](os161-base-2.0.3/kern/conf/GENERIC) called [`GENERIC-HANGMAN`](os161-base-2.0.3/kern/conf/GENERIC-HANGMAN). The latter is a copy of the former, but with one change: "options hangman" is enabled in the latter and disabled in the former.
- Edit [`ci.yml`](.github/workflows/ci.yml) to include [`DUMBVM-HANGMAN`](os161-base-2.0.3/kern/conf/DUMBVM-HANGMAN) and [`GENERIC-HANGMAN`](os161-base-2.0.3/kern/conf/GENERIC-HANGMAN).
- Add `/os161-base-2.0.3/kern/compile/DUMBVM-HANGMAN/` and `/os161-base-2.0.3/kern/compile/GENERIC-HANGMAN/` to this repo's [`.gitignore` file](.gitignore).

## 24 Oct 2025
- Edit [`kprintf.c`](os161-base-2.0.3/kern/lib/kprintf.c) so that it uses `SPINLOCK_INITIALIZER` instead of just `spinlock_init()` for `kprintf_spinlock`.
  - One part of this change is adding a `spinlock_cleanup(&kprintf_spinlock);` line to `kprintf_bootstrap()` in [`kprintf.c`](os161-base-2.0.3/kern/lib/kprintf.c).
  - The other part is replacing the `static struct spinlock kprintf_spinlock;` line in [`kprintf.c`](os161-base-2.0.3/kern/lib/kprintf.c) with `static struct spinlock kprintf_spinlock = SPINLOCK_INITIALIZER;`.
- Replace `vtype != S_IFDIR` in `vfs_setcurdir()` with `(vtype & S_IFMT) != S_IFDIR`.

## 26 Oct 2025
- Add a new test named `tt4` to OS/161 by making the following changes:
  - Create the file [`tt4.c`](os161-base-2.0.3/kern/test/tt4.c).
  - Add the line `file		test/tt4.c` to [`conf.kern`](os161-base-2.0.3/kern/conf/conf.kern).
  - Add the line `int threadtest4(int, char **);` to [`test.h`](os161-base-2.0.3/kern/include/test.h).
  - Add `"[tt4] Thread test 4                 ",` to `testmenu` in [`menu.c`](os161-base-2.0.3/kern/main/menu.c).
  - Add `{ "tt4",	threadtest4 },` to `cmdtable` in [`menu.c`](os161-base-2.0.3/kern/main/menu.c).
- Use this new test in [`ci.yml`](.github/workflows/ci.yml) by adding the line `sys161 -X kernel 'tt4 pass;q'` to multiple steps in [`ci.yml`](.github/workflows/ci.yml).

# 29 Oct 2025
- Implement the system call `_exit()` by making the following changes:
  - Create the file [`progargs.c`](os161-base-2.0.3/kern/thread/progargs.c).
  - Create the file [`progargs.h`](os161-base-2.0.3/kern/include/progargs.h).
  - Create the file [`proc_syscalls.c`](os161-base-2.0.3/kern/syscall/proc_syscalls.c).
  - Use `SYS__exit` and `sys__exit()` in the function `syscall()` in [`syscall.c`](os161-base-2.0.3/kern/arch/mips/syscall/syscall.c).
  - Add the line `file      thread/progargs.c` to [`conf.kern`](os161-base-2.0.3/kern/conf/conf.kern).
  - Add the line `file      syscall/proc_syscalls.c` to [`conf.kern`](os161-base-2.0.3/kern/conf/conf.kern).
  - Add the line `__DEAD int sys__exit(int exitcode, int errnovalue);` to [`syscall.h`](os161-base-2.0.3/kern/include/syscall.h).
  - Add field `t_pa` to `struct thread` in [`thread.h`](os161-base-2.0.3/kern/include/thread.h).
  - Add functions `thread_fork_pa()` and `thread_exit_pa()` to the following files:
    - [`thread.c`](os161-base-2.0.3/kern/thread/thread.c)
    - [`thread.h`](os161-base-2.0.3/kern/include/thread.h)
  - Add the line `#include <progargs.h>` to [`thread.c`](os161-base-2.0.3/kern/thread/thread.c).
  - Add the line `thread->t_pa = NULL;` to `thread_create()` in [`thread.c`](os161-base-2.0.3/kern/thread/thread.c).
  - Add the line `sw t7, errno         /* for sys__exit(): store errno */` to [`syscalls-mips.S`](os161-base-2.0.3/userland/lib/libc/arch/mips/syscalls-mips.S).
  - Add the line `#include <progargs.h>` to [`menu.c`](os161-base-2.0.3/kern/main/menu.c).
  - Edit `cmd_progthread()` and `common_prog()` in [`menu.c`](os161-base-2.0.3/kern/main/menu.c).
- Use this new implementation in [`ci.yml`](.github/workflows/ci.yml) by adding the line `sys161 -X kernel 'p bin/true;q'` to multiple steps in [`ci.yml`](.github/workflows/ci.yml).

# 1 Nov 2025
- Replace the `<=` in `os161-base-2.0.3/userland/testbin/argtest/argtest.c` with `<`.
- Begin to implement the system call `write()` by making the following changes:
  - Create the file [`fd_syscalls.c`](os161-base-2.0.3/kern/syscall/fd_syscalls.c).
  - Use `SYS_write` and `sys_write()` in the function `syscall()` in [`syscall.c`](os161-base-2.0.3/kern/arch/mips/syscall/syscall.c).
  - Add the line `file      syscall/fd_syscalls.c` to [`conf.kern`](os161-base-2.0.3/kern/conf/conf.kern).
  - Add the line `ssize_t sys_write(int fd, const_userptr_t buf, size_t nbytes, int32_t *retval);` to [`syscall.h`](os161-base-2.0.3/kern/include/syscall.h).
  - Add the line `#include <progargs.h>` to [`test.h`](os161-base-2.0.3/kern/include/test.h).
  - Add parameter `struct progargs *pa` to `runprogram()` in [`test.h`](os161-base-2.0.3/kern/include/test.h).
  - Replace `runprogram(progname)` with `runprogram(progname, pa)` in [`menu.c`](os161-base-2.0.3/kern/main/menu.c).
  - Create `runprogram_add_pa_to_stack()` and use it in [`runprogram.c`](os161-base-2.0.3/kern/syscall/runprogram.c).

# 2 Nov 2025
- Reproduce one or more parts of an edit made on 4 May 2025 to a previous version of this repo. In that edit, [`dumbvm.c`](os161-base-2.0.3/kern/arch/mips/vm/dumbvm.c) was edited to fix the problem of "argument passing from menu not supported". (That quote is from the pre-edit version of `cmd_progthread()` in [`menu.c`](os161-base-2.0.3/kern/main/menu.c).) In *this* repo, however,
  - `runprogram_add_pa_to_stack()` in [`runprogram.c`](os161-base-2.0.3/kern/syscall/runprogram.c) was changed today in a manner similar to how `as_define_stack()` in [`dumbvm.c`](os161-base-2.0.3/kern/arch/mips/vm/dumbvm.c) was changed in that edit.
  - `runprogram()` in [`runprogram.c`](os161-base-2.0.3/kern/syscall/runprogram.c) was edited to compensate for today's changes.
- Add the line `sys161 -X kernel 'p testbin/add 1 2;q'` to multiple steps in [`ci.yml`](.github/workflows/ci.yml).
- Add the line `sys161 -X kernel 'p testbin/argtest foo bars;q'` to multiple steps in [`ci.yml`](.github/workflows/ci.yml).
- Add the line `sys161 -X kernel 'p testbin/palin;q'` to multiple steps in [`ci.yml`](.github/workflows/ci.yml).

