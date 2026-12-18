PY ?= python3

all:
	$(PY) -I tools/rom.py extract
	$(PY) -I tools/rom.py build

clean:
	rm -rf build

.PHONY: all clean

match: all
	$(PY) -I tools/match.py

.PHONY: match
