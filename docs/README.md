# MRNet manual

The MRNet API Programmer's Guide, in LaTeX, built to PDF by `make docs`.

The LaTeX was converted from the HTML that FrameMaker exported for the
5.0.1 manual, the last one published; the FrameMaker source of that
release is not available.  The layout and the macros follow the Dyninst
manuals (`docs/` in the Dyninst repository).

## Directory structure

```
docs/
  README.md               this file
  Makefile                builds build/mrnet.pdf
  manual-latex/
    mrnet.tex             the document: preamble, title page, then each part in order
    manual_commands.tex   preamble, \lstset, and the apient/\apidesc/\code macros
    manual_frontpage.tex  title page
    paradyn_logo.pdf      the logo on the title page
    1-Introduction.tex    the numbered sections, one file each
    ...
    4-API.tex             the API reference, which \inputs one file per class:
    API/cpp-<Class>.tex     the C++ API
    API/c-<Class>.tex       the lightweight back-end's C API
    A-Building.tex        the appendices, one file each
    ...
    examples/             listings the manual typesets with \lstinputlisting
```

## Building

Needs `pdflatex`.  On Debian or Ubuntu:

```
apt install texlive-latex-base texlive-latex-recommended texlive-latex-extra \
            texlive-fonts-recommended texlive-pictures
```

on Fedora:

```
dnf install texlive-collection-latexrecommended \
            texlive-collection-fontsrecommended \
            texlive-collection-pictures
```

Then, from the top-level directory,

```
make docs
```

or `make` in this directory.  The PDF is `docs/build/mrnet.pdf`; `make clean`
here removes `docs/build`.  Nothing is written to `manual-latex/`.

The release and date on the title page are taken from the top-level `VERSION`
file.

### What gets checked

pdflatex is run until the cross-references stop changing.  The log is then
searched, and reported are LaTeX, package and class warnings (an undefined
reference, for one), characters missing from the font, overfull pages, and
lines that run more than `MAX_OVERFULL_PT` (72.27pt, the width of the margin)
past the right margin.  The checks report; they do not fail the build.

### Variables

| variable | default | description |
|:---------|:--------|:------------|
| `PDFLATEX` | `pdflatex` | The pdflatex to run. |
| `BUILDDIR` | `build` | Where the PDF and pdflatex's other files go. |
| `MAX_PASSES` | `5` | Give up if the cross-references are still changing after this many passes. |
| `MAX_OVERFULL_PT` | `72.27` | Report an overfull line only when it is wider than this. |

## Writing

- An API entry is an `apient` block holding the declaration verbatim (it is
  set in bold Courier), followed by one `\apidesc{...}` per paragraph of its
  description.
- Tables are `longtable`s with fixed column widths, using the `L` (ragged
  right) and `C` (centered) column types from `manual_commands.tex`.
- `\code{...}` is for identifiers, file names and other literal text in prose.
  Escape `_`, `$`, `%`, `#`, `&`, `{` and `}` with a backslash; a line may
  break after any `\_`.
- Code examples are `lstlisting` blocks.  `style=numbered` numbers the lines,
  for a listing the text refers to by line number; `style=indented` indents
  code that belongs to the API entry above it; `style=plain` turns off the C++
  highlighting, for topology files and shell commands.
- Label a section `sec:...` (`app:...` in an appendix), a figure `fig:...` and
  a table `tab:...`.  Refer to them with `\secref`, `\appref`, `\figref` and
  `\tabref`, which word the reference as the FrameMaker manual did
  ("“C++ API Reference” on page 7", "Appendix E: “Format Strings” on page 37",
  "Figure 1", "Table 3 on page 39"), and to an API entry with
  `\apiref{label}{name}`.
- Caption a figure with `\figurecaption` and a table with `\tablecaption`:
  they also list it in the table of contents, under its section.
