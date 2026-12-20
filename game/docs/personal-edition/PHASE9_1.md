# 9.1 — Auditoría del plantel y la Pokédex

Auditoría de `adventura-8.5-stable` (`95f5d4d6`). La ROM, el ELF y el mapa de enlace son los mismos que en 8.5. El cierre añade el analizador, las pruebas dirigidas y la documentación de RF-15, RF-36, V32-13, O-12 y P-01.

## Censo del cartucho

| Medición | Resultado |
|---|---:|
| Ranuras enlazadas de `gSpeciesInfo` | 1.582 |
| Registros con datos, incluidos los internos `NONE` y huevo | 593 |
| IDs de Pokémon habilitados con entrada nacional | 591 |
| Entradas nacionales distintas habilitadas | 430 |
| Entradas exigidas por `HasAllMons` | 426 |
| Entradas con vía estática en solitario | 404, de las cuales 401 son exigidas |
| Entradas exigidas sin vía localizada | **25** |
| Formas regionales enlazadas | 46, sin ruta en solitario acreditada para ellas |
| Megaevoluciones enlazadas | 54, con 40 vías temporales identificadas |
| Descripciones presentes en la tabla habilitada | 591/591 |

`HasAllMons` deduplica por número nacional y omite Mew, Celebi, Jirachi y Deoxys como singulares opcionales. Se localizaron vías para Mew, Celebi y Deoxys. Jirachi carece de fuente propia localizada y queda fuera de las 25 carencias obligatorias. Arceus y sus 17 formas tienen registros vacíos. Las formas, disfraces y megas con el mismo número nacional no añaden entradas obligatorias.

La inspección cruzó 249 IDs con encuentros enlazados, 71 IDs con fuentes por script o eventos revisados, 17 intercambios locales con donante y receptor enlazados y 301 rutas evolutivas. Los recuentos se solapan. En los encuentros se distinguen hierba, Surf, pesca por caña, Golpe Roca o árboles y DexNav. Se conservan las vías de huevo, fósiles, brotes, errantes y premios. El rastreo sigue regalos, crianza y evoluciones habilitadas, comprobando la disponibilidad de los objetos y el manejador de uso en la bolsa para las evoluciones con objeto. Incluye la vía de belleza de Feebas a Milotic y separa sus alternativas de Escama Bella e intercambio. La alimentación con Pokécubos se acreditó mediante las rutinas existentes. El recorrido completo de Feebas a Milotic queda sin ejecución individual en mGBA.

La clausura acredita 412 IDs de captura, entrega, crianza o evolución, que corresponden a las 404 entradas. El alcance es estático y se apoya en pruebas representativas. Los scripts con decisiones de campaña y los eventos raros se revisan por su fuente, sin modelar todas las combinaciones de banderas ni simular cada captura. Para las megas se exige una base obtenible y una vía al activador. Se separan las 14 sin vía confirmada, aunque estén enlazadas. Las formas transitorias, las variantes de personalidad, las formas temáticas y los cambios por objeto figuran por separado en el inventario. No se hallaron componentes circulares entre las dependencias de las carencias de evolución e intercambio local. Se comprobó que la recompensa por completar la Pokédex del Hub es un Caramelo Raro. Ninguna de las vías de obtención auditadas depende de ese premio.

## Carencias para 9.2

