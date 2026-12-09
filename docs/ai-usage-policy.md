AI Usage Policy
===============

Moderate controlled AI usage is encouraged in Numstore but due to the highly
fragile nature of databases, heavy AI auditing and human driving is required.

Numstore's philosophy is: If you're going to use it, use it right. That's why
I've defined a series of skills in `.claude/skills`. When agents do work with
the code (and they will), they better do it following the evolving guidance
defined at the outset.

Every single line of code that goes into Numstore, whether written by a
human or AI, should get both human and AI eyes on it. AI is a
great code reviewer to find "fat fingered" mistakes and point out design
problems, but a _concious_ and critical thinking human should be driving
all decisions. There will never be a line of code in Numstore that hasn't
been re written by a human.

Things I ask AI to do:

- Add edge-case test scenarios to existing unit tests (reviewed before
  committing).
- Review an algorithm I've written and flag anything that looks wrong.
- Write formatting scripts, CI/CD glue, and other boilerplate I could write
  myself but would rather not.

Things I don't ask AI to do:

- Implement features.
- Delete or replace code I've written.
- Read a paper and implement the algorithm.

In practice, AI is useful for ideation, code review, and generating mundane
code I'll immediately refactor. Every algorithm in this codebase was written by
me.
