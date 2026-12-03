# Builds the MRNet API Programmer's Guide, docs/manual-latex/mrnet.tex, to
# PDF.  Needs only pdflatex (TeX Live with the "recommended" collections; see
# README.md).  Run from the top level as "make docs", or here as "make".
#
#   make            build $(BUILDDIR)/mrnet.pdf
#   make clean      remove $(BUILDDIR)
#
# Nothing is written to the source directory: pdflatex reads the manual in
# place and -output-directory sends what it creates to $(BUILDDIR).

PDFLATEX ?= pdflatex
BUILDDIR ?= build
MAX_PASSES ?= 5
# Overfull lines narrower than this are not reported: 72.27pt is the 1in
# margin, the point at which a line stops protruding into the margin and
# starts running off the paper (the Dyninst manuals use the same limit).
MAX_OVERFULL_PT ?= 72.27

SRCDIR := manual-latex
SOURCES := $(wildcard $(SRCDIR)/*.tex $(SRCDIR)/API/*.tex $(SRCDIR)/examples/*) \
           $(SRCDIR)/paradyn_logo.pdf ../VERSION

# The release and its date, from the first two fields of ../VERSION
# ("5.0.1  12/10/2015").  The date is printed as "December 2015".
RELEASE := $(word 1,$(shell cat ../VERSION))
RELDATE := $(word 2,$(shell cat ../VERSION))
RELMONTH := $(shell date -d '$(RELDATE)' '+%B %Y' 2>/dev/null || echo '$(RELDATE)')

# pdflatex runs from $(SRCDIR), so the output directory is given absolutely.
OUTDIR = $(abspath $(BUILDDIR))
LATEX = cd $(SRCDIR) && $(PDFLATEX) -interaction=nonstopmode -halt-on-error \
        -file-line-error -output-directory=$(OUTDIR) -jobname=mrnet \
        '\def\MRNetRelease{$(RELEASE)}\def\MRNetDate{$(RELMONTH)}\input{mrnet.tex}'

.PHONY: all clean
all: $(BUILDDIR)/mrnet.pdf

# Run pdflatex until the cross-references settle: the .aux, .toc and .out
# files are written by one pass and read by the next, so repeat until they
# stop changing (at most $(MAX_PASSES) passes).  Then report what the log
# says is wrong: warnings, missing characters, overfull pages, and lines
# wider than MAX_OVERFULL_PT past the margin.
$(BUILDDIR)/mrnet.pdf: $(SOURCES)
	@command -v $(PDFLATEX) >/dev/null 2>&1 || { \
	  echo "error: $(PDFLATEX) not found; it is needed to build the manual (see docs/README.md)" >&2; exit 1; }
	@mkdir -p $(BUILDDIR)
	@pass=0; prev=; \
	while :; do \
	  pass=$$((pass + 1)); \
	  echo "pdflatex pass $$pass"; \
	  ( $(LATEX) ) >/dev/null 2>&1 || { \
	    echo "error: pdflatex failed; see $(BUILDDIR)/mrnet.log" >&2; \
	    grep -A3 '^.*:[0-9]*: \|^!' $(BUILDDIR)/mrnet.log >&2; exit 1; }; \
	  state=$$(cat $(BUILDDIR)/mrnet.aux $(BUILDDIR)/mrnet.toc $(BUILDDIR)/mrnet.out 2>/dev/null | cksum); \
	  if [ "$$state" = "$$prev" ] && ! grep -q 'Rerun to get' $(BUILDDIR)/mrnet.log; then break; fi; \
	  if [ $$pass -ge $(MAX_PASSES) ]; then \
	    echo "error: cross-references still changing after $$pass passes" >&2; exit 1; fi; \
	  prev=$$state; \
	done
	@awk -v max=$(MAX_OVERFULL_PT) ' \
	  /(LaTeX|Package [^ ]+|Class [^ ]+) Warning|^pdfTeX warning|^Missing character/ { print; n++; next } \
	  /^Overfull \\vbox/ { print; n++; next } \
	  /^Overfull \\hbox/ { w = $$3; sub(/^\(/, "", w); sub(/pt$$/, "", w); \
	                        if (w + 0 > max + 0) { print; getline; print; n++ } } \
	  END { if (n) print n " warning(s); see $(BUILDDIR)/mrnet.log" }' $(BUILDDIR)/mrnet.log
	@echo "built $(BUILDDIR)/mrnet.pdf"

clean:
	rm -rf $(BUILDDIR)
