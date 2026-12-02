# Text User Interface

![A data-structures project built on the TUI, with overlapping windows and an open menu](screenshot.png)

A windowing text user interface for DOS, in the style of Borland's own tools: overlapping
windows with z-order and shadows, moving and resizing, menus and common dialogs, in 80 by 25
text mode. I wrote it in 1997 with Borland C/C++ 3.0, before I knew Borland had made
[Turbo Vision](https://en.wikipedia.org/wiki/Turbo_Vision) free that same year, and used it in
nearly every school project afterward. These are four data-structures course projects built
on it, with source:

- `campos1/`, `campos2/`: how a C `struct`'s fields lay out in memory (*campos* means fields).
- `pilas/`: queues, simulating checkout lines (*cajas*), including priority queues
  (*pilas* means stacks).
- `arboles/`: trees (*árboles*), holding customers and invoices.

## Run it

With [DOSBox Staging](https://www.dosbox-staging.org), from a project folder: `dosbox ARBOLES.EXE` (or `CAMPOS.EXE`, `COLAS.EXE`).

## Read more

[Text User Interface](https://kronuz.github.io/projects/early-work/tui/) on my blog.

Part of my [early work](https://kronuz.github.io/projects/early-work/), the projects from my first website, recovered from an old backup.

Released under the MIT license, see `LICENSE`.
