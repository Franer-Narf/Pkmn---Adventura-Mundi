# Pokédex regional propuesta

[La lista](pokedex.tsv) respeta los índices 1 a 210 de [pret, pokeplatinum 25e2ded8](https://github.com/pret/pokeplatinum/blob/25e2ded837610b4e2606528beead512eaa8d4ef9/res/pokemon/sinnoh_pokedex.json). El índice 0 del archivo contiene a Arceus y queda fuera de las 210 entradas numeradas. S-02 elimina además los números 146 a 150 y 210. Quedan 204 entradas. La primera columna propone su orden regional sin cambiar identificadores existentes.

Manaphy es el único opcional del apartado 7.4 presente en la lista original. Existe en `include/constants/species.h` pero su familia sigue apagada hasta CX-14. Las otras 203 entradas tienen registro activo en la ROM inglesa de CX-2. Phione, Regigigas, Cresselia, Heatran, Darkrai y Shaymin también son opcionales del apartado 7.4 y quedan fuera del orden de Platino. El criterio de completitud de los opcionales sigue siendo una propuesta.
