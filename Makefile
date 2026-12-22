CC ?= gcc
CFLAGS ?= -O3 -march=native -ffast-math
BINS = bin/sm bin/sl bin/sh bin/sp bin/pw bin/ly bin/ideas

all: $(BINS)
bin/sm: src/search_market.c
bin/sl: src/scale_and_learning.c
bin/sh: src/sharing.c
bin/sp: src/sharing_prices.c
bin/pw: src/price_war.c
bin/ly: src/lying.c
bin/ideas: src/ideas.c
$(BINS):
	@mkdir -p bin
	$(CC) $(CFLAGS) -o $@ $< -lm

results: all
	bash scripts/run_all.sh
figures:
	python3 scripts/make_figures.py
paper:
	cd paper && latexmk -pdf -interaction=nonstopmode paper.tex
clean:
	rm -rf bin
.PHONY: all results figures paper clean
