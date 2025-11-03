<!-- Copied from http://os161.org/resources/ -->

<!-- This file was created on 5 Oct 2025. -->

# OS/161 Guides and Resources
*[about OS/161](home.md) | [about System/161](home.md#about-system161) | [project news](news.md) | [publications](home.md#publications) | [license](LICENSE.md) | [credits](credits.md)*<br/>
*[download](download.md) | guides and resources | [documentation](documentation.md) | [for instructors](http://os161.org/instructors/) | [bugs](bugs.md) | [mailing lists](lists.md)*

## For students
If you are taking a class that uses OS/161, most likely your course staff has provided a working environment somewhere with System/161 and the OS/161 compiler and toolchain already installed. However, you might want to e.g. work from home, in which case you will need to [set up your own copy](setup.md).

To work on a source tree the size of OS/161 you will want to use [version control](http://en.wikipedia.org/wiki/Revision_control). Your course staff has probably told you which version control software they want you to use (so they can help you if you run into problems) -- use that. If not, any of the mainstream free systems ([Mercurial](http://mercurial.selenic.com/), [git](http://git-scm.com/), [Monotone](http://monotone.ca/), [Subversion](http://subversion.tigris.org/), and even [CVS](http://cvs.nongnu.org/)) are fine choices. Wikipedia has a [huge list of version control tools](http://en.wikipedia.org/wiki/Comparison_of_revision_control_software).

The first step is to set up your version control environment, unpack the OS/161 distribution, and commit the unmodified system as you got it. Then tag this version. This ensures you can refer to the unmodified code later if you need to. **Note: if you are taking a class, be sure to use the version of OS/161 distributed *by your course staff* rather than anything downloaded from this site.** It may include extra code or custom modifications. Or it may be a different version from what's posted here. In any case, failure to use what your course staff is expecting may lead to significant difficulties later.

Then you will want to [configure and build the system](building.md), then [boot the kernel](running.md) in System/161. You will also want to familiarize yourself with the [layout](layout.md) of the source tree. Then, once you start coding, the following further topics may be of use or interest:
- [Using gdb with System/161](gdb.md) (from the System/161 documentation)
- [Kernel profiling with System/161](prof.md) (from the System/161 documentation)
- [Using disks and SFS volumes](sfs.md)
- [Networking with System/161](networking.md) (from the System/161 documentation)

## For course staff
If you haven't used OS/161 before (as either staff or student) you probably should familiarize yourself with the [layout](layout.md) of the source tree. It is mostly BSDish with a few modernizations; it will seem fairly familiar.

Someone on the course staff will generally need to [set up the toolchain](setup.md) on the computer cluster where your students will be working. (If you already have a toolchain installed, consult the [update recommendations](updates.md).)

If you are switching from OS/161 1.x to OS/161 2.x, consult the [migration guide](migrate20.md). Because some things have been reorganized or renamed or just plain changed in 2.x, some course materials will probably need to be updated.

Further topics of interest:
- Canonical versions of the [programming assignments](assignments.md)
- Managing [local modifications](versioncontrol.md) to OS/161

## Instructors Only
This material is [in the instructors area](http://os161.org/instructors/resources/).
