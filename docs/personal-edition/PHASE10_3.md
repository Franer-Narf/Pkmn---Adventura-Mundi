# 10.3 — Hoenn y los textos comunes en español, con la campaña validada en las dos ROM

La historia de Hoenn, los textos comunes a las tres regiones y las funciones propias del juego están en español de España. Son 8.263 textos. La campaña de Hoenn se ha recorrido entera, de la partida nueva al Hall de la Fama y la vuelta a casa, en la ROM inglesa y en la española, sin repetir ningún tramo.

La ROM inglesa no cambia. Los diálogos de Kanto y Johto siguen en inglés en ambas ROM hasta 10.4 y 10.5.

## Decisión de Franer

«Vamos con la 10.3: Validación de la campaña completa de Hoenn en ambos idiomas.» Franer autorizó después empezar la 10.4 en paralelo.

## Textos

| Bloque | Textos | Origen principal |
|---|---:|---|
| Hoenn: mapas, personajes, televisión, Diario de Historia | 4.751 | Base Hispana, adaptado |
| Comunes: Tránsito Mundial, torneos, Red de Combate, Pokémon especiales, tutores, bayas, concursos | 3.512 | Base Hispana y redacción propia |
| **Total** | **8.263** | |

Base Hispana no cubría 1.101 textos, que se han redactado. Casi todos son de funciones propias. También se han vuelto a repartir las líneas de 552 diálogos que no cabían en el cuadro.

El letrero «FRONTIER» del Tránsito Mundial dice ahora «FRENTE». Los rótulos GYM y MART de los edificios se dejan en inglés, igual que en Base Hispana.

## Campaña de Hoenn

Un jugador automático recorre los 84 tramos de la historia pulsando botones en mGBA. Lee los diálogos, combate y comprueba las variables de historia al final de cada tramo.

| ROM | Comprobaciones | Pasos | Combates con entrenadores | Combates salvajes | Tramos repetidos |
|---|---:|---:|---:|---:|---:|
| Inglesa | 87/87 | 10.948 | 157 | 145 | 0 |
| Española | 87/87 | 10.940 | 158 | 161 | 0 |

En los diálogos leídos durante la partida española no apareció ninguna frase en inglés. Tampoco hubo cierres ni bloqueos.

**Lo que esta prueba no demuestra.** El jugador automático recibe tres Pokémon de nivel 100 (Mewtwo, Rayquaza y Ho-Oh) y se cura tras cada combate con el menú de depuración. Valida que la historia avanza y se lee bien, pero no la dificultad ni el ritmo. Eso se comprueba en 10.8, cuando Franer juegue las campañas.

El recorrido heredado se ha ajustado a este juego:

- La partida nueva empieza en el camión de la mudanza, con un Huevo en el equipo.
- El escalado de rivales, siempre activo, obliga a llevar tres Pokémon fuertes. Con dos, el primer intento se detuvo en el combate doble de Vito y Leti.
- Reconoce en español las preguntas sobre motes, guardado y Pokénav.

## Revisión en pantalla

Se revisaron en láminas los mensajes del Tránsito Mundial, la Red de Combate, los torneos y los Pokémon especiales. El Diario de Historia se abrió en tres momentos de la campaña y en todas sus páginas. Las líneas largas se detectan con la herramienta nueva `tools/localization/widths.py`, que mide cada diálogo con las letras reales del juego.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| ROM inglesa | ROM, ELF y mapa idénticos a los de 10.1 |
| ROM española | Compila; es la misma ROM que recorrió la campaña |
| `check.py --require 10.2 --require 10.3` | PASS, 0 infracciones |
| `widths.py` | PASS, 0 líneas fuera del cuadro |
| `inventory.py --verify-rom`, en las dos ROM | PASS, 0 textos fuera del inventario |
| Partida inglesa → española → inglesa | Equipo, objetos, flags, dinero, nombre, posición y versión 16/AMND iguales en cada paso |
| Partida española → inglesa → española | Igual |
| `tools/verify_arceus_exclusion.py` | PASS, 18/18 |
| `test/validate-host.py` | 33/44, los mismos 11 fallos que en 10.1; se tratan en 10.7 |

No se repitieron los 374 recorridos de mGBA de 10.2. La parte que falla en las dos ROM se trata en 10.7.

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `3a089b757210e8f32e275a242d7a95332c68a1535cf2f5650ca49371d5e3c0c6` |
| ELF inglés | `f83f0d6b041e8f9d4eef918fa1ee75de25329281a008f1eacb0a6c2da3b7c9ee` |
| Mapa inglés | `065fa0be402b0b3f30083ac48307250ed6d40a06674985cd3af0100ee26d24fa` |
| ROM española | `2be3ec0fcd4f0884910c2f03a2f5527dd0ca46d67132621ed92ae296ad49e3e3` |
| ELF español | `209706f400f6ad462ddc838f8e8bffe60165f37678d37f020e12e87cca386c56` |
| Mapa español | `8b63b9cc6e63ed9553ba99a5d930b31c270478302f76f4a9771140af35f7d91b` |

## Queda anotado

- **Ocho diálogos en español dentro de la ROM inglesa.** El puerto de Ciudad Calagua muestra en español las frases de Isla Privada y del chalé (`LilycoveCity_Harbor_Text_PrivateIsland*` y `Chalet*`). Ya era así antes de la Fase 10. Corregirlo cambia la ROM inglesa, así que se propone para 10.7.
- **`RegionalTournament_Text_RoundStatus`.** En 10.2 se dijo que este aviso de anchura se corregiría aquí. La versión española ya cabe. En la inglesa se deja como está para no cambiar la ROM y pasa a 10.7.
- **Teclado sin Ñ ni tildes.** Al poner nombres y motes. Se revisa en 10.6.

## Reproducción

Desde `game/`:

```sh
make modern -j4
python3 tools/localization/build_es.py
python3 tools/localization/check.py --require 10.2 --require 10.3
python3 tools/localization/widths.py
python3 test/overworld/johto-playthrough/run.py --campaign hoenn --rom pokemonworld.gba --elf pokemonworld.elf --timeout 14000
python3 test/overworld/johto-playthrough/run.py --campaign hoenn --rom pokemonworld-es.gba --elf build/es/pokemonworld-es.elf --symbols build/es/test/overworld/lua/symbols.lua --timeout 14000
```

Las ROM no se publican en el repositorio.