| Causa | Entradas exigidas afectadas |
|---|---|
| Sin origen para el progenitor | Meditite y Medicham. Medichamita tiene una vía independiente y eso no permite obtener al Pokémon base. |
| Objeto evolutivo sin fuente accesible auditada | Roserade, Togekiss y Sylveon (Piedra Día), Mismagius y Honchkrow (Piedra Noche), Gallade y Froslass (Piedra Alba), Glaceon (Piedra Hielo), Rhyperior (Protector), Porygon-Z (Disco Extraño), Dusknoir (Tela Terrible) y Kleavor (Mineral Negro). |
| Objeto disponible como equipo sin acción evolutiva desde la bolsa | Electivire (Electrizador de Electabuzz) y Magmortar (Magmatizador de Magmar). El intercambio externo no es una vía jugable. Protector, Disco Extraño y Tela Terrible también carecen del manejador de evolución desde la bolsa. |
| Predecesor regional sin fuente auditada | Obstagoon, Perrserker, Cursola, Sirfetch’d, Mr. Rime, Sneasler, Overqwil y Clodsire. Sus predecesores enlazados son Linoone, Meowth, Corsola, Farfetch’d y Mr. Mime de Galar, Sneasel y Qwilfish de Hisui y Wooper de Paldea. |
| Doble condición fuera del recorrido actual | Ursaluna. El Bloque de Turba carece de fuente y la ruta exige Hisui. |

Los 10 números de Hoenn sin vía localizada al final de la auditoría incluyen nueve exigidos para completar la Pokédex y Jirachi, opcional. Se conservan los 214 en el cálculo internacional. Las 14 megas sin vía confirmada y las formas alternativas sin fuente constan aparte y no elevan el recuento de carencias nacionales.

## Internacional y coherencia de la interfaz

El listado Hoenn enlazado tiene **214 entradas distintas**. El requisito es **107 capturadas**, además de la Liga de Hoenn y la autorización de Abedul. Los encuentros ordinarios de mapas de Hoenn aportan 105 entradas sin recurrir al Safari, misiones de islas, mapas prototipo, Frente Batalla ni al DexNav. Silcoon y Cascoon están en ese conjunto. Sus ramas enlazadas permiten obtener Beautifly y Dustox al nivel 10, con lo que el límite inferior llega a 107. Se comprobaron en mGBA 107 sin Liga, Liga con 106, Liga con 107, ferri y Guardar y Continuar.

La Pokédex ofrece la lista regional de Hoenn y la nacional. Los recuentos regionales de Kanto y Johto y el visor de hábitats usan ámbitos regionales. El selector existente cambia entre Hoenn y nacional y admite las páginas de ficha, área, evolución y formas. Al derrotar una especie se marca vista al volver al campo. La captura registra vista y capturada.

La auditoría localizó dos diferencias de representación que se dejan registradas. El mapa de área consulta las tablas normales y los errantes, pero omite las tablas exclusivas del DexNav. El fichero de hábitats identifica 183 pares especie/mapa con DexNav y sin encuentro normal para ese mismo par. Algunos comparten sección con un mapa que sí tiene encuentros normales. La página de evoluciones también puede mostrar «Trading» o el nombre de un objeto de una ruta enlazada aunque esa vía de intercambio, ese objeto o su manejador no estén disponibles. La revisión de terreno produjo avisos, incluidas tablas de Surf y pesca fuera del agua alcanzable en las salas de marea baja de Shoal Cave. Se conservaron como pistas de hábitat, sin tratarlas como faltas nacionales si la especie tiene otra vía.

## Validación sobre la ROM de 8.5

| Prueba | Resultado |
|---|---:|
| Internacional, Abedul, corte 106/107, ferri y guardado | 33/33 |
| Captura real con una Master Ball de prueba y marcas de la Pokédex | 14/14 |
| Hábitats de Pidgey y Zubat, derrota sin captura y reapertura de la ficha en Johto y Kanto | 14/14 |
| Formas de Pikachu y navegación Hoenn/nacional mediante el selector | 12/12 |
| Pesca en Ruta 104, Surf en Ruta 41 y búsqueda DexNav en hierba | 19/19, 15/15 y 5/5 |
| Regalos de Johto, intercambio local de Tangela y crianza ordinaria | 30/30, 9/9 y 26/26 |
| Eclosión del huevo inicial de Latios | 12/12 |
| Evoluciones desde la bolsa, incluyendo Cordón Unión, y alimentación con Pokécubos | 45/45, 16/16 y 30/30 |
| Legendarios sin duplicación entre islas de distintas regiones | 65/65 |
| Auditoría de scripts legendarios y exclusión compilada de Arceus | 49 scripts, 0 avisos sin revisar y 27 clasificados. Arceus 18/18 |
| ABI | 85/85 |

