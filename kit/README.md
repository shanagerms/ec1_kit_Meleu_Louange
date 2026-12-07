# Evaluation continue pratique -- ISTILE C/C++ -- MELEU LOUANGE (matricule 24ISTILE4930)

Projet : noyau de calcul « Factures & Devis ».

## Commandes Windows (Invite de commandes / CMD)

Mon projet a ete construit et teste sous Windows. Dans CMD, depuis le dossier `kit` :

    make
    type data\devis_ct01.txt | devis.exe
    make test
    make recette
    make asan

Le Makefile conserve aussi une branche Linux/WSL pour la correction, mais les commandes ci-dessus sont celles a utiliser sous Windows.
Sous Windows, `make asan` utilise Clang et ses runtimes AddressSanitizer/UBSan depuis `C:\msys64\clang64\bin`. Si MSYS2 est installe ailleurs, le chemin peut etre adapte avec `CLANG64_BIN`.

## Etat d'avancement

| Exercice               | Etat | Remarque              |
| ---------------------- | ---- | --------------------- |
| 1 Montants             | fait | Tests visibles passes |
| 2 Numeros              | fait | Tests visibles passes |
| 3 Lettres              | fait | Bonus millions inclus |
| 4 Devis                | fait | Tests visibles passes |
| 5 Affichage et lecture | fait | Tests visibles passes |
