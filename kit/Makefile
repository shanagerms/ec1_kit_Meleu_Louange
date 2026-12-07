# Makefile -- Evaluation continue pratique (ISTILE, C/C++ et POO)
# Sous Windows, lancer les commandes depuis l'Invite de commandes (CMD).
.DEFAULT_GOAL := all
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O1 -g -Isrc -Itests
SRC      := src/montants.cpp src/numeros.cpp src/lettres.cpp src/devis.cpp src/affichage.cpp src/affichage_fourni.cpp
EX       := ex1 ex2 ex3 ex4 ex5

ifeq ($(OS),Windows_NT)
PROGRAM  := devis.exe
EXE      := .exe
CLANG64_BIN ?= C:/msys64/clang64/bin
SANITIZER_CXX ?= $(CLANG64_BIN)/clang++.exe

ensure-bin:
	@if not exist bin mkdir bin

devis: $(PROGRAM)

test: $(addprefix bin/,$(addsuffix $(EXE),$(EX)))
	@powershell -NoProfile -Command "$$failed = $$false; foreach ($$e in @('ex1','ex2','ex3','ex4','ex5')) { & (Join-Path (Get-Location) (Join-Path 'bin' ($$e + '.exe'))); if ($$LASTEXITCODE -ne 0) { $$failed = $$true } }; if ($$failed) { exit 1 }; Write-Output ''; Write-Output 'Les tests visibles ne sont qu''une partie du bareme (des cas supplementaires sont executes a la correction).'"

recette: $(PROGRAM) | ensure-bin
	@$(PROGRAM) < data\devis_ct01.txt > bin\devis_ct01.out
	@powershell -NoProfile -Command "$$nl = [string][char]10; $$crlf = [string][char]13 + $$nl; $$expected = [IO.File]::ReadAllText('attendu\devis_ct01.out').Replace($$crlf, $$nl); $$actual = [IO.File]::ReadAllText('bin\devis_ct01.out').Replace($$crlf, $$nl); if ($$actual -cne $$expected) { Write-Error 'ct01 : DIFFERENT'; exit 1 }; Write-Output 'ct01 : IDENTIQUE'"
	@$(PROGRAM) < data\devis_exonere.txt > bin\devis_exonere.out
	@powershell -NoProfile -Command "$$nl = [string][char]10; $$crlf = [string][char]13 + $$nl; $$expected = [IO.File]::ReadAllText('attendu\devis_exonere.out').Replace($$crlf, $$nl); $$actual = [IO.File]::ReadAllText('bin\devis_exonere.out').Replace($$crlf, $$nl); if ($$actual -cne $$expected) { Write-Error 'exonere : DIFFERENT'; exit 1 }; Write-Output 'exonere : IDENTIQUE'"
	@$(PROGRAM) < data\devis_hostile.txt > bin\devis_hostile.out
	@powershell -NoProfile -Command "$$nl = [string][char]10; $$crlf = [string][char]13 + $$nl; $$expected = [IO.File]::ReadAllText('attendu\devis_hostile.out').Replace($$crlf, $$nl); $$actual = [IO.File]::ReadAllText('bin\devis_hostile.out').Replace($$crlf, $$nl); if ($$actual -cne $$expected) { Write-Error 'hostile : DIFFERENT'; exit 1 }; Write-Output 'hostile : IDENTIQUE'"
	@$(PROGRAM) < data\devis_erreurs.txt > nul 2> bin\devis_erreurs.err || echo Le rejet du fichier invalide est attendu
	@powershell -NoProfile -Command "$$nl = [string][char]10; $$crlf = [string][char]13 + $$nl; $$expected = [IO.File]::ReadAllText('attendu\devis_erreurs.err').Replace($$crlf, $$nl); $$actual = [IO.File]::ReadAllText('bin\devis_erreurs.err').Replace($$crlf, $$nl); if ($$actual -cne $$expected) { Write-Error 'erreurs : DIFFERENT'; exit 1 }; Write-Output 'erreurs : IDENTIQUE'"

clean:
	@if exist bin rmdir /s /q bin
	@if exist $(PROGRAM) del /q $(PROGRAM)

asan:
	$(MAKE) clean
	set "PATH=$(CLANG64_BIN);%PATH%" && $(MAKE) CXX="$(SANITIZER_CXX)" CXXFLAGS="$(CXXFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer" test

else
PROGRAM  := devis
EXE      :=

ensure-bin:
	@mkdir -p bin

test: $(addprefix bin/,$(addsuffix $(EXE),$(EX)))
	@set -e; for e in $(EX); do ./bin/$$e; done
	@printf '\nLes tests visibles ne sont qu''une partie du bareme (des cas supplementaires sont executes a la correction).\n'

recette: $(PROGRAM) | ensure-bin
	@./$(PROGRAM) < data/devis_ct01.txt > bin/devis_ct01.out
	@tr -d '\r' < attendu/devis_ct01.out > bin/devis_ct01.expected
	@cmp bin/devis_ct01.expected bin/devis_ct01.out && echo "ct01 : IDENTIQUE"
	@./$(PROGRAM) < data/devis_exonere.txt > bin/devis_exonere.out
	@tr -d '\r' < attendu/devis_exonere.out > bin/devis_exonere.expected
	@cmp bin/devis_exonere.expected bin/devis_exonere.out && echo "exonere : IDENTIQUE"
	@./$(PROGRAM) < data/devis_hostile.txt > bin/devis_hostile.out
	@tr -d '\r' < attendu/devis_hostile.out > bin/devis_hostile.expected
	@cmp bin/devis_hostile.expected bin/devis_hostile.out && echo "hostile : IDENTIQUE"
	@if ./$(PROGRAM) < data/devis_erreurs.txt > /dev/null 2> bin/devis_erreurs.err; then echo "Le fichier invalide a ete accepte"; exit 1; fi
	@tr -d '\r' < attendu/devis_erreurs.err > bin/devis_erreurs.expected
	@cmp bin/devis_erreurs.expected bin/devis_erreurs.err && echo "erreurs : IDENTIQUE"

clean:
	@rm -rf bin
	@rm -f $(PROGRAM)

asan:
	$(MAKE) clean
	$(MAKE) CXXFLAGS="$(CXXFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer" test
endif

$(PROGRAM): $(SRC) src/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

# Chaque exercice a son test, lie uniquement aux fichiers dont il a besoin.
bin/ex1$(EXE): tests/test_ex1.cpp src/montants.cpp | ensure-bin
	$(CXX) $(CXXFLAGS) -o $@ $^
bin/ex2$(EXE): tests/test_ex2.cpp src/numeros.cpp | ensure-bin
	$(CXX) $(CXXFLAGS) -o $@ $^
bin/ex3$(EXE): tests/test_ex3.cpp src/lettres.cpp | ensure-bin
	$(CXX) $(CXXFLAGS) -o $@ $^
bin/ex4$(EXE): tests/test_ex4.cpp src/devis.cpp src/montants.cpp | ensure-bin
	$(CXX) $(CXXFLAGS) -o $@ $^
bin/ex5$(EXE): tests/test_ex5.cpp src/affichage.cpp src/affichage_fourni.cpp src/devis.cpp src/montants.cpp | ensure-bin
	$(CXX) $(CXXFLAGS) -o $@ $^

.PHONY: all test recette asan clean ensure-bin
all: $(PROGRAM)
