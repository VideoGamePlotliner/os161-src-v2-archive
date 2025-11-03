<!-- Copied from http://os161.org/bugs.html -->

<!-- This file was created on 5 Oct 2025. -->

# OS/161 Bugs
*[about OS/161](home.md) | [about System/161](home.md#about-system161) | [project news](news.md) | [publications](home.md#publications) | [license](LICENSE.md) | [credits](credits.md)*<br/>
*[download](download.md) | [guides and resources](resources.md) | [documentation](documentation.md) | [for instructors](http://os161.org/instructors/) | bugs | [mailing lists](lists.md)*

For now at least there isn't a formal bug database for OS/161. The bug count isn't too large.

As of OS/161 2.0.3 there are the following known issues:
- There is an increasing amount of evidence that the current CPU migration code is not good enough.
- The user-level malloc is horribly stupid and slow. It was originally meant to be an example of how a simple malloc might work, not one anyone would actually want to use.
- The shell is also limited, because it was originally solution code and therefore supposed to be comparable to what students might be expected to write.
- emufs does not support some operations, like remove or rmdir. This was a long-ago decision to help prevent destructive accidents.

As of System/161 2.0.8 there are no significant known bugs.

Bug reports should be sent to the author or via [this silly web form](http://www.eecs.harvard.edu/~syrah/contact/). Please be sure that what you're reporting is a bug and not something you're supposed to be implementing, or something deliberately left out to make the students' lives easier.