Las pruebas usan guardados propios desechables o una partida nueva. Los warps, banderas o inventarios iniciales de prueba preparan los escenarios. El jugador usa las interfaces y el motor de la ROM para pescar, navegar, combatir, recibir, alimentar y evolucionar.

Los resultados exploratorios del caso amplio `EvolutionMashStress` (159/163) presentaron cuatro discrepancias del acompañante con ese fixture. El escenario específico de Piedra Trueno pasó 16/16. El recorrido combinado con solo un huevo en las islas (`EggOnlyIslandLegends`, 26/35) abrió los encuentros de Deoxys, pero el controlador no completó la salida de la segunda batalla y alteró el punto de partida del tramo siguiente. Se conserva ese resultado sin validarlo como recorrido completo.

## Recursos y hashes

La ROM enlazada mantiene 23.192.752 B, EWRAM 239.552 B, IWRAM 28.228 B y SaveBlock2 3.924 B con 44 B de margen. No se incorporaron recursos de juego ni se reasignó guardado. Se reutilizó el bundle comprobado de 8.4 y 8.5.

| Artefacto | SHA-256 |
|---|---|
| ROM | `541d676d050aaa81f2e545f818e91bfc8239371dae7472ef408d7f2dd40adbbc` |
| ELF | `7a6c3d156b848c98c895ed5b29c6036b466581e9bf0e8ce268741857d66fe73c` |
| Mapa de enlace | `b66ff4cacb2df5129147dce4dd95fe54d0f9419d9480b0678ac8dad29f08b4d5` |

## Reproducción

Desde `game/`, con las herramientas ARM y mGBA headless activadas. El inventario genera `plantel.tsv`, `carencias.tsv`, `objetos.tsv`, `habitats-dexnav.tsv` y `resumen.json`. El caso de Hoenn parte de una partida nueva. Las otras pruebas reutilizan las copias propias de 8.2 (`6a2c2ee9af7631b6a3a935d05615847c2afd65806bdf17eac5bba35c970b4fea`) o 7.9 (`502d98214e00f6811da65b15e325a6158460b7715d8fcd2fb29fee36a14beb87`).

```sh
work=.cache/phase9-1
bundle=.cache/phase8-4/bundle
hub=.cache/phase8-2/competition.raw.sav
travel=.cache/phase7-9-final/travel.raw.sav
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
python3 test/overworld/AuditPokedex.py --out "$work/census"
python3 test/hoenn_dex_reachability.py
python3 test/overworld/AuditLegends.py --check
python3 test/overworld/AuditWaterEncounters.py
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/SavePatch.py --probe
run_case() {
  suite=$1
  shift
  python3 test/overworld/NativeRunner.py run "test/overworld/lua/$suite.lua" "$bundle/pokemonworld.gba" \
    "$@" --bundle "$bundle" --out "$work/runs" --case-name "$suite" --timeout 600
}
run_case HoennInternational
run_case AdventuraStarterEggSteps
for suite in CatchSwapMailHolder PokedexAreaAfterBattle SpecialDexFormsNav Route41SurfArrival \
  JohtoGiftReceipts NormaTangelaTrade HeldItemTradeEvolution PokeblockFeedScene LegendWorldGuards; do
  run_case "$suite" "$hub"
done
run_case FishingAcrossRegions "$hub" --env 'PW_FISH_ONLY=hoenn Route 104'
run_case DexNavFogGrass "$hub" --env PW_DFG_ONLY=clear_day
run_case EvolutionMashStress "$travel" --env 'PW_EVO_ONLY=stone evolution from the bag'
run_case DaycareFullPartyEgg "$travel" --env PW_PHASE7_CHAIN=1 --env PW_DAYCARE_PENDING_SAVE=1
```

El inventario generado y las capturas representativas se entregan en `/workspace/shared/Adventura-9.1/`.
