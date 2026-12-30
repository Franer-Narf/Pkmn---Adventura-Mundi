## Ola 3B de Sinnoh

Compilación de la 2.5 a partir de `d35d8167` con las pruebas de CX-17B en `36df4a87`. Estas huellas SHA-256 identifican las ROM locales de prueba.

| ROM | SHA-256 |
| --- | --- |
| `adventuramundi.gba` | `cac513fce17fd452779055845fa8aa402dbe061a0b90d2722c8972bf2d331f77` |
| `adventuramundi-es-play.gba` | `f5f2121c7c0b7dec81f604d4dc7b6e9f2e34840c153dd9a177119b58e8facf61` |
| Control inglés v16 de `ecb5a409` | `a5cf5a59e9e831d9b3f3832392e29633355552649221329906fc5b9592a4628a` |

Desde `game/`, con el compilador ARM en el PATH y `MGBA_HEADLESS` apuntando al emulador del proyecto. Para la prueba cruzada, `V16_GAME` designa el directorio `game/` de una copia independiente de `ecb5a409` ya compilada con `make modern`. Se necesitan su ELF y sus herramientas de prueba junto con la ROM.

```bash
make modern -j8
python3 tools/localization/build_es.py --play
python3 tools/verify_arceus_exclusion.py
python3 tools/verify_arceus_exclusion.py --es
python3 test/overworld/SavePatch.py --probe
python3 tools/sinnoh/check_ids.py
python3 test/validate-host.py
for rom in adventuramundi.gba build/es/adventuramundi-es-play.gba
do
    python3 test/overworld/VerifyRegionalCatalogs.py --rom "$rom" --elf "${rom%.gba}.elf"
    python3 test/overworld/VerifySinnohMigration.py --previous "$V16_GAME" --rom "$rom"
done
```

Para repetir los recorridos con `python3 test/overworld/NativeRunner.py run`, se elige el guion en `test/overworld/lua/`, después la ROM y, si hace falta, la partida de prueba. Cada ejecución usa su propia copia.

| Guion | Partida | Opción |
| --- | --- | --- |
| `SinnohRegionMap.lua`, `SinnohFly.lua`, `SinnohEntry.lua`, `SinnohPersistence.lua` | Nueva | Sin parámetros extra |
| `SinnohHarbour.lua` | Nueva | Sin parámetros extra |
| `AdventuraFlyDestinations.lua` | Nueva | `--env PW_FLY_CASE=sinnoh` |
| `VsSeekerRematch.lua` | Nueva | `--env PW_SEEKER_CASE=sinnohTeam`. Repetir con `sinnoh` y `kanto` |
| `RegionalTournaments.lua` | `../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav` | `--env PW_CUP=sinnoh` |
| `SinnohSites.lua` | Nueva | `--env PW_PART=8` para la recarga y el salto de 700 días |

[Resultados y alcance de cada prueba](SINNOH.md#9-pruebas).

## 2.5 · Ari, Regio, experiencia y niveles salvajes

Compiladas ambas ROM sobre los cambios de A01, A03, A05, A10 y A12. Los comandos de construcción siguen vigentes. [Informe y pruebas](AJUSTES_2_5.md).

## El juego termina en la 4.ª generación

Los comandos de compilación no cambian. Después de compilar, `python3 test/overworld/AuditGenerationCap.py` comprueba el límite sobre la ROM y las fuentes. [Informe](CUARTA_GENERACION.md)

## Versión en el menú principal

Los comandos de compilación no cambian. Antes de cada entrega hay que subir `PW_VERSION` en `src/main_menu.c`, que ahora es `v2.4`, para distinguir las copias. [Informe](ATARDECER.md)

## Subida de nivel, Golpe Cabeza y simulación

Los comandos de compilación no cambian. Los hashes nuevos están en el informe. [Informe](SUBIDA_Y_SIMULACION.md)

## Atardecer y luz después de la mochila

Los comandos de compilación no cambian. Los hashes nuevos están en el informe. [Informe](ATARDECER.md)

## Nivel de los entrenadores

Los comandos de compilación no cambian. Los hashes nuevos están en el informe. [Informe](NIVEL_ENTRENADORES.md)

## Encuentros con los ayudantes de los profesores

Los comandos de compilación no cambian. Los hashes nuevos están en el informe. [Informe](AYUDANTES.md)

## Continuidad entre regiones

Los comandos de compilación no cambian. Los hashes nuevos están en el informe. [Informe](CONTINUIDAD.md)

## Isla Privada — Hashes

Los comandos de compilación no cambian. [Hashes y reproducción](ISLA_PRIVADA.md#reproducción)

## 10.7 — Nombres de los archivos

`make modern` deja `adventuramundi.gba`, `.elf` y `.map`. `tools/localization/build_es.py` deja `adventuramundi-es.gba`, y su ELF y su mapa en `build/es`. `make modern DEBUG_MENUS=0` y `build_es.py --play` dejan `adventuramundi-play.gba` y `adventuramundi-es-play.gba`, las ROM para jugar: son iguales, pero sin los menús de pruebas que abren R + START en el mapa y SELECT en combate y en la ficha. Las pruebas usan las otras. Las secciones anteriores conservan los nombres que tenían entonces. [Hashes y reproducción](PHASE10_7.md)

## 10.3 — Control de anchura

`python3 tools/localization/widths.py` mide los diálogos de la ROM española ya copiada en `build/es` y señala las líneas que no caben. Con `--fix` vuelve a repartirlas. Se ejecuta después de `build_es.py`. [Hashes y reproducción](PHASE10_3.md#reproducción)

## 10.2 — Dos ROM

La inglesa se compila como hasta ahora con `make modern -j4`. La española, con `python3 tools/localization/build_es.py`, que copia las fuentes a `build/es`, sustituye textos y gráficos, compila con `SPANISH=1` y deja `pokemonworld-es.gba` junto a la inglesa. La primera compilación española tarda lo mismo que una completa; las siguientes solo recompilan lo que cambia. Requiere Python 3 y la misma cadena que la inglesa. [Hashes y reproducción](PHASE10_2.md)

## 10.1 — Compilación de partida de la Fase 10

Misma cadena que 9.5 (GNU Arm GCC 13.2.1 y `tools/compresSmol` de pokeemerald-expansion 1.16.4). ROM, ELF y mapa coinciden byte a byte con 9.5. [Hashes y reproducción](PHASE10_1.md)

## 9.5 — Compilación del cierre de la Fase 9

Misma cadena que 9.4 (GNU Arm GCC 13.2.1 de Ubuntu y `tools/compresSmol` de pokeemerald-expansion 1.16.4). ROM, ELF y mapa coinciden byte a byte con 9.4. mGBA headless se compiló con Lua 5.4.6 del sistema porque la descarga fijada de Lua 5.4.8 está bloqueada en este entorno. [Recursos y hashes](PHASE9_CLOSE.md)

## 9.4 — Compilación de apariencias

Compilación incremental desde `game/` con `make modern` usando GNU Arm GCC 13.2.1 (Ubuntu) en un entorno sin la cadena 14.2.1 del proyecto. Se copió `tools/compresSmol` de pokeemerald-expansion 1.16.4 porque faltaba en la copia de trabajo (ignorado por Git). Los hashes no son comparables con 9.2. Las hojas derivadas se regeneran con `tools/player_outfits/build_regional.py`. [Recursos y hashes](PHASE9_4.md#recursos-y-hashes)

## 9.2 — Compilación de colección en solitario

Compilación incremental desde `game/` con `make modern -j8`. En el primer intento, dos invocaciones del generador de mapas escribieron a la vez el JSON de puntos de curación. Se recuperó ese archivo byte a byte desde Git y se regeneraron las dependencias con `make -j1 MAP_VERSION=allregions generated` antes de retomar el build paralelo. [Recursos y hashes](PHASE9_2.md#recursos-y-hashes)

## Fase 9 — Compilación tras retirar el PC remoto

La retirada del Box Link se compiló desde `game/` con `make modern -j8`. La referencia `adventura-9.1-stable` conserva la auditoría y los artefactos originales de 8.5. La revisión posterior en `main` enlaza 23.192.400 B de ROM, EWRAM de 239.552 B e IWRAM de 28.228 B.

| Artefacto | SHA-256 |
|---|---|
| ROM | `b7600609eb129a8a78ff311c50cfca922b91c092524d60f9c7ac5947b609d3fc` |
| ELF | `5f91d4b945e2f55de5f4fd5a6b87a030a86bad9d00768fa6a18f8f32fcc27b7f` |
| Mapa de enlace | `a9d51b73df7a53224b9bf5c9edf461858dc148218d5da618c9801cab3e9d5d9c` |

`AuditPokedex.py --out .cache/phase9-1/retirada-pc/census` reproduce los cinco archivos del inventario de 9.1 sin diferencias. En el ELF desaparecen el evento y el manejador del Box Link. ABI 85/85, constantes 26/26, Arceus 18/18 excluido. [Decisión](DECISIONS.md#fase-9--retirada-del-pc-remoto)

## 9.1 — Artefactos para la auditoría de la Pokédex

La auditoría y mGBA usan la ROM, ELF y mapa de enlace de 8.5 verificados por SHA-256. El extractor de tablas se ejecuta en el host. [Censo y evidencias](PHASE9_1.md)

## 8.5 — Artefactos del cierre de la Fase 8

Se reutilizaron la ROM, el ELF y el mapa de enlace de 8.4, verificados por SHA-256. La comparación con 7.9, las comprobaciones y la reproducción quedan consolidadas en el informe. [Cierre y evidencias](PHASE8_CLOSE.md)

## 8.4 — Compilación del campeonato mundial

Compilación incremental con `make modern -j8`. Los comandos, las mediciones y los SHA-256 reproducibles constan en el informe. [Informe](PHASE8_4.md)

## 8.3 — compilación de las copas regionales

Compilación incremental desde `game/` con `make modern -j8`. ROM enlazada de 23.191.992 B, EWRAM de 239.552 B e IWRAM de 28.228 B. [Informe](PHASE8_3.md)

## 8.2 — compilación del motor eliminatorio

Compilación incremental desde `game/` con `make modern -j8`. ROM enlazada de 23.187.688 B, EWRAM de 239.532 B e IWRAM de 28.228 B. [Recursos y hashes](PHASE8_2.md#recursos-y-hashes)

## 8.1 — Battle Net procedural

Compilación incremental desde `game/` con `make modern -j8`. ROM enlazada de 23.185.560 B, EWRAM de 239.492 B e IWRAM de 28.228 B. [Hashes y comandos](PHASE8_1.md#recursos)

## 7.9 — artefactos de 7.8 verificados

La regresión se ejecutó sobre la ROM y el ELF del bundle inmutable de 7.8. SHA-256 de ROM, ELF y mapa de enlace coinciden con la compilación validada. ROM enlazada de 23.184.448 B, EWRAM de 239.492 B e IWRAM de 28.204 B. [Hashes, recursos y comandos](PHASE7_CLOSE.md#recursos-y-artefactos)

## 7.8 — compilación final de guarderías e incubación

Compilación incremental desde `game/` con `make modern -j8`. ROM enlazada de 23.184.448 B, EWRAM de 239.492 B e IWRAM de 28.204 B. El informe conserva los hashes de la base y de la entrega final. [Informe y evidencias](PHASE7_8.md#cierre-estable-y-regla-de-100-pasos)

## 7.7 — compilación del ahorro automático

Compilación incremental desde `game/` con `make modern -j8`. ROM enlazada de 23.183.904 B, EWRAM de 239.492 B e IWRAM de 28.204 B. El método de premios se enlaza en la ROM de pruebas C. [Cierre y evidencias](PHASE7_7.md)

## 7.6 — compilación de intereses

Compilación incremental desde `game/` mediante `make modern -j8`. Enlace de 23.183.184 B de ROM, 239.492 B de EWRAM y 28.204 B de IWRAM. [Cierre y evidencias](PHASE7_6.md)

## 7.5 — compilación de la consola doméstica

Compilación incremental desde `game/` mediante `make modern -j8`. Enlace de 23.182.784 B de ROM, 239.484 B de EWRAM y 28.204 B de IWRAM. [Cierre y evidencias](PHASE7_5.md)

## 7.4 — compilación estable verificada

La referencia `adventura-7.4-stable` reutiliza la compilación incremental de `d81fe785`. Se verificaron los SHA-256 de la ROM, el ELF y el mapa de enlace. Enlace de 23.181.332 B de ROM, 239.484 B de EWRAM y 28.204 B de IWRAM. Los artefactos y guardados de mGBA permanecen en la caché local. [SHA-256 y reproducción](PHASE7_4.md#compilación-y-reproducción)

## 7.1 — compilación incremental y evidencia

Candidato creado en Debian con el entorno compartido y `make modern -j8`. [Comandos reproducibles, partidas instrumentales y hashes](PHASE7_1.md#reproducción).

## 6.9 — reproducción del cierre de la Fase 6

Base `3b7a634f` (`adventura-6.8-stable`). Se verificó la identidad de los tres artefactos de 6.7 y 6.8. Se usó Debian 13.7 de Codex Cloud y el paquete mGBA existente. No se recompiló.

| Artefacto | SHA-256 |
|---|---|
| ROM | `7a873a8d849453d57ca19c06832d3c860e34b254dcdc22013d369378cdcaef2f` |
| ELF | `4447d5d4948dad9d9f4825c294f0156b2fc612adf5879a86470c3aad99b8df9f` |
| Mapa | `96b47b4afb203104596f25cce97cdac3b492a0dea31781fc41bbfb0e79d07202` |

La entrada es la flash de 131.072 B de SecretBaseDecoratedFixture de 6.8, generada con los pasos de la sección siguiente. La copia usada tenía SHA-256 `6a205cb1a08091ca1d9b18e371c2421d71cc2786bec18c3a11ef2811558c0cf0`. Ejecutar desde game/ en un directorio de trabajo nuevo. Se puede reutilizar un paquete existente si conserva los hashes de referencia.

~~~bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-9
mkdir -p "$work"
sha256sum pokemonworld.{gba,elf,map}
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
for check in VerifyPrivateIsland ValidateMetatileBounds ValidateScripts ValidateDoorAnims; do
  python3 "test/overworld/$check.py"
done
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" \
    --timeout 150 --case-name "$name" "$@" > "$work/$name.log"
}
lua=test/overworld/lua/PrivateIsland.lua
run_lua Phase6Residential --env PW_ISLAND_CASE=phase6-residential "$lua" pokemonworld.gba .cache/phase6-8/decorated.raw.sav
saved="$(sed -n 's/^case-dir: //p' "$work/Phase6Residential.log")/emulator/Verify1.sav"
python3 test/overworld/VerifyPhase6Save.py "$saved" "$work/damaged.raw.sav"
oracle="$(sed -n 's/^RECOVERY_ORACLE=//p' "$work/Phase6Residential.log")"
run_lua Phase6Recovery --env PW_ISLAND_CASE=phase6-recovery --env "PW_PHASE6_ORACLE=$oracle" "$lua" pokemonworld.gba "$work/damaged.raw.sav"
~~~

Las capturas de la ejecución se conservan en /workspace/shared/Adventura-6.9/. La [validación dirigida](TEST_PLAN.md) distingue resultados nuevos de evidencias reutilizadas.

## 6.8 — artefactos conservados y reproducción

Base `108b1748` (`adventura-6.7-stable`). Los cambios se limitan a pruebas y documentación. Se reutilizan la ROM, el ELF y el mapa de 6.7 con identidad SHA-256 verificada.

| Artefacto | SHA-256 |
|---|---|
| ROM | `7a873a8d849453d57ca19c06832d3c860e34b254dcdc22013d369378cdcaef2f` |
| ELF | `4447d5d4948dad9d9f4825c294f0156b2fc612adf5879a86470c3aad99b8df9f` |
| Mapa | `96b47b4afb203104596f25cce97cdac3b492a0dea31781fc41bbfb0e79d07202` |

Desde game/, conservar una copia de flash de 131.072 B del Verify1.sav final de PrivateChaletServices de 6.7. La copia de entrada usada tuvo SHA-256 `1a615f10686c4cca4f52a9fb2655fa77a0bd01472b20a7dbf956f5ac605d7da9`. Cada caso recibe una copia desechable que gestiona NativeRunner. Las capturas se conservan en /workspace/shared/Adventura-6.8/.

~~~bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-8
mkdir -p "$work"
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" \
    --timeout 150 --case-name "$name" "$@" > "$work/$name.log"
}
fixture="$work/own-6.7.raw.sav"
run_lua SecretBaseTerrains --env PW_SB_TEXT=3 test/overworld/lua/SecretBaseTerrains.lua pokemonworld.gba "$fixture"
run_lua SecretBaseMoveStress test/overworld/lua/SecretBaseMoveStress.lua pokemonworld.gba "$fixture"
run_lua SecretBaseHousingPurchase --env PW_SB_CASE=buy --env PW_SB_TEXT=3 test/overworld/lua/SecretBaseTerrains.lua pokemonworld.gba "$fixture"
run_lua SecretBaseDecoratedFixture --env PW_SB_CASE=decorated --env PW_SB_TEXT=3 test/overworld/lua/SecretBaseTerrains.lua pokemonworld.gba "$fixture"
decor="$(sed -n 's/^case-dir: //p' "$work/SecretBaseDecoratedFixture.log")"
head -c 131072 "$decor/emulator/Verify1.sav" > "$work/decorated.raw.sav"
run_lua SecretBaseChaletVisit --env PW_ISLAND_CASE=secret-base-coexistence test/overworld/lua/PrivateIsland.lua pokemonworld.gba "$work/decorated.raw.sav"
moved="$(sed -n 's/^case-dir: //p' "$work/SecretBaseTerrains.log")"
for slot in 0 1; do python3 test/overworld/SavePatch.py --slot "$slot" "$moved/emulator/Verify1.sav"; done
PYTHONPATH=test/overworld python3 - "$moved/emulator/Verify1.sav" "$work/damaged.raw.sav" <<'PYCODE'
import sys
from pathlib import Path
from SavePatch import ID_SB2, SECTOR_SIZE, Save, V

save = Save(sys.argv[1])
assert save.save_counter == 15 and all(slot["status"] == "OK" for slot in save.slots)
save.flash[save.holder[ID_SB2] * SECTOR_SIZE + V["SB2.bankAccount"]] ^= 1
Path(sys.argv[2]).write_bytes(save.flash)
assert Save(sys.argv[2]).save_counter == 14
PYCODE
run_lua SecretBaseSlotRecovery --env PW_SB_CASE=restore test/overworld/lua/SecretBaseTerrains.lua pokemonworld.gba "$work/damaged.raw.sav"
~~~

## 6.7 — compilación de los servicios del chalet

Base `adventura-6.6-stable` (`2e83531b`), Debian 13.7 de Codex Cloud. Desde game/, ejecutar la compilación incremental con las herramientas del proyecto.

~~~bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/ValidateScripts.py
python3 test/overworld/ValidateMetatileBounds.py
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
~~~

El build terminó con código 0. ROM enlazada 23.171.060 B, EWRAM 239.484 B, IWRAM 28.204 B.

| Artefacto | SHA-256 |
|---|---|
| ROM | `7a873a8d849453d57ca19c06832d3c860e34b254dcdc22013d369378cdcaef2f` |
| ELF | `4447d5d4948dad9d9f4825c294f0156b2fc612adf5879a86470c3aad99b8df9f` |
| Mapa | `96b47b4afb203104596f25cce97cdac3b492a0dea31781fc41bbfb0e79d07202` |

Para la prueba doméstica, extraer la flash de 131.072 B del Verify1.sav final de PrivateChalet de 6.6 (SHA-256 `b3fed2cfe78f8ab32596bae5bb0198b7350df5f285f567374c6b74727bb460ce`). Empaquetar ROM y ELF con NativeRunner.py bundle en un directorio nuevo. Usar NativeRunner.py run con PrivateChaletServices.lua (PW_CHALET_SERVICES=main y egg). Para el escenario de respaldo, invertir un byte del banco del slot más reciente sin recalcular el checksum, como en 6.6, y usar PW_CHALET_SERVICES=restore. Para el viaje posterior, alimentar la flash final del escenario main a PrivateIsland.lua con PW_ISLAND_CASE=after-chalet-services. Las capturas son de mGBA en /workspace/shared/Adventura-6.7/.

## 6.6 — compilación de la revisión gráfica aprobada

Cierre documental de `37475225` en `adventura-6.6-stable`. Se cotejaron los tres hashes del artefacto validado. Los archivos del juego son idénticos a los del candidato aprobado.

Base f93599a3 (adventura-6.6-interiores-WIP). Debian 13.7 de Codex Cloud. **make modern -j8** incremental desde game/ terminó con código 0 y reutilizó objetos. ROM enlazada de 23.170.796 B, EWRAM de 239.484 B e IWRAM de 28.204 B. Los mapas completos de 208 × 160 se reproducen con el renderizador de las habitaciones.

| Artefacto | SHA-256 |
|---|---|
| ROM | 9c37e13c9e2aad1a8859f1c042786139d7e910af35fe3a149fc05ffd2794c70d |
| ELF | 516547dc9ec45201b832ad2cca52a874bfff2c208970d0aa19658f1272492256 |
| Mapa | 04fcaee906d97a4725185394ffd9877d8fcac3a1743cd2bd2b4ca7a2f335113b |

Reutilizar la receta del candidato inicial que figura a continuación con la partida propia de 6.5 y un directorio de trabajo nuevo. El modo predeterminado tour también genera las evidencias de las puertas. Para probar compatibilidad de arte interior, tomar una copia de flash de 131.072 B del archivo emulator/Verify1.sav de la ejecución antigua de PrivateChalet (guardado en planta alta, SHA-256 3e75544f76aec1f5afbff504d83e8410b0b09867b8fdfe60ac76571733f54633) y ejecutar contra el paquete nuevo:

~~~bash
run_lua --case-name PrivateChaletPriorInterior --env PW_CHALET_CASE=art-legacy \
  "$lua/PrivateChalet.lua" pokemonworld.gba "$work/own-prior-interior.raw.sav"
python3 test/overworld/ValidateDoorAnims.py
~~~

Para la recuperación, preparar la copia dañada a partir del recorrido de la compilación revisada, usando la misma receta de inversión de un byte del banco que se indica más abajo. Los tres casos terminaron con código 0, VERDICT PASS y case-result passed.

## 6.6 — reproducción del candidato amueblado

Base `0233164916755aca32e1d059af9e996973cc7964` (`adventura-6.5-stable`). Los hashes y recursos de referencia coinciden con el candidato aprobado de 6.5. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, GNU Make 4.4.1 y mGBA 0.11.0 con Lua. Compilación incremental `make modern -j8`, salida 0. ROM enlazada 23.168.132 B, cartucho de 33.554.432 B, EWRAM 239.484 B e IWRAM 28.204 B.

| Artefacto | SHA-256 |
|---|---|
| ROM | `fd12884b59193b1b5391540cbc115b91441779bba0e5dadf17b226e78481d512` |
| ELF | `d036c763aa302cf9794bf85857610b77d1feae8f0e5d6462b40c2422fa5c794d` |
| Mapa | `cd73e61305cdd0a153f905008e2b437dc56b3a3c4fe341fef208c5cc126f201e` |

Desde `game/`, la partida de entrada se toma del caso de compra de 6.5, generación 9 en el exterior. La copia de 131.072 B tiene SHA-256 `80cae31f7bf7d1e307af496251e7034013ae7dc8e6431df78eed7d2eefddacd1`. El caso sin chalet reutiliza la copia de recuperación de 6.5.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-6
lua=test/overworld/lua
mkdir -p "$work"
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/ValidateScripts.py
python3 test/overworld/ValidateMetatileBounds.py
python3 test/overworld/ValidateLandings.py
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/RenderPrivateIsland.py "$work/planta-baja.png" --floor 1
python3 test/overworld/RenderPrivateIsland.py "$work/planta-superior.png" --floor 2
prior="$(sed -n 's/^case-dir: //p' .cache/phase6-5/PrivateIslandChalet.log)"
head -c 131072 "$prior/emulator/Verify1.sav" > "$work/own-6.5.raw.sav"
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" --timeout 220 "$@"
}
run_lua "$lua/PrivateChalet.lua" pokemonworld.gba "$work/own-6.5.raw.sav" > "$work/PrivateChalet.log"
run_lua --case-name PrivateChaletDenied --env PW_CHALET_CASE=denied \
  "$lua/PrivateChalet.lua" pokemonworld.gba .cache/phase6-5/damaged.raw.sav
run_lua --case-name PrivateIslandChalet --env PW_ISLAND_CASE=chalet \
  "$lua/PrivateIsland.lua" pokemonworld.gba .cache/phase6-5/own-6.4.raw.sav

saved="$(sed -n 's/^case-dir: //p' "$work/PrivateChalet.log")/emulator/Verify1.sav"
for slot in 0 1; do
  python3 test/overworld/SavePatch.py --slot "$slot" "$saved"
done
PYTHONPATH=test/overworld python3 - "$saved" "$work/regression.raw.sav" <<'PY'
import sys
from pathlib import Path
from SavePatch import ID_SB2, SECTOR_SIZE, Save, V

save = Save(sys.argv[1])
assert save.save_counter == 11 and all(slot['status'] == 'OK' for slot in save.slots)
save.flash[save.holder[ID_SB2] * SECTOR_SIZE + V['SB2.bankAccount']] ^= 1
Path(sys.argv[2]).write_bytes(save.flash)
assert Save(sys.argv[2]).save_counter == 10
PY
run_lua --case-name PrivateChaletRecovery --env PW_CHALET_CASE=restore \
  "$lua/PrivateChalet.lua" pokemonworld.gba "$work/regression.raw.sav"
```

Los cuatro casos suman 47/47 aserciones Lua y salida 0. Los PNG completos reproducen la rejilla y sus capas, y las capturas de mGBA muestran los recorridos y posiciones reales. Permanecen fuera de Git las capturas, partidas y artefactos. Se conserva el maestro histórico y sus 32 extractos.

## 6.5 — reproducción del chalet aprobado

Base `b42668da6298d474e51e125823ece2bb4484eb5a`. El cierre de 6.5 es documental. Los hashes de la ROM, ELF y mapa coinciden con la compilación validada del candidato aprobado `37ecef2f`. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, GNU Make 4.4.1 y mGBA 0.11.0 con Lua. Compilación incremental `make modern -j8`, salida 0. ROM enlazada 23.163.252 B, cartucho 33.554.432 B, EWRAM 239.484 B e IWRAM 28.204 B.

| Artefacto | SHA-256 |
|---|---|
| ROM | `342745c6099216f6b0f4fd04b3b6471c261241f1ae6adb0447d2316760dd9ffe` |
| ELF | `a17ca9abfa873e80db20e7d9adbd9d97ada8567dc7b9890be5aeedfea8f5e7a7` |
| Mapa | `73b3fbc8cb3c5b5be819e7759bea098b65141643f83a2917b13a09c8d329345b` |

Desde `game/`, la partida de entrada es la del muelle guardada en la generación 7 durante el caso de compra de 6.4. La copia de 131.072 B tiene SHA-256 `b912e467e5945c65d5eb4969364f0c25bb452e8c614ecc37d9d21ee33dc8fb1c`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-5
lua=test/overworld/lua
mkdir -p "$work"
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
make check -j4 TESTS=test/private_island.c \
  TEST_SRCS='test/private_island.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c' \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/ValidateScripts.py
python3 test/overworld/ValidateMetatileBounds.py
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/RenderPrivateIsland.py "$work/isla-vacia.png"
python3 test/overworld/RenderPrivateIsland.py "$work/isla-con-chalet.png" --chalet

prior="$(sed -n 's/^case-dir: //p' .cache/phase6-4/purchase-v2.log)"
head -c 131072 "$prior/emulator/Verify1.sav" > "$work/own-6.4.raw.sav"
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" --timeout 300 "$@"
}
run_lua --case-name PrivateIslandChalet --env PW_ISLAND_CASE=chalet \
  "$lua/PrivateIsland.lua" pokemonworld.gba "$work/own-6.4.raw.sav" > "$work/PrivateIslandChalet.log"
run_lua --case-name PrivateIslandChaletExact --env PW_ISLAND_CASE=chalet-exact \
  "$lua/PrivateIsland.lua" pokemonworld.gba "$work/own-6.4.raw.sav"
run_lua --case-name PrivateIslandFerry --env PW_ISLAND_CASE=original-ferry \
  "$lua/PrivateIsland.lua" pokemonworld.gba .cache/phase6-3/own-6.2.raw.sav
run_lua "$lua/PrivateIslandPurchase.lua" pokemonworld.gba .cache/phase6-3/own-6.2.raw.sav

saved="$(sed -n 's/^case-dir: //p' "$work/PrivateIslandChalet.log")/emulator/Verify1.sav"
for slot in 0 1; do
  python3 test/overworld/SavePatch.py --slot "$slot" "$saved"
done
PYTHONPATH=test/overworld python3 - "$saved" "$work/damaged.raw.sav" <<'PY'
import sys
from pathlib import Path
from SavePatch import ID_SB2, SECTOR_SIZE, Save, V

save = Save(sys.argv[1])
assert save.save_counter == 9 and all(slot['status'] == 'OK' for slot in save.slots)
save.flash[save.holder[ID_SB2] * SECTOR_SIZE + V['SB2.bankAccount']] ^= 1
Path(sys.argv[2]).write_bytes(save.flash)
assert Save(sys.argv[2]).save_counter == 8
PY
run_lua --case-name PrivateIslandChaletRecovery --env PW_ISLAND_CASE=chalet-recovery \
  "$lua/PrivateIsland.lua" pokemonworld.gba "$work/damaged.raw.sav"
```

Los cinco casos finales suman 87/87 aserciones Lua y salida 0. Las capturas provienen de mGBA con el reloj de la copia de prueba ajustado a día y noche. El render completo de 1.472 × 1.280 px aplica la misma huella ROM que el script de carga. Las capturas, partidas y artefactos quedan fuera de Git. Se conserva el maestro histórico y sus 32 extractos.

## 6.4 — reproducción de compra, ferri y recuperación

Base `f62a84292b2896ca06873f899635655764a8251b`. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, GNU Make 4.4.1 y mGBA 0.11.0 con Lua. Compilación incremental final desde `game/`, código 0, con reutilización de objetos. ROM enlazada 23.159.124 B, cartucho 33.554.432 B, EWRAM 239.484 B e IWRAM 28.204 B.

| Artefacto | SHA-256 |
|---|---|
| ROM | `620ea15981ddfe88579e65f6c6e1925bf0e24f5d2f3e4d535c28f0d34563a8b9` |
| ELF | `ee37c8ba3a11a4b1b79c6f15b3eb1672bd7afc897fec62a811d017ef15920ccb` |
| Mapa | `275a760ab3c5b375fddadc9f34f6375d596203d94d583e3bfdb5543dd1629333` |

Desde `game/`, reutilizar la partida propia de 6.2 de la reproducción de 6.3. Su SHA-256 es `67ce5759787ee442c95a3d865e9e6d8f24fc20f294cfae74a1a08f1fae606449`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-4
fixture=.cache/phase6-3/own-6.2.raw.sav
lua=test/overworld/lua
mkdir -p "$work"
make modern -j8
sha256sum pokemonworld.{gba,elf,map} "$fixture"
make check -j4 TESTS=test/private_island.c \
  TEST_SRCS='test/private_island.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c' \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/ValidateScripts.py
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" --timeout 300 "$@"
}
run_lua "$lua/PrivateIslandPurchase.lua" pokemonworld.gba "$fixture" > "$work/purchase-final.log"
run_lua --case-name PrivateIslandExact --env PW_ISLAND_PURCHASE=exact \
  "$lua/PrivateIslandPurchase.lua" pokemonworld.gba "$fixture"
run_lua --case-name PrivateIslandFresh --env PW_ISLAND_PURCHASE=fresh "$lua/PrivateIslandPurchase.lua"
run_lua --case-name PrivateIslandFerry --env PW_ISLAND_CASE=original-ferry \
  "$lua/PrivateIsland.lua" pokemonworld.gba "$fixture"
saved="$(sed -n 's/^case-dir: //p' "$work/purchase-final.log")/emulator/Verify1.sav"
for slot in 0 1; do
  python3 test/overworld/SavePatch.py --slot "$slot" "$saved"
done
PYTHONPATH=test/overworld python3 - "$saved" "$work/damaged.raw.sav" <<'PY'
import sys
from pathlib import Path
from SavePatch import ID_SB2, SECTOR_SIZE, Save, V

save = Save(sys.argv[1])
assert save.save_counter == 7 and all(slot['status'] == 'OK' for slot in save.slots)
save.flash[save.holder[ID_SB2] * SECTOR_SIZE + V['SB2.bankAccount']] ^= 1
Path(sys.argv[2]).write_bytes(save.flash)
assert Save(sys.argv[2]).save_counter == 6
PY
run_lua --case-name PrivateIslandRecovery --env PW_ISLAND_PURCHASE=recovery \
  "$lua/PrivateIslandPurchase.lua" pokemonworld.gba "$work/damaged.raw.sav"
```

Los cinco casos finales suman 60/60 aserciones Lua y salida 0. El registro local conserva `purchase-v2.log`, `exact-v2.log`, `fresh.log`, `ferry.log`, `recovery.log`, `unit.log`, `static.log`, `scripts.log` y `save-check.log`. Las partidas, capturas y artefactos quedan fuera de Git. Se conserva el maestro histórico y sus 32 extractos.

## 6.3 — reproducción del rediseño aprobado

Base histórica 6.2 `804197c4`, integración anterior `c7dee506`. El cierre `adventura-6.3-redisenio-stable` conserva el contenido jugable aprobado de `bfceb57e`. Se cotejaron los tres hashes y la comprobación estática del mapa. La ejecución de mGBA se reutilizó por identidad de la ROM. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, GNU Make 4.4.1 y mGBA 0.11.0 con Lua. Compilación incremental desde `game/` con `make modern -j8`, salida 0. Se comprobó que la ROM contiene el blockdata completo y ambas tablas de Rustboro, incluidas las transiciones.

| Artefacto | SHA-256 |
|---|---|
| ROM | `293a31aab7a24be534b38da8bc64e20b827f4136e21d1743c3ef1f7d36e2fdc3` |
| ELF | `6d114f16b780a6896d880d0a17c20c160e5ea282dcc56b28ba7607684cb35e45` |
| Mapa | `1b9bd809d4791c8e9034641dc4b1a3093f97ad5c64065ce3924420ff229bd465` |

ROM enlazada 23.158.036 B y archivo de cartucho 33.554.432 B. EWRAM 239.484 B, IWRAM 28.204 B. `MEMORY_BUDGET.md` desglosa márgenes, componentes y muestras. Los logs, las partidas instrumentales y los paquetes se conservan en `game/.cache/phase6-3/fila-mixta/`. Las imágenes revisables están también en `/workspace/shared/Adventura-6.3-fila-mixta/`.

Desde `game/`, para reproducir con la partida propia de 6.2:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-3/fila-mixta
prior=.cache/phase6-2
lua=test/overworld/lua
mkdir -p "$work"
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
saved="$(sed -n 's/^case-dir: //p' "$prior/persistence-v3.log")/emulator/Verify1.sav"
head -c 131072 "$saved" > "$work/own-6.2.raw.sav"
sha256sum "$work/own-6.2.raw.sav"
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/RenderPrivateIsland.py "$work/mapa.png"  # Pillow
for check in ValidateScripts ValidateMetatileBounds ValidateBorderTerrain ValidateLandings ValidateRegionMap ValidateMapEvents; do
  python3 "test/overworld/$check.py"
  printf '%s exit=%s\n' "$check" "$?"
done
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/v1"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/v1" --out "$work/runs" --timeout 300 "$@"
}
run_lua "$lua/PrivateIsland.lua" pokemonworld.gba "$work/own-6.2.raw.sav" > "$work/island-final.log"
rg 'VERDICT|case-result' "$work/island-final.log"
after="$(sed -n 's/^case-dir: //p' "$work/island-final.log")/emulator/Verify1.sav"
for slot in 0 1; do
  python3 test/overworld/SavePatch.py --slot "$slot" "$work/own-6.2.raw.sav"
  python3 test/overworld/SavePatch.py --slot "$slot" "$after"
done
```

La preparación propia de 6.2 tiene SHA-256 `67ce5759787ee442c95a3d865e9e6d8f24fc20f294cfae74a1a08f1fae606449`. Sus slots tienen contadores 4/5. Tras el nuevo guardado los contadores quedan 6/5 y ambos slots y checksums son válidos. La fixture histórica conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. El maestro conserva SHA-256 `42bffe81515ae80fa2512b630140f9872a18a7b6ff7992a433825cde49a9a4a0`. Los 32 extractos reproducen su contenido byte a byte y los 38 archivos de v3.3 coinciden en ambas copias. `AUDIT.md` identifica el resultado heredado del validador de eventos, reproducido con código 1 también en 6.2.

El renderizador lee el layout, las dos capas de cada metatile y sus paletas originales. Usa el fotograma 3 de ambos bordes de agua y el 0 de flores, agua y cascada. El PNG completo de terreno sin actores ni clima mide 1.472 × 1.280 px. El SHA-256 de `mapa.png` es `b0ef3a96870de81c49dbcff245bd47c1731a904a0c4a04ef665e3743474ff471`. Las 30 imágenes de juego proceden del directorio `evidence/` del caso `PrivateIsland`, a 240 × 160 px. Se conservan fuera de Git.

## 6.2 — compilación y reproducción bancaria

Se verificó la base `1db7c1663848de761735bbbc299d517725e4a7a6` en la rama, la etiqueta y el remoto, y los tres hashes publicados de 6.1. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, GNU Make 4.4.1 y mGBA 0.11.0 con Lua. `make modern -j8` incremental, código 0.

| Artefacto | SHA-256 |
|---|---|
| ROM | `2aaa5dca0839564340db32facb3a0bf81f654c1d2d24f6108d7a994e154ce62f` |
| ELF | `1adcbf29edde86d0bc142c358ed71eec4fc0b10fb2229d3338921d7d974620fc` |
| Mapa | `78b80e8c0f643a6eb374ddf15b2c1c285534bf39fe345a6538ed8e250fac4444` |

ROM enlazada 23.142.368 B, EWRAM 239.484 B e IWRAM 28.204 B. Se verificaron `VERDICT`, `case-result`, código de salida 0 y hashes de ROM y ELF para los casos finales. ABI 56/56, constantes 26/26, Arceus 18/18, todos los sectores de ambos slots y checksums regionales coincidentes. Se cotejaron las copias del maestro histórico, sus 32 extractos y la fixture propia original.

Desde `game/`:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-2
prior=.cache/phase6-1
lua=test/overworld/lua
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
mkdir -p "$work"
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
make check -j4 TESTS=test/bank.c   TEST_SRCS='test/bank.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c'   ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/v3"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/v3" --out "$work/runs" "$@"
}
python3 test/overworld/NativeRunner.py run --bundle "$prior/release" --out "$work/runs"   --case-name BankPCWrite61 --env PW_BANK_PC=write-6.1 "$lua/BankPC.lua"   "$prior/release/pokemonworld.gba" "$prior/own-5.9.raw.sav" > "$work/write-61.log"
closed=$(sed -n 's/^case-dir: //p' "$work/write-61.log")
head -c 131072 "$closed/emulator/Verify1.sav" > "$work/closed-6.1.raw.sav"
run_lua "$lua/BankPC.lua" pokemonworld.gba "$fixture"
run_lua --case-name BankPCServices --env PW_BANK_PC=services "$lua/BankPC.lua" pokemonworld.gba "$fixture"
run_lua "$lua/VerifyBedroomPC.lua" pokemonworld.gba "$fixture"
run_lua "$lua/FollowerPartyReorder.lua" pokemonworld.gba "$fixture"
run_lua --case-name BankPCRegional --env PW_REGIONAL_BANK_UI=1 "$lua/AdventuraRegionalReturn.lua"
run_lua --case-name BankPCLegacy --env PW_BANK_PC=legacy "$lua/BankPC.lua" pokemonworld.gba "$prior/own-5.9.raw.sav"
run_lua --case-name BankPCClosed61 --env PW_BANK_PC=closed61 "$lua/BankPC.lua" pokemonworld.gba "$work/closed-6.1.raw.sav"
run_lua --case-name BankPCPersistence --env PW_BANK_PC=persist "$lua/BankPC.lua"   pokemonworld.gba "$prior/own-5.9.raw.sav" > "$work/persistence-v3.log"
saved="$(sed -n 's/^case-dir: //p' "$work/persistence-v3.log")/emulator/Verify1.sav"
python3 test/overworld/SavePatch.py --slot 0 "$saved"
python3 test/overworld/SavePatch.py --slot 1 "$saved"
PYTHONPATH=test/overworld python3 - "$saved" "$work/damaged-6.2.raw.sav" <<'PY'
from pathlib import Path
import sys
from SavePatch import Save, V, SECTOR_SIZE

save = Save(sys.argv[1])
assert save.save_counter == 5 and all(slot['status'] == 'OK' for slot in save.slots)
save.flash[save.holder[0] * SECTOR_SIZE + V['SB2.bankAccount']] ^= 1
Path(sys.argv[2]).write_bytes(save.flash)
PY
run_lua --case-name BankPCRecovery --env PW_BANK_PC=recovery --env PW_BANK_COUNTER=4   "$lua/BankPC.lua" pokemonworld.gba "$work/damaged-6.2.raw.sav"
```

Logs, resultados estructurados y capturas se conservan localmente en `game/.cache/phase6-2/`. La suma de resultados y el estado de la evidencia previa figuran en `TEST_PLAN.md`.

## 6.1 — artefactos, ejecución y guardado

Debian 13.7 de Codex Cloud. Se reutilizaron GNU Arm GCC 14.2.1, binutils 2.44, GNU Make 4.4.1 y mGBA 0.11.0 con Lua. Se verificaron los tres hashes de 5.9 antes del build incremental `make modern -j8`, código 0. Artefacto final:

| Artefacto | SHA-256 |
|---|---|
| ROM | `5b8016a485332f8e9888b6295d49fa077da9041434329c4283b268d1238c822f` |
| ELF | `33319f4192cfd80c26879c15ce908c0a84413e9cec6138627037b1ab4cea8885` |
| Mapa | `a79957b4ad4b2b48df405972df685ea8792fbedce35759e1b87b6c70f032f8cb` |

ROM enlazada 23.139.408 B, EWRAM 239.484 B e IWRAM 28.204 B. El fichero de cartucho está rellenado a 32 MiB. Se verificaron `VERDICT`, `case-result`, hashes de ROM y ELF y código 0 de los casos Lua finales. ABI 56/56, constantes 26/26, Arceus 18/18. Los dos slots del guardado de persistencia validaron 14/14 sectores y checksum regional coincidente, con contadores 4 y 5 y saldos de 50.000.000 y 999.999.999 respectivamente. El original de 5.9 conserva su archivo y ambos slots; su copia raw para la prueba tiene SHA-256 `3c70ba74aee2ea6a353817e38fc69e3fdaf236a43e36648ab1e8dd1750820108`.

Desde `game/`, con archivos locales en `.cache/phase6-1/`:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase6-1
lua=test/overworld/lua
mkdir -p "$work"
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
testsrc='test/bank.c test/save.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c'
for suite in bank save; do
  make check -j4 TESTS="test/$suite.c" TEST_SRCS="$testsrc" ROMTEST=/workspace/.adventura-tools/mgba-rom-test
done
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" "$@"
}
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
# Ver el case-dir de FollowerInteractions del cierre de 5.9 en .cache/phase5-9/interactions-final.log.
prior=$(sed -n 's/^case-dir: //p' .cache/phase5-9/interactions-final.log)
head -c 131072 "$prior/emulator/Verify1.sav" > "$work/own-5.9.raw.sav"
run_lua "$lua/BankPersistence.lua" pokemonworld.gba "$work/own-5.9.raw.sav" | tee "$work/persistence.log"
run_lua --case-name BankRegional --env PW_REGIONAL_BANK=1 "$lua/AdventuraRegionalReturn.lua"
run_lua --case-name BankFrontier --env PW_CASE=pause_resume --env PW_PIKE_BANK=1   "$lua/PikeFollowerChoice.lua" pokemonworld.gba "$fixture"
```

Para reproducir el archivo con daño, seleccionar la salida desechable de `BankPersistence` y alterar únicamente la palabra bancaria de su slot reciente:

```bash
current=$(sed -n 's/^case-dir: //p' "$work/persistence.log")
saved="$current/emulator/Verify1.sav"
python3 test/overworld/SavePatch.py --slot 0 "$saved"
python3 test/overworld/SavePatch.py --slot 1 "$saved"
PYTHONPATH=test/overworld python3 - "$saved" "$work/own-damaged-bank.raw.sav" <<'PY'
import sys
from pathlib import Path
from SavePatch import Save, V, SECTOR_SIZE

save = Save(sys.argv[1])
assert save.save_counter == 5 and all(slot['status'] == 'OK' for slot in save.slots)
save.flash[save.holder[0] * SECTOR_SIZE + V['SB2.bankAccount']] ^= 1
Path(sys.argv[2]).write_bytes(save.flash)
PY
run_lua --case-name BankRecovery --env PW_BANK_RECOVERY=1 "$lua/BankPersistence.lua" \
  pokemonworld.gba "$work/own-damaged-bank.raw.sav"
```

El maestro histórico y sus 32 extractos conservan su integridad. Los artefactos, partidas, cachés y logs quedan locales.

## 5.9 — cierre de la Fase 5 sobre el artefacto de 5.8

Base `4c3f5b9ab1042e3f08881507df0cb586ab067d6a`, `main` y `adventura-5.8-stable` verificados también en el remoto privado `adventura`. Debian 13.7 de Codex Cloud y mGBA 0.11.0 con Lua. Se reutilizaron ROM, ELF, mapa, herramientas y fixtures. La compilación de 5.8, GNU Arm GCC 14.2.1, fue la última del artefacto. El cierre solo modifica pruebas y documentación.

| Artefacto | SHA-256 verificado |
|---|---|
| ROM | `1682bf908bb33ffe746378352e87455aa87851be88a6316fc59a255f99c14325` |
| ELF | `bccc24627bf47fcb02dbe7deb7b8c18a2a0381ecad709b7d9eecf1d2218af772` |
| Mapa | `f8bab9921475cf93719330ff2bf2431ef635145fcd0d430ca5458432671e1445` |

ROM enlazada 23.139.416 B, EWRAM 239.480 B, IWRAM 28.204 B. El cartucho rellenado ocupa 32 MiB. Las ocho ejecuciones comprobaron `VERDICT`, `case-result`, código 0 y hash del artefacto en los resultados estructurados. No se recompiló. El guardado del regalo contiene ambos slots válidos, 14/14 sectores por slot, contadores 2/1 y checksum regional coincidente. La partida iniciada para el viaje conserva su primer slot válido tras guardar en Kanto y pasar por Continue. ABI 53/53, constantes 26/26, `teams[3]` intacto y Arceus excluido 18/18. La fixture conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. Los 32 extractos concatenan exactamente al maestro SHA-256 `42bffe81515ae80fa2512b630140f9872a18a7b6ff7992a433825cde49a9a4a0`. Los 38 archivos de v3.3 coinciden en ambas copias.

Desde `game/`:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
sha256sum pokemonworld.{gba,elf,map}
bundle=.cache/phase5-8/release
work=.cache/phase5-9/runs
lua=test/overworld/lua
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$bundle" --out "$work" "$@"
}
run_lua --env PW_FOLLOW_TRAVEL=1 "$lua/FollowerInteractions.lua" pokemonworld.gba "$fixture"
run_lua "$lua/AdventuraBikes.lua" pokemonworld.gba "$fixture"
run_lua --case-name WaterFieldMoves-final --env PW_SURF_FROM_BIKE=1 --env PW_SURF_COMPANION=1 \
  "$lua/WaterFieldMoves.lua" pokemonworld.gba "$fixture"
run_lua --case-name Fly-global --env PW_FLY_CASE=global "$lua/AdventuraFlyDestinations.lua"
run_lua --case-name FollowerContext --env PW_FOLLOW_AUDIT=1 "$lua/FollowerInteractions.lua" pokemonworld.gba "$fixture"
run_lua --case-name FollowerInteractionsFresh --env PW_FOLLOW_FRESH=1 "$lua/FollowerInteractions.lua"
run_lua "$lua/SpinTileFollowerMenu.lua" pokemonworld.gba "$fixture"
run_lua --case-name secret --env PW_FIELD_CASE=secret "$lua/AdventuraFieldAbilities.lua" pokemonworld.gba "$fixture"
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
```

Para verificar ambos guardados, pasar a `SavePatch.py` el `emulator/Verify1.sav` del directorio `case-dir` de `FollowerInteractions` y el de `Fly-global`. Evidencias y artefactos en `game/.cache/phase5-9/` y el paquete reutilizado en `game/.cache/phase5-8/release/`. Los resultados publicados aquí distinguen regresiones nuevas, repetidas e históricas en `TEST_PLAN.md`.

## 5.8 — compilación de la corrección direccional

Base verificada en `main`, etiqueta `adventura-5.7-stable` y remoto privado `adventura` en `3315db399f94830fa79df1948403b0789c79ad04`. Los tres hashes de 5.7 coincidieron antes del cambio. Compilación incremental `make modern -j8`, código 0, reutilizando Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua.

| Artefacto | SHA-256 |
|---|---|
| ROM | `1682bf908bb33ffe746378352e87455aa87851be88a6316fc59a255f99c14325` |
| ELF | `bccc24627bf47fcb02dbe7deb7b8c18a2a0381ecad709b7d9eecf1d2218af772` |
| Mapa | `f8bab9921475cf93719330ff2bf2431ef635145fcd0d430ca5458432671e1445` |

ROM enlazada 23.139.416 B (+8 B). Archivo rellenado a 33.554.432 B. EWRAM 239.480 B e IWRAM 28.204 B. Pasaron 3/3 C y 53/53 aserciones Lua con `VERDICT`, `case-result` y código 0. El guardado de interacción conserva ambos slots válidos, 14/14 sectores por slot, contadores 2/1 y checksum regional coincidente. Se verificaron 26/26 constantes, ABI 53/53, v16/AMND, `teams[3]` y exclusión de Arceus 18/18. El maestro histórico y sus 32 extractos permanecen idénticos.

Reproducción desde `game/`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=$(mktemp -d .cache/phase5-8-verify.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua/FollowerInteractions.lua
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
python3 test/overworld/AuditFollowerReactions.py
make check -j4 TESTS=test/follower_interaction.c TEST_SRCS="test/follower_interaction.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" "$@"
}
run_lua --case-name FollowerContext --env PW_FOLLOW_AUDIT=1 "$lua" pokemonworld.gba "$fixture"
run_lua "$lua" pokemonworld.gba "$fixture"
run_lua --case-name FollowerInteractionsFresh --env PW_FOLLOW_FRESH=1 "$lua"
python3 test/overworld/SavePatch.py "$work"/runs/FollowerInteractions-*/emulator/Verify1.sav
```

Los artefactos y los resultados de la sesión se conservan localmente en `game/.cache/phase5-8/`.

## 5.7 — compilación de interacciones naturales

La rama, la etiqueta y el remoto privado `adventura` partían de `3cd8e004ff58be8f57598d4b4762c7e594d6b537`. Compilación incremental `make modern -j8`, código 0, en Debian 13.7 de Codex Cloud. GCC Arm 14.2.1, binutils 2.44, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Se reutilizaron los objetos y las cachés. El ensamblador repitió los avisos heredados de `waitstate`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `e6d4f4a1470a4505d2fc619084884850a582d6c49e40e168124944c317e92dc0` |
| ELF | `4642e1105925ced9c5495534b942685989db07a2b4b19e617b7ca293174587d0` |
| Mapa | `397afe0ccfd4966c55f21c170d96e8e7d0ab4f62f74d78d0170e7dd5208392eb` |

ROM enlazada **23.139.408 B**, +576 B frente a 5.6. El cartucho rellenado mide 33.554.432 B. EWRAM **239.480 B**, +4 B, e IWRAM **28.204 B**, sin variación. El desglose histórico y las muestras dinámicas están en `MEMORY_BUDGET.md`. Pasaron 2/2 C y 245/245 aserciones Lua con `VERDICT`, `case-result` y código 0. Se verificaron 26/26 constantes, ABI 53/53, v16/AMND, `teams[3]` y exclusión de Arceus 18/18. La partida de interacción conserva ambos slots válidos, con 14/14 sectores por slot, contadores 2/1 y el checksum regional coincidente. La fixture original conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. El maestro histórico y sus 32 extractos conservan su integridad.

Reproducción desde `game/`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=$(mktemp -d .cache/phase5-7-verify.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
make check -j4 TESTS=test/follower_interaction.c TEST_SRCS="test/follower_interaction.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/final"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/final" --out "$work/runs" "$@"
}
for suite in FollowerInteractions FollowerPartyReorder WaterFieldMoves MauvilleGymFollowerBarrier; do
  run_lua "$lua/$suite.lua" pokemonworld.gba "$fixture"
done
run_lua --case-name FollowerInteractionsFresh --env PW_FOLLOW_FRESH=1 "$lua/FollowerInteractions.lua"
run_lua --case-name EggHatchBike --env PW_EGG_BIKE=1 "$lua/AdventuraEggHatch.lua"
run_lua --case-name Fly-global --env PW_FLY_CASE=global "$lua/AdventuraFlyDestinations.lua"
python3 test/overworld/SavePatch.py "$work"/runs/FollowerInteractions-*/emulator/Verify1.sav
```

La ROM, el mapa, el ELF, los guardados y los logs de evidencia quedan en el entorno local. Los resultados se conservan en `game/.cache/phase5-7/`.

## 5.6 — compilación de la elección del acompañante, 2026-12-07

Se compararon `main`, la etiqueta `adventura-5.5-stable` y ambas referencias en el remoto privado `adventura`. Las cuatro identificaban `65b5ee041d5ddaed89fb690701b014aed74458e3`. Build incremental `make modern -j8`, código 0, en Debian 13.7 de Codex Cloud. Se reutilizaron GCC Arm 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Se conservaron los objetos y las cachés. El build emitió los avisos heredados de API de equipo obsoleta y funciones de fusión sin consumidor.

| Artefacto | SHA-256 |
|---|---|
| ROM | `1715d9512772247b710e5d9df177c58592aa0358ed78bb9a94144c3626a51ad7` |
| ELF | `6b957d2116f63b4732bd67be879d94550a6ec845f755fb4e4c19fa5a8195639b` |
| Mapa | `7753f8c154d1a791e07f08a93f11594af169c20bb5c3732cf25568fead1fafa0` |

ROM enlazada **23.138.832 B** (+520 B frente a 5.5), EWRAM **239.476 B** e IWRAM **28.204 B** (ambas sin variación). El cartucho contiene 33.554.432 B tras el relleno. Frente a la medición histórica de Fase 0 en Ubuntu, el delta es −194.936 B, +8 B y −8 B, respectivamente. El desglose de identificación y las muestras dinámicas se registran en `MEMORY_BUDGET.md`.

Pruebas **6/6 C** y **338/338 Lua**, con código 0, `VERDICT` y `case-result` en las ejecuciones aprobadas del candidato. Fuente del guardado 26/26, ABI 53/53 y exclusión de Arceus 18/18. El guardado de reordenación contiene ambos slots válidos, contadores 2/1 y checksum regional coincidente. La Sierpe guardó ambos slots y continuó con sus seis integrantes. El archivo de Vuelo en Kanto tiene su primer slot válido. El offset 0x93 y `teams[3]` se conservan. La fixture original sigue en SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. Maestro v3.3, índice y 32 extractos idénticos a 5.5 y a sus copias.

Reproducción desde `game/`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=$(mktemp -d .cache/phase5-6-verify.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua
make modern -j8 > "$work/build.log" 2>&1
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
make check -j4 TESTS=test/follower_choice.c \
  TEST_SRCS="test/follower_choice.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/FollowerGraphics.py
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba \
  --elf pokemonworld.elf --out "$work/final"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/final" --out "$work/runs" "$@"
}
for suite in FollowerPartyReorder FrontierFollowerChoice PikeFollowerChoice BugContestPartyLock \
             WaterFieldMoves AdventuraFieldAbilities MauvilleGymFollowerBarrier; do
  run_lua "$lua/$suite.lua" pokemonworld.gba "$fixture"
done
run_lua --case-name FollowerBattle --env PW_FOLLOW_CASE=battle \
  "$lua/FollowerPartyReorder.lua" pokemonworld.gba "$fixture"
run_lua --env 'PW_EVO_ONLY=stone evolution from the bag' \
  "$lua/EvolutionMashStress.lua" pokemonworld.gba "$fixture"
run_lua --case-name Fly-global --env PW_FLY_CASE=global "$lua/AdventuraFlyDestinations.lua"
run_lua "$lua/AdventuraRegionalReturn.lua"
python3 test/overworld/NativeRunner.py run --bundle .cache/phase5-5/final --out "$work/runs" \
  --case-name FollowerPriorWrite --env PW_FOLLOW_CASE=save-prior \
  "$lua/FollowerPartyReorder.lua" .cache/phase5-5/final/pokemonworld.gba "$fixture"
head -c 131072 "$work"/runs/FollowerPriorWrite-*/emulator/Verify1.sav > "$work/previous.raw.sav"
python3 test/overworld/SavePatch.py "$work/previous.raw.sav"
run_lua --case-name FollowerPriorLoad --env PW_FOLLOW_CASE=verify-prior \
  "$lua/FollowerPartyReorder.lua" pokemonworld.gba "$work/previous.raw.sav"
python3 test/overworld/SavePatch.py "$work"/runs/{FollowerPartyReorder,Fly-global,PikeFollowerChoice}-*/emulator/Verify1.sav
```

Los logs, guardados, objetos, ROM y ELF se conservan localmente en `game/.cache/phase5-6/`. El catálogo de pruebas y sus límites se describen en `TEST_PLAN.md`.

## 5.5 — compilación de medallas regionales y Vuelo, 2026-12-06

La rama `main`, la etiqueta `adventura-5.4-stable` y ambas referencias en el remoto privado `adventura` partían de `e6934ce978b4d7d2ea2a7e9fd92088ca747e971a`. Build incremental `make modern -j8` desde `game/`, código 0, en Debian 13.7 de Codex Cloud. Se reutilizaron los objetos y herramientas de 5.4 con GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Evidencias locales en `game/.cache/phase5-5/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `ac90a42dae1349a0c1dff6cc374afc955d0b764b57cadf2f688f5266e0945d32` |
| ELF | `5d0398f52cbb19996ec16aaea04cf088e7b359085e8d4e4024b9d9e6ae342125` |
| Mapa | `b9ca57567e97b663364c3178f81609c5bab5875cfb8e994646afcdfb77b10bd6` |

ROM enlazada **23.138.312 B** (+80 B frente a 5.4), EWRAM **239.476 B** (0 B), IWRAM **28.204 B** (0 B). La ROM de cartucho se rellena hasta **33.554.432 B**. La comparación histórica con Fase 0 en Ubuntu da −195.456 B ROM, +8 B EWRAM y −8 B IWRAM. La consulta de las tres medallas reutiliza la tabla existente de 32 B. El coste de la consulta y sus contextos es +60 B enlazados. La confirmación central suma +20 B. Las muestras dinámicas están en `MEMORY_BUDGET.md`.

Pasaron **20/20 C** y **380/380 aserciones Lua** en 13 ejecuciones con `VERDICT`, `case-result` y código 0. El registro de casos y evidencias reutilizadas está en `TEST_PLAN.md`. Se verificaron **26/26** constantes y **53/53** comprobaciones de ABI. El guardado original conserva v16/AMND y `teams[3]`. El guardado de regresión de la partida anterior contiene dos slots válidos, ambos con 14/14 sectores, contadores 2 y 1 y checksum regional coincidente. En el caso nuevo se comprobó Continue después de guardar en Kanto con la medalla de Hoenn. Su primer slot registrado pasó los 14/14 sectores y el checksum regional. La fixture original conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. Exclusión de Arceus y sus 17 formas confirmada. Maestro v3.3 y 32 extractos idénticos a 5.4 y entre copias del repositorio.

Reproducción desde `game/`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
work=$(mktemp -d .cache/phase5-5-verify.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua
make check -j4 TESTS=test/field_move.c \
  TEST_SRCS="test/field_move.c test/regional_centers.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
cp pokemonworld-test-headless.elf "$work/centers.elf"
tools/patchelf/patchelf "$work/centers.elf" gTestRunnerArgv 'test/regional_centers.c\0'
tools/mgba-rom-test-hydra/mgba-rom-test-hydra /workspace/.adventura-tools/mgba-rom-test \
  arm-none-eabi-objcopy "$work/centers.elf"
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba \
  --elf pokemonworld.elf --out "$work/final"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/final" --out "$work/runs" "$@"
}
for mode in hoenn johto kanto shared; do
  run_lua --case-name "Fly-$mode" --env "PW_FLY_CASE=$mode" \
    "$lua/AdventuraFlyDestinations.lua" pokemonworld.gba "$fixture"
done
run_lua --case-name Fly-global --env PW_FLY_CASE=global "$lua/AdventuraFlyDestinations.lua"
# A partir de un guardado desechable del caso Fly-hoenn del build 5.4.
prior=$(find .cache/phase5-4/final-runs -path '*/Fly-hoenn-*/emulator/Verify1.sav' | tail -1)
head -c 131072 "$prior" > "$work/previous.raw.sav"
python3 test/overworld/SavePatch.py "$work/previous.raw.sav"
run_lua --case-name Fly-existing --env PW_FLY_CASE=existing \
  "$lua/AdventuraFlyDestinations.lua" pokemonworld.gba "$work/previous.raw.sav"
for suite in JohtoBadgeFieldMoves JohtoHeadbuttTrees JohtoWhirlpool WaterFieldMoves \
             HoennInternational AdventuraRegionalReturn; do
  run_lua "$lua/$suite.lua"
done
run_lua "$lua/AdventuraFieldAbilities.lua" pokemonworld.gba "$fixture"
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py "$work"/runs/{AdventuraFieldAbilities,Fly-global}-*/emulator/Verify1.sav
python3 tools/verify_arceus_exclusion.py
```

La copia extraída del guardado 5.4 descarta el sufijo RTC que añade mGBA. La ROM, el mapa, el ELF, los guardados y los logs de prueba quedan en los directorios locales del entorno. Las campañas completas, la suite general, los máximos dinámicos globales y las suites heredadas aún sin clasificar siguen pendientes.

## 5.4 — compilación de habilidades de campo, 2026-12-06

La rama `main`, la etiqueta `adventura-5.3-stable` y ambas referencias en el remoto privado `adventura` partían de `e667f61656bc2db6a975c0eec078e2c76254bf63`. Build incremental `make modern -j8` desde `game/`, código 0, con objetos y cachés existentes en Debian 13.7 de Codex Cloud. Se usaron GCC Arm 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Las evidencias de ejecución se conservan localmente en `game/.cache/phase5-4/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `7fe3635166fce1af55de17339d454ddd2737ee463f20aad2d5eff6f2f79ba13b` |
| ELF | `ad7570c18516af982be51c7fced1d0f5660d542ba191ddf96491257e05184308` |
| Mapa | `d1b626ad373224d0ea67f20b6a6df2e83e8be6ceae28ba399a63a3706bc7b912` |

ROM enlazada **23.138.232 B** (+64 B frente a 5.3), EWRAM **239.476 B** (0 B), IWRAM **28.204 B** (0 B). El cartucho se rellena hasta **33.554.432 B**. Frente al registro inicial de Fase 0 en Ubuntu, el delta histórico es −195.536 B ROM, +8 B EWRAM y −8 B IWRAM. Se ahorran 112 B en la tabla de habilidades. El submenú usa 16 B adicionales de heap para sus acciones, con una ventana de 180 tiles BG y sin añadir recursos gráficos. Las mediciones dinámicas dirigidas están en `MEMORY_BUDGET.md`.

Pasaron **15/15 C**, **320/320 aserciones Lua** con `VERDICT`, `case-result` y códigos 0. Los 16 casos corresponden al candidato con consulta de movimientos huevo de la etapa base. Se comprobaron 13 reglas de configuración y tres modos instrumentados del verificador, aparte de los casos jugables. Se rederivaron **53/53** comprobaciones ABI ARM y **26/26** constantes del guardado. Continue verificó el equipo e inventario en v16/AMND. La copia guardada contiene dos slots válidos, ambos con 14/14 sectores, contadores 2 y 1 y checksum regional coincidente. La fixture conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. Arceus y sus 17 formas permanecen deshabilitados. El maestro histórico tiene SHA-256 `42bffe81515ae80fa2512b630140f9872a18a7b6ff7992a433825cde49a9a4a0`. Sus 32 extractos concatenados lo reproducen byte a byte y las dos copias coinciden.

Reproducción desde `game/`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
work=$(mktemp -d .cache/phase5-4-verify.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua
make check -j4 TESTS=test/field_move.c \
  TEST_SRCS="test/field_move.c test/regional_centers.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
cp pokemonworld-test-headless.elf "$work/centers.elf"
tools/patchelf/patchelf "$work/centers.elf" gTestRunnerArgv 'test/regional_centers.c\0'
tools/mgba-rom-test-hydra/mgba-rom-test-hydra /workspace/.adventura-tools/mgba-rom-test \
  arm-none-eabi-objcopy "$work/centers.elf"
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba \
  --elf pokemonworld.elf --out "$work/final"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/final" --out "$work/runs" "$@"
}
for mode in own rock fog dig teleport scent secret; do
  run_lua --case-name "$mode" --env "PW_FIELD_CASE=$mode" \
    "$lua/AdventuraFieldAbilities.lua" pokemonworld.gba "$fixture"
done
run_lua --case-name fresh --env PW_FIELD_CASE=fresh "$lua/AdventuraFieldAbilities.lua"
for suite in JohtoBadgeFieldMoves JohtoHeadbuttTrees JohtoWhirlpool AdventuraReusableTms; do
  run_lua "$lua/$suite.lua" pokemonworld.gba "$fixture"
done
run_lua --env PW_WATER_OWN_SAVE=1 "$lua/WaterFieldMoves.lua" pokemonworld.gba "$fixture"
for mode in hoenn johto kanto; do
  run_lua --case-name "Fly-$mode" --env "PW_FLY_CASE=$mode" \
    "$lua/AdventuraFlyDestinations.lua" pokemonworld.gba "$fixture"
done
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py "$fixture" "$work"/runs/own-*/emulator/Verify1.sav
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/ValidateConfigRules.py
python3 test/overworld/TestVerificationModes.py
```

Treparrocas usa terreno temporal aprobado. La comprobación de Daño Secreto cubre la creación de la base original. Las campañas completas, la suite general y los máximos dinámicos globales siguen pendientes.

Las entradas de partida nueva de `JohtoBadgeFieldMoves`, `JohtoHeadbuttTrees`, `JohtoWhirlpool` y `WaterFieldMoves` pasaron otras **125/125 aserciones**. Para reproducirlas, usar `run_lua "$lua/$suite.lua"` sin parámetros de ROM o partida.

## 5.3 — compilación de Vuelo tradicional, 2026-12-06

`main` y `adventura-5.2-stable` coincidían localmente y en el remoto privado `adventura` en `4fddf38a61598973625af0d45df3111f344a8633`. Compilación incremental `make modern -j8` desde `game/`, código 0, en Debian 13.7 de Codex Cloud. Se reutilizaron los objetos de 5.2, GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Evidencias locales en `game/.cache/phase5-3/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `65e7e29cf7ffe643489a620f6c9944f7d7f41702b2488160e5192586e5549b42` |
| ELF | `43b1f86a32406de98ed8a2b993139ee52135dc7924372b7b9afc3642cc97ff35` |
| Mapa | `3ba1afe64c01568022fc80a744d5672eb7580418dfc06c3fc3f242aa519a4485` |

| Región de enlace | 5.2 | 5.3 | Delta |
|---|---:|---:|---:|
| ROM | 23.138.552 B | 23.138.168 B | −384 B |
| EWRAM | 239.476 B | 239.476 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |

El archivo `.gba` se rellena hasta 33.554.432 B. La tabla de puntos originales sustituyó las entradas redundantes de mapas y marcadores. Las muestras del selector registraron 7.924 B de heap y hasta 19 sprites. Durante despegue y aterrizaje se observaron hasta 45.156 B de heap en las pruebas de Kanto e Islas Sete y 35 sprites en el Frente Batalla. Los máximos dinámicos globales quedan pendientes.

`SavePatch.py --check -v` confirmó 26/26 constantes y `--probe` rederivó 53/53 comprobaciones de tamaño, offsets y ABI ARM. El guardado real tras volar presentó dos slots con 14/14 sectores, contadores 2 y 1 y checksum regional coincidente. Se conserva `teams[3]` y el formato v16/AMND. La fixture original mantiene el SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. La exclusión de Arceus alcanzó 18/18 y se validaron 50/50 puntos de destino.

Reproducción desde `game/`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
work=$(mktemp -d .cache/phase5-3-verify.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba \
  --elf pokemonworld.elf --out "$work/final"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/final" --out "$work/runs" "$@"
}
for mode in hoenn johto kanto shared offers; do
  run_lua --case-name "Fly-$mode" --env "PW_FLY_CASE=$mode" \
    "$lua/AdventuraFlyDestinations.lua" pokemonworld.gba "$fixture"
done
run_lua --case-name Fly-fresh --env PW_FLY_CASE=fresh "$lua/AdventuraFlyDestinations.lua"
run_lua --env PW_FLY_OWN_SAVE=1 "$lua/JohtoFlyTeleport.lua" pokemonworld.gba "$fixture"
run_lua "$lua/HoennInternational.lua"
python3 test/overworld/VerifyFlyDestinations.py
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py "$fixture" "$work"/runs/Fly-hoenn-*/emulator/Verify1.sav
python3 tools/verify_arceus_exclusion.py
```

Pasaron 190/190 aserciones Lua sobre 5.3 con `VERDICT`, `case-result` y código 0. Artefactos, logs y partidas de ejecución quedan fuera de Git.

## 5.2 — compilación de bicicletas, 2026-12-06

Se verificó `9fbabb46ca314f2f4a2baa641000f36ff79ee4a1` como base de `adventura-5.1-stable` y de `main` en el remoto privado `adventura`. El `main` local incorporaba además `96abafd2`, un registro documental que se conservó. Build incremental `make modern -j8` con código 0 en Debian 13.7 de Codex Cloud. Se reutilizaron los objetos de 5.1, GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Las evidencias locales quedan en `game/.cache/phase5-2/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `60426441b8a548bda107c0e56b9e37ad89971666fedadd7ec1701795f6a5ac11` |
| ELF | `f2aa5298bb8bf44e5787a3bde9c3914b2d1384d3794be0fdb6b9ce6154613143` |
| Mapa | `d06a6693897e1365bd4be4576b6f0cc24bb5efb8eca061d17a62ef3f2783ee92` |

| Región de enlace | 5.1 | 5.2 | Delta |
|---|---:|---:|---:|
| ROM | 23.139.512 B | 23.138.552 B | −960 B |
| EWRAM | 239.476 B | 239.476 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |

El archivo `.gba` se rellena hasta 33.554.432 B. Se retiraron los estados, tablas y funciones de avance ordinario de Standard y las rutinas ordinarias duplicadas en Acro. Los gráficos y objetos de ambas bicicletas se conservaron. Los tres objetos de prueba igualaron la Mach 5.1 con **16, 8, 4 y 4 fotogramas** entre casillas sucesivas. En Ruta 101, los saltos sobre la rueda trasera conservaron **16 sprites, 83 tiles OBJ y 7 paletas OBJ**. Los valores corresponden al escenario muestreado.

`SavePatch.py --check -v` confirmó 26/26 constantes y `--probe` rederivó 53/53 tamaños, offsets y otros valores de la ABI ARM. Los guardados desechables escritos por 5.1 y 5.2 conservaron dos slots válidos de 14/14 sectores, contadores 2 y 1 y checksum regional coincidente. En Continue se verificaron la marca AMND, el equipo, los tres IDs originales y el atajo. El formato v16, `teams[3]` y la fixture original se conservaron. Se verificó la exclusión de Arceus 18/18.

Reproducción desde `game/`, con el bundle local de 5.1 conservado del cierre anterior.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
work=$(mktemp -d .cache/phase5-2-verify.XXXXXX)
old=.cache/phase5-1/candidate
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba \
  --elf pokemonworld.elf --out "$work/final"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/final" --out "$work/runs" "$@"
}
run_lua "$lua/AdventuraBikes.lua" pokemonworld.gba "$fixture"
run_lua --case-name Bikes-regional --env PW_BIKE_CASE=regional \
  "$lua/AdventuraBikes.lua" pokemonworld.gba "$fixture"
for mode in baseline legacy-write; do
  python3 test/overworld/NativeRunner.py run --bundle "$old" --out "$work/runs" \
    --case-name "Bikes-$mode" --env "PW_BIKE_CASE=$mode" \
    "$lua/AdventuraBikes.lua" "$old/pokemonworld.gba" "$fixture"
done
head -c 131072 "$work"/runs/Bikes-legacy-write-*/emulator/Verify1.sav > "$work/legacy-bikes.raw.sav"
run_lua --case-name Bikes-legacy --env PW_BIKE_CASE=legacy \
  "$lua/AdventuraBikes.lua" pokemonworld.gba "$work/legacy-bikes.raw.sav"
for suite in CyclingRoadAnyBike CyclingRoadSaveContinue BikeShopsAcrossRegions; do
  run_lua --env PW_BIKE_OWN_SAVE=1 "$lua/$suite.lua" pokemonworld.gba "$fixture"
done
run_lua --case-name SurfFromBike --env PW_WATER_OWN_SAVE=1 --env PW_WATER_ONLY='surf cycles' \
  --env PW_SURF_FROM_BIKE=1 "$lua/WaterFieldMoves.lua" pokemonworld.gba "$fixture"
run_lua --case-name EggHatchBike --env PW_EGG_BIKE=1 "$lua/AdventuraEggHatch.lua"
run_lua "$lua/AdventuraRegionalReturn.lua"
run_lua --case-name WildScaling-OWE --env PW_WILD_CASE=owe \
  "$lua/AdventuraWildScaling.lua" pokemonworld.gba "$fixture"
run_lua --case-name NoFreeFlight-Fresh "$lua/AdventuraNoFreeFlight.lua"
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py "$fixture" "$work/legacy-bikes.raw.sav" \
  "$work"/runs/Bikes-regional-*/emulator/Verify1.sav \
  "$work"/runs/CyclingRoadSaveContinue-*/emulator/Verify1.sav
python3 tools/verify_arceus_exclusion.py
```

Pasaron 306/306 aserciones Lua sobre 5.2 con `VERDICT`, `case-result` y código 0. Los dos controles sobre 5.1 sumaron 9/9. Las campañas completas, la suite general de combate, los máximos dinámicos globales y las 42 suites heredadas sin clasificar siguen pendientes. Los artefactos, logs y partidas de ejecución quedan fuera de Git.

## 5.1 — compilación de campo, 2026-12-06

La base local y remota de `main` y `adventura-4.6-stable` coincidía en `e38d6aafda239d15455cd046facab6be309eb70b`. Compilación incremental desde `game/` con `make modern -j8`, código 0, en Debian 13.7 de Codex Cloud. Se reutilizaron cachés y objetos de 4.6, GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Las evidencias locales quedan en `game/.cache/phase5-1/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `3b36c9ddfd2eab7c0882d05d03d61b54445e822a39ffed3c788fa34ae448370b` |
| ELF | `8b0e732a8e668decc373a3987deec74b5d12646058daa050dbc1fd5ea0782608` |
| Mapa | `34da4d366b9e0490fbc079898ea460d23bd31f5310f1314ca94bb92dd1168ea7` |

| Región de enlace | 4.6 | 5.1 | Delta |
|---|---:|---:|---:|
| ROM | 23.143.448 B | 23.139.512 B | −3.936 B |
| EWRAM | 239.484 B | 239.476 B | −8 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |

El archivo `.gba` se rellena hasta 33.554.432 B. Se retiraron el código de vuelo libre, sus textos, sus efectos específicos, el guardia de aterrizaje y cinco bytes de estado temporal. El desglose de recursos compartidos está en `AUDIT.md`. Las muestras dinámicas de vuelo anterior, rechazo de Sky Charm, Surf y salvaje visible están en `MEMORY_BUDGET.md`.

`SavePatch.py --check -v` confirmó 26/26 constantes y `--probe` rederivó 53/53 comprobaciones de tamaño, offsets y ABI ARM. Las partidas anterior y posterior al guardado real de prueba conservan ambos slots con 14/14 sectores y checksum regional válido. Continue comprobó la marca AMND. La fixture inicial conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. La exclusión de Arceus alcanzó 18/18. El maestro histórico y sus extractos coinciden con 4.6.

Reproducción desde `game/`, con el bundle local de 4.6 conservado del cierre anterior.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
work=$(mktemp -d .cache/phase5-1-verify.XXXXXX)
old=.cache/phase4-5/resume/bundle-final
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
lua=test/overworld/lua
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba \
  --elf pokemonworld.elf --out "$work/candidate"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/candidate" --out "$work/runs" "$@"
}
run_lua --case-name NoFreeFlight-Fresh "$lua/AdventuraNoFreeFlight.lua"
python3 test/overworld/NativeRunner.py run --bundle "$old" --out "$work/runs" \
  --case-name NoFreeFlight-LegacyWrite --env PW_FLIGHT_CASE=legacy-write \
  "$lua/AdventuraNoFreeFlight.lua" "$old/pokemonworld.gba" "$fixture"
# Copy the flash portion of the disposable mGBA save, omitting its RTC trailer.
head -c 131072 "$work"/runs/NoFreeFlight-LegacyWrite-*/emulator/Verify1.sav > "$work/legacy.raw.sav"
run_lua --case-name NoFreeFlight-Legacy --env PW_FLIGHT_CASE=legacy \
  "$lua/AdventuraNoFreeFlight.lua" pokemonworld.gba "$work/legacy.raw.sav"
run_lua --env PW_WATER_OWN_SAVE=1 "$lua/WaterFieldMoves.lua" pokemonworld.gba "$fixture"
run_lua --env PW_FLY_OWN_SAVE=1 "$lua/JohtoFlyTeleport.lua" pokemonworld.gba "$fixture"
run_lua "$lua/HoennInternational.lua"
run_lua "$lua/AdventuraRegionalReturn.lua"
run_lua "$lua/AdventuraEggHatch.lua"
run_lua --case-name VsSeeker-charge --env PW_SEEKER_CASE=charge \
  "$lua/VsSeekerRematch.lua" pokemonworld.gba "$fixture"
run_lua --case-name WildScaling-OWE --env PW_WILD_CASE=owe \
  "$lua/AdventuraWildScaling.lua" pokemonworld.gba "$fixture"
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py "$fixture" "$work/legacy.raw.sav" \
  "$work"/runs/NoFreeFlight-Legacy-*/emulator/Verify1.sav
python3 tools/verify_arceus_exclusion.py
```

Pasaron las nueve ejecuciones dirigidas de 5.1 con **236/236 aserciones** y el escenario de preparación de 4.6 con **6/6**. Los logs, las partidas de ejecución y los artefactos quedan fuera de Git.

## 4.6 — integridad y cierre dirigido de la Fase 4, 2026-12-06

Se verificó `487eaf0f1df5fe6eefabedfdf2192cb9eb3f7caa` en `main`, `adventura-4.5-stable` y el remoto privado `adventura`. Debian 13.7 de Codex Cloud. Se reutilizaron la ROM y el paquete Lua finales de 4.5, compilados con GNU Arm GCC 14.2.1, binutils 2.44 y newlib 4.5.0. Las reejecuciones usan mGBA 0.11.0 con Lua. 4.6 no necesitó compilar ni enlazar el juego.

| Artefacto 4.5 reutilizado en 4.6 | SHA-256 verificado |
|---|---|
| ROM | `19983fe22efbf5a482f4d89a5a702d7abdaff1741514544e93079b0e4fa99580` |
| ELF | `6b91ca218ca67ffb6bd263ac472814322fce0036f10b0b7211c4cc7f59865dda` |
| Mapa | `5c9c747f1e91fe0510879e3eece964dc78616ceed00e26cb6005f30be64020d8` |

| Recurso enlazado | Inicio de Fase 4 en el mismo entorno | Final de Fase 4 | Variación |
|---|---:|---:|---:|
| ROM | 23.323.600 B | 23.143.448 B | −180.152 B |
| EWRAM | 239.480 B | 239.484 B | +4 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |

El archivo de cartucho mide **33.554.432 B** por relleno a 32 MiB. El inicio de fase se tomó de `game/.cache/phase4-1/cloud-baseline-build.log`. El final se tomó de `game/.cache/phase4-5/resume/build-final.log`. Las observaciones por escenario fueron de hasta 14.284 B de payload de heap y 20 sprites en campo en 4.3 y de 11.568 B y 32 sprites durante la activación del Buscapelea en 4.5. En los menús iniciales de combate de 4.2 y 4.5 se observaron hasta 97.876 B y 25 sprites. En las reejecuciones salvajes de 4.6 se observaron 14.284 B y 17 sprites en el HUD de DexNav, y 97.876 B y 13 sprites al abrir los combates muestreados. Estas cifras corresponden a muestras dirigidas.

`SavePatch.py --check -v` confirmó 26/26 constantes y `--probe` rederivó 53/53 tamaños, offsets y otros valores de la ABI ARM sin construir la ROM. La fixture propia v16/AMND conservó el SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`, su slot íntegro original y el checksum regional. Las copias desechables de EXP y MT tras guardar y continuar tenían ambos slots válidos, 14/14 sectores por slot, contadores 2 y 1, versión 16 y checksum regional coincidente. `teams[3]` conserva su representación. Exclusión de Arceus 18/18 en la ROM reutilizada. El maestro histórico conserva su SHA-256 `42bffe81515ae80fa2512b630140f9872a18a7b6ff7992a433825cde49a9a4a0`. Los 32 extractos de `v3.3/INDEX.md`, concatenados en orden, reproducen el maestro byte a byte. Los 38 archivos de v3.3 coinciden entre raíz y `game/`.

Reproducción desde `game/`. Los resultados de la sesión quedan en `.cache/phase4-6/`.

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
bundle=.cache/phase4-5/resume/bundle-final
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
work=$(mktemp -d .cache/phase4-6-verify.XXXXXX)
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map "$bundle"/pokemonworld.{gba,elf} "$fixture"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$bundle" --out "$work/runs" "$@"
}
for mode in grass owe dexnav legendary; do
  run_lua --case-name "WildScaling-$mode" --env "PW_WILD_CASE=$mode" \
    test/overworld/lua/AdventuraWildScaling.lua pokemonworld.gba "$fixture"
done
for mode in teach storage; do
  run_lua --case-name "ReusableTm-$mode" --env "PW_TM_CASE=$mode" \
    test/overworld/lua/AdventuraReusableTms.lua pokemonworld.gba "$fixture"
done
run_lua --case-name AdventuraExperienceContinue --env PW_EXP_PRIOR_SAVE=1 \
  test/overworld/lua/AdventuraExperience.lua pokemonworld.gba "$fixture"
run_lua test/overworld/lua/AdventuraEggHatch.lua
run_lua test/overworld/lua/AdventuraRegionalReturn.lua
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py "$fixture" \
  "$work"/runs/AdventuraExperienceContinue-*/emulator/Verify1.sav \
  "$work"/runs/ReusableTm-teach-*/emulator/Verify1.sav
python3 tools/verify_arceus_exclusion.py
```

La validación de 4.6 registró **123/123 aserciones Lua** en 9 ejecuciones aceptadas. Las campañas completas, la suite general de combate y los máximos dinámicos globales siguen pendientes. Los artefactos, fixtures de ejecución y logs locales quedan fuera de Git.

## 4.5 — Buscapelea universal, 2026-12-06

Reanudación en el checkpoint local y remoto `122726a46129f6cba8cd8df2aa9c70a73959be1f`. Build incremental `make modern -j8` desde `game/`, código 0. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con Lua. Se reutilizaron cachés y las herramientas, objetos y fixtures de 4.4. Los avisos del ensamblador corresponden a guiones preexistentes. Evidencias locales en `game/.cache/phase4-5/resume/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `19983fe22efbf5a482f4d89a5a702d7abdaff1741514544e93079b0e4fa99580` |
| ELF | `6b91ca218ca67ffb6bd263ac472814322fce0036f10b0b7211c4cc7f59865dda` |
| Mapa | `5c9c747f1e91fe0510879e3eece964dc78616ceed00e26cb6005f30be64020d8` |

| Memoria | 4.4 | 4.5 | Variación |
|---|---:|---:|---:|
| ROM enlazada | 23.145.576 B | 23.143.448 B | −2.128 B |
| EWRAM | 239.480 B | 239.484 B | +4 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |

El archivo ROM permanece rellenado a 32 MiB. El estado utiliza 16 solicitudes de 4 B, un contador de 1 B y un identificador de mapa de 2 B. Sustituye la extensión regional anterior y elimina la asignación propia de heap del buscador. El catálogo enlazado de enlaces indirectos ocupa 672 B incluido su terminador. La activación examina hasta 16 objetos y usa hasta 64 B de pila para deduplicar parejas. Los muestreos cada cuatro fotogramas durante la activación observaron hasta 11.568 B de payload de heap y 32 sprites. Al primer menú de acción se observaron hasta 97.876 B y 25 sprites. Quedan pendientes los máximos dinámicos globales y la medición de ciclos.

Desde `game/` en el entorno preparado:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
mkdir -p .cache
work=$(mktemp -d .cache/phase4-5-verify.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
python3 tools/gen_vs_seeker_trainers.py > "$work/catalog.inc"
cmp "$work/catalog.inc" data/scripts/vs_seeker_trainers.inc
make modern -j8
make check -j4 TESTS=test/battle/vs_seeker.c \
  TEST_SRCS="test/battle/vs_seeker.c test/battle/trainer_scaling.c test/battle/exp.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
for filter in trainer_scaling exp; do
  cp pokemonworld-test-headless.elf "$work/$filter.elf"
  tools/patchelf/patchelf "$work/$filter.elf" gTestRunnerArgv "test/battle/$filter.c\0"
  tools/mgba-rom-test-hydra/mgba-rom-test-hydra /workspace/.adventura-tools/mgba-rom-test \
    arm-none-eabi-objcopy "$work/$filter.elf"
done
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/bundle" --out "$work/runs" "$@"
}
run_lua --case-name VsSeeker-fresh test/overworld/lua/VsSeekerRematch.lua pokemonworld.gba
for mode in charge hoenn kanto last cave johto gym lorelei koga double rival story league gift pending; do
  run_lua --case-name "VsSeeker-$mode" --env "PW_SEEKER_CASE=$mode" \
    test/overworld/lua/VsSeekerRematch.lua pokemonworld.gba "$fixture"
done
run_lua --case-name MatchCallRematch test/overworld/lua/MatchCallRematch.lua pokemonworld.gba
python3 test/overworld/SavePatch.py --check
python3 tools/verify_arceus_exclusion.py
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map "$fixture"
```

Resultado final 24/24 C y 230/230 Lua, con `VERDICT` y `case-result`. Se conserva v16/AMND y la fixture propia conserva el SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. Las campañas completas y la suite general de combate siguen pendientes.

## 4.4 — máquinas técnicas reutilizables, 2026-12-06

Base local y remota `5c32fc152305d7d8bfa1d972d51a4095c2b52551` (`adventura-4.3-stable`). Los hashes de la ROM, ELF y mapa de 4.3 coincidieron con el registro y se reutilizaron para reproducir la entrega duplicada de Semilladora. El cambio funcional requirió un build incremental `make modern -j8` desde `game/`, código 0, con las herramientas de 4.3. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con soporte Lua. Se reutilizaron objetos y fixtures. Evidencias locales en `game/.cache/phase4-4/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `9dac30153eecccbe55cee6136d649cecb10da825e7f14a57a43e86cb187ba2eb` |
| ELF | `73ea587a137f764cb87876cc5e60e97ed57e3b227c9f668153bacd98f1bbb434` |
| Mapa | `3dbb03ef16aa6d95ae6379f4714235cb1ca63af55edcb2f78630d7aa6e7dacc0` |

| Memoria | 4.3 | 4.4 | Variación |
|---|---:|---:|---:|
| ROM enlazada | 23.145.408 B | 23.145.576 B | +168 B |
| EWRAM | 239.480 B | 239.480 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |

Se conserva el relleno de 32 MiB del cartucho. Se corrigió la unicidad reutilizando la comprobación de propiedad y los menús existentes. Las ramas genéricas para objetos consumibles siguen sirviendo a sus llamadores. Se conserva v16/AMND, incluida la disposición de `teams[3]`. El control se aplica a nuevas entregas y compras. Las partidas se cargan con las cantidades guardadas, incluidas las antiguas existencias del PC. Campañas completas, suite general de combate y máximos dinámicos globales pendientes.

Desde `game/` en el entorno preparado:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
make check -j4 TESTS=test/bag.c \
  TEST_SRCS="test/bag.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
mkdir -p .cache
work=$(mktemp -d .cache/phase4-4-run.XXXXXX)
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/bundle" --out "$work/runs" "$@"
}
for mode in teach shop storage; do
  run_lua --case-name "ReusableTm-$mode" --env "PW_TM_CASE=$mode" \
    test/overworld/lua/AdventuraReusableTms.lua pokemonworld.gba "$fixture"
done
run_lua --env PW_TM_OWN_SAVE=1 test/overworld/lua/GameCornerOwnedTms.lua pokemonworld.gba "$fixture"
run_lua --case-name GameCornerStoredTms --env PW_TM_OWN_SAVE=1 --env PW_TM_PC_OWNED=1 \
  test/overworld/lua/GameCornerOwnedTms.lua pokemonworld.gba "$fixture"
python3 test/overworld/SavePatch.py --check
python3 tools/verify_arceus_exclusion.py
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map "$fixture"
```

Pasaron 8/8 casos C y 76/76 aserciones Lua, con `VERDICT`, `case-result` y códigos 0. Se verificaron guardado y exclusión de Arceus 18/18. La fixture conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. La prueba de reproducción en 4.3 y los ajustes de preparación quedan fuera del recuento final.

## 4.3 — escalado de Pokémon salvajes, 2026-12-06

Base local y remota `e5a11ebfc360b8bf1f3685924af56b1fd6509ff4` (`adventura-4.2-stable`). Build incremental `make modern -j8` desde `game/`, código 0. Debian 13.7 de Codex Cloud, GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5.0, GNU Make 4.4.1, Python 3.12.14 y mGBA 0.11.0 con soporte Lua. Se reutilizaron herramientas, objetos, emulador y fixtures. La compilación de fuentes registró advertencias conocidas de scripts sin cambios. Evidencias locales en `game/.cache/phase4-3/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `6505a3b2e8114e8134e09384af3555f30d1bb4f9edb50123d4e892b37745b128` |
| ELF | `bafb55d0acbf9d7f2798ac9da16ff73793de1d3bb23de3885b015cb68e2b368c` |
| Mapa | `681ad6fcd4ba01a68ac387fc16331cb5dc935de585f1cf7cd04271b627d47df6` |

| Memoria | 4.2 | 4.3 | Variación en el mismo entorno |
|---|---:|---:|---:|
| ROM enlazada | 23.144.544 B | 23.145.408 B | +864 B |
| EWRAM | 239.480 B | 239.480 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |

El archivo ROM permanece rellenado a 32 MiB. `arm-none-eabi-nm -S` mide la selección de nivel DexNav en 264 B frente a 412 B en 4.2, un ahorro local de **148 B**. El cálculo nuevo recorre hasta seis integrantes y consulta las relaciones de evolución existentes. La primera consulta puede inicializar la caché existente de preevoluciones. La ponderación calcula dos sumas por lado y convierte el índice sorteado directamente en distancia. Consume un sorteo uniforme para la referencia y un segundo para las alternativas cuando corresponde, con reintentos de rechazo de probabilidad inferior al 0,15 % por extracción. La ruta de intervalo unitario prescinde de RNG. El cálculo carece de tablas de probabilidades, asignaciones propias de heap y campos persistentes. Se conserva v16/AMND, incluidos tamaños, offsets, slots y `teams[3]`.

En las muestras Lua se observaron hasta 14.284 B de payload de heap y 20 sprites en campo, y 97.876 B y 13 sprites al comenzar combate. Las pruebas dirigidas no miden máximos dinámicos globales ni ciclos de CPU. Campañas completas y suite general de combate pendientes.

Desde `game/` en el entorno preparado:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
mkdir -p .cache
work=$(mktemp -d .cache/phase4-3-run.XXXXXX)
make check -j4 TESTS=test/battle/wild_scaling.c \
  TEST_SRCS="test/battle/wild_scaling.c test/battle/trainer_scaling.c test/battle/exp.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
for filter in trainer_scaling exp; do
  cp pokemonworld-test-headless.elf "$work/$filter.elf"
  tools/patchelf/patchelf "$work/$filter.elf" gTestRunnerArgv "test/battle/$filter.c\0"
  tools/mgba-rom-test-hydra/mgba-rom-test-hydra /workspace/.adventura-tools/mgba-rom-test \
    arm-none-eabi-objcopy "$work/$filter.elf"
done
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/bundle" --out "$work/runs" "$@"
}
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
for mode in grass cave surf fishing owe swarm dexnav legendary; do
  run_lua --case-name "WildScaling-$mode" --env "PW_WILD_CASE=$mode" \
    test/overworld/lua/AdventuraWildScaling.lua pokemonworld.gba "$fixture"
done
run_lua test/overworld/lua/HoennStarter.lua
run_lua test/overworld/lua/AdventuraTrainerScaling.lua pokemonworld.gba "$fixture"
run_lua --case-name AdventuraExperienceFresh test/overworld/lua/AdventuraExperience.lua
run_lua --case-name AdventuraExperienceContinue --env PW_EXP_PRIOR_SAVE=1 \
  test/overworld/lua/AdventuraExperience.lua pokemonworld.gba "$fixture"
python3 test/overworld/SavePatch.py --check
python3 tools/verify_arceus_exclusion.py
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map "$fixture"
```

Pasaron los cuatro casos C de 4.3, los cuatro de entrenadores y los dieciséis de EXP. Lua verificó **62/62** aserciones nuevas de RF-21 y **147/147** de regresión, con `VERDICT`, `case-result` y códigos 0. El guardado y la exclusión de Arceus 18/18 pasaron sus comprobaciones. La fixture conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. Los intentos de ajuste de las pruebas quedan fuera del recuento final.

## 4.2 — dificultad y escalado de entrenadores, 2026-12-06

Base local y remota `fdc1d5c429ecb4063d8c8f225328da7b9ff9ad36` (`adventura-4.1-stable`). GNU Arm GCC 14.2.1, binutils 2.44, newlib 4.5, Debian 13 de Codex Cloud y mGBA 0.11.0 con su parche Lua. Build incremental `make modern -j8`, código 0, con objetos y herramientas reutilizados. Logs de compilación y casos bajo `game/.cache/phase4-2/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `52668b65dff24174299d0bbfe9a2ef00b3ba82374b6d8dce6c7fc1d9f33f18b9` |
| ELF | `a5a5f8c4f236b9fdbad9143505d7c5ead5c6dbb9ce5ef924ce7a61e2f40d4b1c` |
| Mapa | `ec6aba74c9ea20f825915cc74d06bfa3ce46885457d8c5ab072440f00d95963c` |

ROM enlazada **23.144.544 B** (**−178.160 B** frente a 4.1 en el mismo entorno). EWRAM **239.480 B** e IWRAM **28.204 B**, sin variación. El ahorro procede principalmente de sustituir las filas vacías por una tabla base y punteros a las 42 variantes existentes. El archivo ROM sigue rellenado a 32 MiB. En el primer menú de acción se observaron hasta **97.876 B** de payload de heap y **25 sprites** en los casos muestreados. Son muestras de inicio, no máximos de toda la animación o campaña. Se conserva v16/AMND, incluidos slots, bitfields, `VAR_DIFFICULTY` y `teams[3]`, sin campos añadidos.

Desde `game/` en el entorno preparado:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
make modern -j8
make check -j4 TESTS=test/battle/trainer_scaling.c \
  TEST_SRCS="test/battle/trainer_scaling.c test/battle/exp.c test/battle/trainer_control.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
mkdir -p .cache
work=$(mktemp -d .cache/phase4-2-run.XXXXXX)
for filter in exp trainer_control; do
  cp pokemonworld-test-headless.elf "$work/$filter.elf"
  tools/patchelf/patchelf "$work/$filter.elf" gTestRunnerArgv "test/battle/$filter.c\0"
  tools/mgba-rom-test-hydra/mgba-rom-test-hydra /workspace/.adventura-tools/mgba-rom-test \
    arm-none-eabi-objcopy "$work/$filter.elf"
done
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
run_lua() {
  python3 test/overworld/NativeRunner.py run --bundle "$work/bundle" --out "$work/runs" "$@"
}
fixture=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
run_lua test/overworld/lua/AdventuraTrainerScaling.lua pokemonworld.gba "$fixture"
run_lua test/overworld/lua/HoennStarter.lua
run_lua --case-name AdventuraExperienceFresh test/overworld/lua/AdventuraExperience.lua
run_lua --case-name AdventuraExperienceContinue --env PW_EXP_PRIOR_SAVE=1 \
  test/overworld/lua/AdventuraExperience.lua pokemonworld.gba "$fixture"
python3 test/overworld/SavePatch.py --check
python3 tools/verify_arceus_exclusion.py
```

C: **4/4** de escalado, **20/20** de control de entrenadores y **16/16** de regresión EXP sobre el motor final. Lua: **70/70** escalado, **45/45** primer combate de Hoenn y **32/32** EXP nueva/Continue en la ROM publicada. Se comprobaron `VERDICT` y `case-result`. La fixture anterior conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. Validaciones de guardado y Arceus código 0, con 18/18 entradas deshabilitadas. El primer intento C usó la RNG interceptada por el runner, y los primeros Lua aislaron errores de preparación de región y entrada al menú de combate. Los intentos diagnósticos quedan fuera del total. El control de anchura pasó tras abreviar dos líneas del registro de Battle Net.

## 4.1 — experiencia y multiplicadores, 2026-12-06

Base autorizada `8abeb9c95629715f5a23e7db410e28024c2c25ea` (`adventura-3.3-stable`). Compilación incremental `make modern -j8` desde `game/`, código 0, con GNU Arm 14.2.1, newlib 4.5 y binutils 2.44 en Debian 13 de Codex Cloud. Se reutilizaron los objetos disponibles y se recompilaron dependencias de las cabeceras tocadas. Evidencias locales bajo `game/.cache/phase4-1/`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `b8dc9ada4fda0cafd50f251939932666b177b979e24d3176df223b5b05afe0d8` |
| ELF | `9692ad15ab17426202a17f9f3944903ffc59fb8726a77386cdb0f002af22480e` |
| Mapa | `b59935e5f305b65021ce93dad947aa00bce928a579684a708164b5b7cd869bbc` |

ROM enlazada **23.322.704 B**, EWRAM **239.480 B**, IWRAM **28.204 B**. ROM −984 B frente al artefacto documentado de 3.3 y **−896 B** frente al build base en el mismo entorno (23.323.600 B). EWRAM e IWRAM sin variación. ROM en disco 33.554.432 B por relleno. Sin cambios de ABI persistente ni bytes recuperados en el guardado. `teams[3]` intacto.

Reproducción desde `game/` en el entorno preparado:

```bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
install -m 755 tools/mgba/mgba-rom-test /workspace/.adventura-tools/mgba-rom-test
make modern -j8
make check -j4 TESTS=test/battle/exp.c \
  TEST_SRCS="test/battle/exp.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c" \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
mkdir -p .cache
work=$(mktemp -d .cache/phase4-1-run.XXXXXX)
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
python3 test/overworld/NativeRunner.py run --bundle "$work/bundle" --out "$work/runs" \
  --case-name AdventuraExperienceFresh test/overworld/lua/AdventuraExperience.lua
python3 test/overworld/NativeRunner.py run --bundle "$work/bundle" --out "$work/runs" \
  --case-name AdventuraExperienceContinue --env PW_EXP_PRIOR_SAVE=1 \
  test/overworld/lua/AdventuraExperience.lua pokemonworld.gba \
  ../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
python3 test/overworld/SavePatch.py --check
python3 tools/verify_arceus_exclusion.py
```

C: **17/17 en total**, 16/16 de EXP (`exp-c-v2.log`) y 1/1 sobre copias de Repartir Exp (`item-c.log`). El primer enlace de pruebas omitió `test/test_test_runner.c` y terminó antes de ejecutar casos. Lua: **16/16** partida nueva (`fresh-final.log`) y **16/16** partida propia anterior con Save/Continue (`continue-final.log`). En ambos constan `VERDICT` y `case-result` aprobados. La fixture conserva SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. `SavePatch.py --check` código 0, exclusión de Arceus cinco PASS y 18/18 entradas deshabilitadas, `ValidateConfigRules.py` 13 reglas comprobadas. Los casos Lua usan encuentros guionizados y equipos desechables, sin sesiones completas de campaña. La suite general no se ejecutó.

## 3.3 — integridad y reutilización de ROM, 2026-12-06

No hubo build ni cambio funcional. `phase3-3-integrity.log` local contrastó los tres artefactos con sus SHA-256 documentados: ROM `058927d2e46fd5535b928fff705f880f504bdb41e97d3a9fbde5ec05fd96cc2e`, ELF `23eeca4b08d5240fc9c4a22db8f2cf3f3cf113db139225c870ef0743e9ad43aa`, mapa `ec506aacba5168fabdc3c596d99abfeab7f86578eab6bd3781984d3f51c6db89`. Verificó diferencia funcional vacía entre `adventura-3.1-stable` y `adventura-3.2-stable`, nueve veredictos/case-result de 3.1 (149/149), cinco PASS de 3.2 y presupuesto del log de enlace: ROM 23.323.688 B, EWRAM 239.480 B, IWRAM 28.204 B. Guardado v16/AMND sin cambio. No se repitieron pruebas ni `make modern`.

## 3.2 — verificación sin nuevo build, 2026-12-05

No se modificó código funcional y **no se compiló**. Se reutilizó la ROM propia de 3.1: SHA-256 ROM `058927d2e46fd5535b928fff705f880f504bdb41e97d3a9fbde5ec05fd96cc2e`, ELF `23eeca4b08d5240fc9c4a22db8f2cf3f3cf113db139225c870ef0743e9ad43aa`, mapa `ec506aacba5168fabdc3c596d99abfeab7f86578eab6bd3781984d3f51c6db89`; ROM enlazada 23.323.688 B, EWRAM 239.480 B, IWRAM 28.204 B. v16/AMND, offsets, checksums y `teams[3]` sin cambio. Desde `game/`: `python3 tools/verify_arceus_exclusion.py > docs/personal-edition/phase3-2-exclusion-check.log 2>&1` terminó código 0, cinco mensajes PASS. Inspección adicional de `src/pokedex.c`, `pokedex_plus_hgss.c`, `pokemon.c`, `battle_net.c` y generadores documentada en `AUDIT.md`. No hubo pruebas Lua nuevas porque las rutas jugables no cambiaron y la tabla compilada confirma la deshabilitación. Log local excluido de Git.

## 3.1 — ROM propia y pruebas dirigidas, 2026-12-05

Desde `game/`: `make modern -j8 > docs/personal-edition/phase3-1-build-v1.log 2>&1`, código 0, sin `make clean` ni cambio de Makefile. Advertencias de deprecación heredadas; ningún error de enlace. SHA-256 ROM `058927d2e46fd5535b928fff705f880f504bdb41e97d3a9fbde5ec05fd96cc2e`, ELF `23eeca4b08d5240fc9c4a22db8f2cf3f3cf113db139225c870ef0743e9ad43aa`, mapa `ec506aacba5168fabdc3c596d99abfeab7f86578eab6bd3781984d3f51c6db89`. ROM enlazada 23.323.688 B (+320 frente a 2.4), EWRAM 239.480 B e IWRAM 28.204 B (sin cambio). `python3 test/overworld/SavePatch.py --check > docs/personal-edition/phase3-1-save-check.log 2>&1` código 0. Bundle local: `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase3-1-bundle-v1`.

Comando base desde `game/`: `python3 test/overworld/NativeRunner.py run --bundle .cache/phase3-1-bundle-v1 --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/<salida> test/overworld/lua/<Caso>.lua > docs/personal-edition/<log>.log 2>&1`. Para casos especiales anteponer `--env PW_EGG_FEMALE=1` o `--env PW_EGG_ORDINARY=1` antes de `--out`. Para partida propia anterior, añadir los argumentos finales `.cache/phase3-1-bundle-v1/pokemonworld.gba docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav`. Comprobar `VERDICT` y `case-result` además del código de salida; solo partidas desechables.

| Caso / condición | Resultado | Log final |
|---|---:|---|
| `AdventuraStarterEgg`, masculino / femenino | 10/10; 11/11 | `phase3-1-male.log`; `phase3-1-female.log` |
| `HoennStarter`, huevo + Torchic + primer combate + Continue | 44/44 | `phase3-1-starter-final.log` |
| `AdventuraEggHatch`, Latios / Latias / Togepi ordinario | 14/14; 15/15; 15/15 | `phase3-1-hatch-final.log`; `phase3-1-female-hatch-final.log`; `phase3-1-ordinary-final.log` |
| `HoennStart`, `HoennStartFemale` | 17/17; 20/20 | `phase3-1-male-intro-final.log`; `phase3-1-female_intro-final.log` |
| `AdventuraOwnSaveNoEgg`, propia anterior v16/AMND | 3/3 | `phase3-1-old-save.log` |

Nueve ejecuciones: **149/149**. Fixture anterior `own-v16-story.raw.sav` SHA-256 antes/después `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. La prueba de eclosión puso ciclos a cero y contador de pasos cerca del límite solo en memoria de emulador; ejecutó un paso y la escena de eclosión reales. Capturas y SaveRAM desechable en `.cache/phase3-1-*`. Intentos previos conservados como diagnóstico, sin sumarlos. No se repitió ABI ni suite general por no cambiar layout ni haber dependencia directa.

## 2.4 — build y pruebas climáticas dirigidas, 2026-12-05

Desde `game/`: `make modern -j8 > docs/personal-edition/phase2-4-build-v1.log 2>&1`, código 0, sin `make clean` ni cambio de Makefile. Advertencias heredadas de `bug_contest`, `oak_speech`, `regional_travel`, `rtc` y `scrcmd`; ningún error. SHA-256 ROM `aaaab2afa01c062c572fc4e8acc1f281956a5245eb1fc62e568e23faf33dd445`; ELF `622112200e2e0eb6d1a19964530aa3086455cd645bf2657c6ca46459d759ae05`; mapa `32a18d2dd4169ef5d4179c6976bc1341cb876b922107b56df9bd74a87e90eef8`. Enlace: ROM 23.323.368 B, EWRAM 239.480 B, IWRAM 28.204 B; sin delta respecto a 2.3. El cambio de bytes del binario sin cambio de tamaño es la configuración `B_OVERWORLD_SNOW=GEN_8`. `python3 test/overworld/SavePatch.py --check` código 0. Bundle: `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase2-4-bundle-v1`.

Lua: `WEATHER_CASE=<normal|sun|rain|hail|trainer|script> python3 test/overworld/NativeRunner.py run --bundle .cache/phase2-4-bundle-v1 --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase2-4-combat-<caso>-final test/overworld/lua/AdventuraWeatherCombat.lua .cache/phase2-4-bundle-v1/pokemonworld.gba docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav > docs/personal-edition/phase2-4-combat-<caso>-final.log 2>&1`. Para `script`, el log/salida es `phase2-4-combat-script.log` / `.cache/phase2-4-combat-script`. Verificar `VERDICT` y `case-result`, no solo exit code. Resultados: normal 10/10, sol 12/12, lluvia 10/10, granizo 10/10, entrenador 8/8, script 10/10: **60/60**. La fixture modifica tiempo y ejecuta el script `setweather` real, sin escribir directamente el clima de combate. Capturas por caso y mediciones `BATTLE_RESOURCE` en logs. Los primeros logs con error de sintaxis/variable de entorno y el filtro C «No tests found» se conservan como diagnóstico, sin contarlos.

C dirigido: `make check -j8 TESTS=test/battle/weather/hail.c TEST_SRCS="test/battle/weather/hail.c test/battle/weather/rain.c test/battle/weather/sunlight.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c"` (6/6). Para cambiar solo `TESTS` sin recompilar fuentes se actualiza la fecha de `build/emerald-test/test/test_runner_args.o` con `touch` antes de `make check`; Makefile religa y parchea el filtro. Archivos y resultados: `weather/rain.c` 3/3, `weather/sunlight.c` 3/3, `adventura_weather_battle.c` 2/2, `ability/snow_warning.c` 5/5, `ability/drought.c` 3/3, `ability/drizzle.c` 4/4 y `weather/snow.c` 2/2, cada uno en `phase2-4-battle-{rain,sun,own,snow-warning,drought,drizzle,snow-other}.log`. Total **28/28**. Para otros filtros usar `TEST_SRCS` con los archivos pertinentes y los tres `test_runner*.c`; `TESTS` acepta una sola ruta de archivo cada vez. El primer intento con tres rutas concatenadas terminó «No tests found»: sin veredicto, conservado en `phase2-4-battle-weather-directed.log`.

Los casos C de clima prueban daño real, inmunidades, neutralización, habilidades, duraciones y sustitución del clima. La transferencia exterior→combate se probó en ROM mediante Lua; combinar ambas evidencias no equivale a haber ejecutado todas las combinaciones posibles de mapas y habilidades. No se ejecutó la suite general ni se repitieron 2.1–2.3.

## 2.3 — build final y pruebas dirigidas, 2026-12-05

`make modern -j8 > docs/personal-edition/phase2-3-build-final.log 2>&1`: código 0, incremental, sin `make clean` ni cambio de Makefile. ROM SHA-256 `83630801eeb484777770e51f37d7456753051f418c50c9f8a38ca97294481314`; ELF `fdac4906a754ea45945f51b32efcf408713a7c9cb7745569b5e24b4f8ad771e9`; mapa `32a18d2dd4169ef5d4179c6976bc1341cb876b922107b56df9bd74a87e90eef8`. Enlace ROM 23.323.368 B, EWRAM 239.480 B, IWRAM 28.204 B. El primer build falló por declaración adelantada omitida; `phase2-3-build-v2.log` pasó con `WEATHER_SUNNY` provisional; el build final corrigió la correspondencia a `WEATHER_DROUGHT`. Las advertencias de `oak_speech`, `scrcmd`, `swsh_party_menu` y `trainer_see` de v2 son heredadas; no se modificaron esos módulos. `SavePatch.py --check` código 0 (`phase2-3-save-check.log`).

Bundle: `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase2-3-bundle-final`. Desde `game/`: `python3 test/overworld/NativeRunner.py run --bundle .cache/phase2-3-bundle-final --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/<salida-nueva> test/overworld/lua/<Caso>.lua .cache/phase2-3-bundle-final/pokemonworld.gba docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav > docs/personal-edition/<log-nuevo>.log 2>&1`. Confirmar `VERDICT` y `case-result`; el runner puede devolver 0 pese a aserciones fallidas.

| Caso / log final | Resultado |
|---|---:|
| `AdventuraWeather` / `phase2-3-final-weather-v2.log` | 31/31 PASS |
| `AdventuraWeatherPriority` / `phase2-3-final-AdventuraWeatherPriority.log` | 14/14 PASS |
| `AdventuraWeatherDistribution` / `phase2-3-final-AdventuraWeatherDistribution.log` | 6/6 PASS |
| `AdventuraWeatherRollover` / `phase2-3-final-AdventuraWeatherRollover.log` | 10/10 PASS |
| `AdventuraWeatherResources` / `phase2-3-final-resources-v2.log` | 24/24 PASS |
| `AdventuraWeatherScene` / `phase2-3-scene-v1.log` | 7/7 PASS |
| `AdventuraWeatherBattle` / `phase2-3-battle-v2.log` | 12/12 PASS |
| Regresión `AdventuraVisualCycle` / `phase2-3-final-visual-v2.log` | 22/22 PASS |

Los intentos previos `phase2-3-weather-v1`, `phase2-3-priority-v1`, `phase2-3-distribution-v1`, `phase2-3-rollover-v1`, `phase2-3-resources-v1/v2/v3`, `phase2-3-battle-v1` y `phase2-3-final-visual-v1` se conservan localmente con su ROM y veredicto; no sustituyen los resultados finales. Capturas y Save/Continue desechable bajo `.cache/phase2-3-*`.

## 2.2 — ciclo visual dirigido, 2026-12-05

Sin cambios funcionales ni build. Se verificaron los hashes de ROM/ELF/mapa de 2.1: `4f693e873ff47c7ca919b8f1b2d4a1b58f8532b64b8eda17730bf9225b5f66be`, `bef3b6551ccd3d7b278ce5cf020a8025c645c7d0ea103791d6d61198dd444bd1`, `44a6790ecefaffa866e2f981f667a2ee17d3bfdda64093c114850d792d34278c`. Enlace sin delta: ROM 23.323.064 B, EWRAM 239.468 B, IWRAM 28.204 B. `AdventuraVisualCycle` 22/22 PASS (`phase2-2-visual-v2.log`) y `AdventuraVisualBattle` 11/11 PASS (`phase2-2-visual-battle-v7.log`), verificados `VERDICT` y `case-result`. Comando exacto en `PROJECT_STATUS.md`; capturas en los respectivos directorios `.cache/phase2-2-visual-*`. Los intentos fallidos `phase2-2-visual-battle[-v2..v6].log` se conservan como evidencia de preparación. Formato v16/AMND y ABI sin cambio; ABI y build no repetidos.

## 2.1 — cierre de registro diario u32, 2026-12-05

`make modern -j8 > docs/personal-edition/phase2-1-build-day32.log 2>&1` desde `game/` en Ubuntu nativo: código **0**, sin `make clean`, sin cambio de Makefile. ROM SHA-256 `4f693e873ff47c7ca919b8f1b2d4a1b58f8532b64b8eda17730bf9225b5f66be`; ELF `bef3b6551ccd3d7b278ce5cf020a8025c645c7d0ea103791d6d61198dd444bd1`; mapa `44a6790ecefaffa866e2f981f667a2ee17d3bfdda64093c114850d792d34278c`. Enlace: ROM 23.323.064/33.554.432 B, EWRAM 239.468/262.144 B, IWRAM 28.204/32.768 B. Frente al WIP: ROM −16 B, RAM sin cambio. `SavePatch.py --probe` **53/53**, `--check` código 0; `game/docs/personal-edition/phase2-1-abi-resume.log`. Bundle: `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase2-1-bundle-day32`.

Comando dirigido desde `game/`: `python3 test/overworld/NativeRunner.py run --bundle .cache/phase2-1-bundle-day32 --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/<salida-nueva> test/overworld/lua/<Caso>.lua [ROM-del-bundle] [fixture-propia] > docs/personal-edition/<log-nuevo>.log 2>&1`. Omitir ROM/fixture para partida nueva. Confirmar `VERDICT` y `case-result`, no solo exit code.

| Caso afectado / fixture | Veredicto | Log |
|---|---:|---|
| `AdventuraTimeDaily`, v16 propia: día ordinario, 65535→65536, saltos 65.536/65.537, ciclos de clima/Abedul, Save/Continue y no duplicación | 27/27 PASS | `phase2-1-day32-daily-v5.log` |
| `AdventuraTimeMigration`, partida nueva | 10/10 PASS | `phase2-1-day32-newgame-v2.log` |
| `AdventuraTimeMigration`, propia v16 anterior | 10/10 PASS | `phase2-1-day32-own-v16-v2.log` |
| `AdventuraTimeMigration`, slot anterior íntegro/reciente corrupto | 10/10 PASS | `phase2-1-day32-slot-recovery.log` |
| `AdventuraTimeWipLoad`, guardado auténtico WIP | 8/8 PASS | `phase2-1-day32-wip-auth-v2.log` |
| `AdventuraTimeWipLoad`, variante WIP con 0xA4 no nulo, semilla y Continue | 9/9 PASS | `phase2-1-day32-wip-v3.log` |
| `AdventuraTimeMigration`, premio semanal reclamado en v16 anterior | 11/11 PASS | `phase2-1-day32-weekly.log` |
| `AdventuraTimeCycle`, seis Pokémon/PC/identidad/progreso, Save/Continue | 14/14 PASS | `phase2-1-day32-rich.log` |

Fixture WIP auténtica: copia sin tráiler mGBA de `phase2-1-final-rich/.../Verify1.sav`, SHA-256 `3d054778f6256dccabb6b2e46c19349346c1881bc759edfc47914d0d9d8fffdd`; variante con 0xA4=`DEADBEEF`, checksum recalculado, SHA-256 `51873d7657fb19077e22673347130c36291b8a26a8fc6096ce0c8e57a62f08ad`. Ambas locales en `.cache/phase2-1-fixtures/`. El guardado del caso diario final mostró dos slots `OK`, contadores 2/1, marcador 0x4D42 y día 65.537. Los intentos `daily-v1/v2` fallaron por usar un puntero SaveBlock2 antiguo tras warp; `v3` pasó 21/21, `v4` 25/25 y `v5` 27/27 tras ampliar aserciones de fixture. No hubo corrección funcional posterior al build. Las pruebas previas de RTC, combate, regiones y escenas de la ROM WIP siguen como evidencia sin repetición por no cambiar esos caminos.

## 2.1 — nota de checkpoint WIP

El último build `phase2-1-build-final-cleanup.log` terminó código 0 y produjo artefactos byte idénticos a los hashes de la sección siguiente. Es build válido, **no aceptación completa de 2.1**: falta corregir y probar el caso de 65.536 días sin procesamiento de eventos, detallado en `PROJECT_STATUS.md`. Bundle, ROM, ELF, mapa, objetos y logs quedan locales.

## 2.1 — build incremental y pruebas dirigidas, 2026-12-04

Desde Ubuntu nativo `game/`: `make modern -j8 > docs/personal-edition/phase2-1-build-final.log 2>&1` terminó código 0, sin `make clean` ni cambio de Makefile. ROM SHA-256 `5867a19f3d7379b887bb968ee381024797cb6396e49f335af2bc1da214638ad3`, ELF `c959a75df00c9bcef9234767674d89aeeecf70b197299b2e9f8d6cb6b67fd2ef`, mapa `ca6fc8a19793f14bda0aea9ca6e9643932f135f90b3aaa4e01d1b6a318f91f1a`. Enlace: ROM 23.323.080/33.554.432 B, EWRAM 239.468/262.144 B, IWRAM 28.204/32.768 B. Frente a 1.4: ROM −224 B, EWRAM 0 B, IWRAM −8 B. ROM en disco rellena a 32 MiB. No hubo error ni advertencia nueva en el build final. `python3 test/overworld/SavePatch.py --probe` 53/53 y `--check` código 0; tamaños y offsets en `SAVE_COMPATIBILITY.md`. La última edición de `src/main.c` corrigió la interpretación binaria de la fecha sintética; el build final y sus pruebas de partida nueva/escena la incluyen.

Bundle final: `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase2-1-bundle-stable`. Emulador `.cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless`. Comando de caso: `python3 test/overworld/NativeRunner.py run --bundle .cache/phase2-1-bundle-stable --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/<salida-nueva> test/overworld/lua/<Caso>.lua [ROM-del-bundle] [fixture-propia-desechable] > docs/personal-edition/<log-nuevo>.log 2>&1`. Omitir los dos argumentos finales para partida nueva. Verificar `VERDICT`, `case-result` y código de salida; el runner puede devolver 0 en preparación fallida. No repetir sin razón las pruebas previas.

| ROM | Caso | Resultado | Log |
|---|---|---:|---|
| Final `5867a19f…638ad3` | Partida nueva y reajustes (`AdventuraTimeMigration`) | 9/9 | `phase2-1-stable-newgame.log` |
| Final | Transición durante escena Hoenn (`AdventuraTimeScene`) | 4/4 | `phase2-1-stable-scene.log` |
| Previa `bf9ad3aa…6a621dfa2e2f` | Partida propia v16 anterior y dos reajustes | 9/9 | `phase2-1-final-migration-v4.log` |
| Previa | Premio semanal previo preservado (fixture propia derivada) | 10/10 | `phase2-1-final-weekly-v1.log` |
| Previa | Día/noche 20/30, guardado/Continue, equipo/cajas/identidad/progreso, sin avance offline | 14/14 | `phase2-1-final-rich-v2.log` |
| Previa | Evento diario único, reajuste y día de 16 bits 65535→0 | 14/14 | `phase2-1-final-daily-v4.log` |
| Previa | Combate activo al cruzar 20 min | 4/4 | `phase2-1-final-battle.log` |
| Previa | Continuidad Hoenn/Johto/Kanto | 9/9 | `phase2-1-world-v2.log` |
| Previa | RTC emulado en año 2100, sin cambio de fuente | 9/9 | `phase2-1-time-cycle-rtc2100.log` |
| Previa | Slot anterior válido/reciente corrupto; antiguo offset no nulo; recuperación v16 anterior | 8/8 cada uno | `phase2-1-older-slot-v1.log`, `phase2-1-old-offset-v1.log`, `phase2-1-recover-old-v2.log` |

Intentos diagnósticos anteriores (ciclo v2/v3 con comparación excesiva, diario v1 en Centro, recuperación v1 con tráiler mGBA, invocación inicial de migración errónea) se preservan como fallos de fixture/runner, no fallos funcionales. Las mediciones dinámicas globales no se realizaron. `RegionalTravelSave.teams[3]` no se liberó.

## 1.4 — build final del tour y cierre dirigido, 2026-12-04

Desde `game/`: `make modern -j8 > docs/personal-edition/phase1-4-build-tour-final.log 2>&1` terminó con código **0** sin `make clean` ni edición de Makefile. SHA-256: ROM `1c0efc742bdf9ba8d675083d8721013bbf42837325af1857b9a892cc0f125640`; ELF `eb650cff199c8f3fab5ea844ff9c924025795754e3fedd1e5772ed3a8ae66893`; mapa `c9976816f52a02b32f04b294800b8a5e3632dffbb20b11371da9a276edf70dbd`. Mapa del enlazador: ROM **23.323.304 B / 33.554.432 B (69,51 %)**, EWRAM **239.468 / 262.144 B (91,35 %)**, IWRAM **28.212 / 32.768 B (86,10 %)**. Respecto a la ROM probada de entrada: ROM +8 B, RAM igual. Binario `pokemonworld.gba` rellenado a 33.554.432 B. Aviso heredado de newline en `JohtoVictoryRoad_1F/scripts.inc` y avisos de waitstate de macros; build aprobado.

Bundle: `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase1-4-tour-final-bundle` (0). Caso final:
```sh
python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-4-tour-final-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase1-4-tour-final-run-v4 test/overworld/lua/AdventuraTourClosing.lua > docs/personal-edition/phase1-4-tour-final-v4.log 2>&1
```
Código 0, **VERDICT 13/13 PASS**, **case-result passed**. Captura `.cache/phase1-4-tour-final-run-v4/AdventuraTourClosing-m09za76f/evidence/AdventuraTourClosing_13_tour_page_12.png` muestra Johto recomendado y Kanto opcional; captura final y aserciones verifican finalización, control y ausencia de cambios en datos. Intento v1 10/13: la fixture aceptaba la opción equivocada; v2/v3 13/13 pero capturas tomadas antes de completar la línea; v4 corrige solo la sincronización de captura. Logs y capturas previos conservados. Los siete casos 161/161 se ejecutaron con la ROM anterior; su código funcional no cambió, solo texto del cierre y comentarios. No se repitieron.

## Histórico — checkpoint 1.4 interrumpido, 2026-12-04

La ROM 1.4 válida sigue siendo la del build `phase1-4-build-entry-v1.log` (código 0; hashes y 23.323.296/239.468/28.212 B en `PROJECT_STATUS.md`). **El cambio posterior de texto `RegionHub_Text_TourClosing` no está compilado**; no atribuirle los resultados siguientes. Todos los casos usaron `.cache/phase1-4-entry-bundle` y el emulador `.cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless`; `VERDICT` y `case-result` aprobados:

| Caso | Resultado final | Log local |
|---|---:|---|
| `AdventuraRegionalEntry.lua` | 11/11 | `phase1-4-entry-v3.log` |
| `AdventuraJohtoStarter.lua` | 31/31 | `phase1-4-johto-starter-v10.log` |
| `AdventuraKantoStarter.lua` | 21/21 | `phase1-4-kanto-starter-v13.log` |
| `AdventuraJohtoCapacity.lua` | 26/26 | `phase1-4-johto-capacity-v7.log` |
| `AdventuraKantoCapacity.lua` | 24/24 | `phase1-4-kanto-capacity-v3.log` |
| `AdventuraRegionalReturn.lua` | 35/35 | `phase1-4-regional-return-v12.log` |
| `AdventuraMagnetTrain.lua` | 13/13 | `phase1-4-magnet-train-v2.log` |

Los intentos diagnósticos anteriores y sus capturas se conservaron; no sustituir sus fallos por éxito no ejecutado. Elm: oferta, regalo, misión, escena real de Mr. Pokémon/Oak y llamada real de Ruta 30; Silver: primer combate y avance de escena. Kanto: Oak, regalo, Continue y combate inicial real. Ninguna campaña completa se recorrió. Las fixtures establecieron Liga/107 capturas, estados previos y líder del equipo; las interacciones y combates afirmados se ejecutaron en ROM. El cambio inicial de identidad regional de Pokémon al salir por primera vez del hub fue observado; después el equipo se mantuvo byte a byte. El test de tren fijó Radio Tower completada como precondición, y usó el embarque real.

**Reanudar sin limpieza:** `cd /home/censurado/Proyectos/Pkmn-Adventura-Mundi/game`; `make modern -j8 > docs/personal-edition/phase1-4-build-tour-final.log 2>&1`; `sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map`; `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase1-4-tour-final-bundle`. Para un caso dirigido afectado: `python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-4-tour-final-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase1-4-tour-check test/overworld/lua/AdventuraRegionalEntry.lua > docs/personal-edition/phase1-4-tour-check.log 2>&1`; verificar explícitamente `VERDICT` y `case-result`. Preparar o adaptar una comprobación del cierre del tour si ningún caso existente cubre esa línea. No repetir los siete casos aprobados por un cambio de texto ajeno a sus rutas.

# Compilación y validación de referencia — Fase 0

## 1.4 — build y pruebas iniciales WIP, 2026-12-04

Desde `game/`: `make modern -j8 > docs/personal-edition/phase1-4-build-entry-v1.log 2>&1` pasó, código 0; advertencias heredadas de waitstate, sin `make clean` ni Makefile temporal. ROM enlazada 23.323.296 B (69,51 %), EWRAM 239.468 B (91,35 %), IWRAM 28.212 B (86,10 %). SHA-256 ROM `9b1416b5fe3587c4cc435e2582ac56d4147422a6d5e5307e85e5c583af027116`; ELF `04e3a492c2bd276562b36dc4bfd781faf87d393338de73528f50a8c06123ac90`; mapa `a73d364c560ebd000e09fc1e6d080f6239902696dfe9da8406ae9e6d6764a022`. Bundle: `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase1-4-entry-bundle`.

Ejecutar caso dirigido: `python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-4-entry-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/RESULTADO test/overworld/lua/CASO.lua > docs/personal-edition/RESULTADO.log 2>&1`. Resultados finales hasta ahora: `AdventuraRegionalEntry.lua` 11/11 (`phase1-4-entry-v3.log`), `AdventuraJohtoStarter.lua` 14/14 (`phase1-4-johto-starter-v3.log`), `AdventuraKantoStarter.lua` 12/12 (`phase1-4-kanto-starter-v6.log`). Veredictos Lua y `case-result` aprobados; el runner puede salir 0 con fallo de caso. Logs de diagnósticos v1/v2 y Kanto v1–v5 conservados; sus fallos de fixture/offset no cuentan como prueba superada. El resto de criterios de 1.4 permanece pendiente en `PROJECT_STATUS.md`.

## Subtarea 1.3 — build final y validaciones dirigidas, 2026-12-03

Desde `/home/censurado/Proyectos/Pkmn-Adventura-Mundi/game`, `make modern -j8 > docs/personal-edition/phase1-3-build-frontier-gate.log 2>&1` pasó (código 0; waitstate heredados). Nuevo bundle local `.cache/phase1-3-frontier-bundle`, construido con `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase1-3-frontier-bundle`. ROM enlazada 23.323.568 B; EWRAM 239.468 B; IWRAM 28.212 B. SHA-256 ROM `33d8178573bda63830377e3f5f8091f3cd3e9deb7f78e0b2c4a454c62ef385fb`, ELF `00fbdff35c624c7b57fad76751b7d78c8ffafdb4c1c5c76a045312c13c0a76e1`, mapa `76b3a60971078acb1d8da15f3e8831f0a7cf0156aa7e90d2e4ab8906e7b71404`. El archivo ROM está rellenado a 32 MiB. No hubo cambio de Makefile ni `make clean`.

`python3 test/hoenn_dex_reachability.py`: 214 especies, umbral 107, 105 directas conservadoras en mapas ordinarios de Hoenn más dos evoluciones a nivel 10. C `test/international_unlock.c` 4/4 del checkpoint previo, sin repetición. Dirigidas Lua con ROM final: `HoennStartFemale.lua` 20/20, `HoennStarter.lua` 44/44, `HoennInternational.lua` 33/33 y `HoennFrontierGate.lua` 5/5; en cada log coinciden `VERDICT` y `case-result: passed`. `HoennStart.lua` masculino 17/17 del build anterior no se repitió porque la corrección solo afecta al script del Frente Batalla. Logs finales: `phase1-3-female-v1.log`, `phase1-3-starter-v13.log`, `phase1-3-international-v12.log`, `phase1-3-frontier-gate-v6.log`. Todos los intentos diagnósticos permanecen locales.

Comando reproducible para cada Lua (sustituir `NAME` y `OUT`): `python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-3-frontier-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/OUT test/overworld/lua/NAME.lua > docs/personal-edition/OUT.log 2>&1`. Leer veredicto Lua además de código de salida. `HoennInternational` usa capturas/flags controladas para probar bordes de progresión, pero ejecuta las interacciones reales con Abedul/ferri, sin escribir la bandera de autorización. `HoennStarter` recorre la introducción y primer combate reales. Fixtures desechables, guardados y bundle ignorados por Git. Campañas completas, rutas postgame exhaustivas y picos dinámicos siguen fuera de esta ejecución.

## Subtarea 1.3 — checkpoint WIP interrumpido, 2026-12-03

Ubuntu nativo, `cd /home/censurado/Proyectos/Pkmn-Adventura-Mundi/game`. Build incremental `make modern -j8 > docs/personal-edition/phase1-3-build-gate.log 2>&1`: código 0; advertencias heredadas `explicit waitstate follows implicit waitstate`. No `make clean` ni Makefile temporal. ROM 23.323.480 B / 32 MiB (69,51 %), EWRAM 239.468 B, IWRAM 28.212 B; SaveBlock1/2/3 y Storage sin cambio de estructura. SHA-256 ROM `61661b35e07afc9d5efb21fdda969439b9fb85daaaec9033d492e5c37478b08a`, ELF `161fd1b44a454f773264e67da2d4967419203e6be11177450dfe11155eed0a87`, mapa `27a70066f03eb7009dda11bec87d8378be2cb9a6680fb9fb6ee834c6b442fc56`. ROM WIP, no versión estable.

Comandos ya ejecutados (no repetir sin necesidad):
```sh
python3 test/hoenn_dex_reachability.py
make check -j8 TESTS=test/international_unlock.c TEST_SRCS="test/international_unlock.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c" > docs/personal-edition/phase1-3-test-international.log 2>&1
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase1-3-bundle
python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-3-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase1-3-hoenn-start-v13 test/overworld/lua/HoennStart.lua > docs/personal-edition/phase1-3-hoenn-start-v13.log 2>&1
python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-3-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase1-3-international-v2 test/overworld/lua/HoennInternational.lua > docs/personal-edition/phase1-3-international-v2.log 2>&1
```

Resultados: alcance estático de 107/214 PASS; C 4/4 PASS; Lua HoennStart 17/17 PASS; Lua HoennInternational **7/10 FAIL**. El runner puede devolver código 0 con veredicto Lua fallido: leer `VERDICT` y `case-result` en cada log. Los logs `phase1-3-hoenn-start-v2` a `v12` y `phase1-3-international-v1` son diagnósticos, conservados. No se ejecutó prueba de inicial, femenina, persistencia de desbloqueo ni ferri exitoso.

Reanudar primero el caso fallido, después nuevos casos dirigidos con `--out .cache/<nombre-nuevo>` y log nuevo; comprobar veredicto Lua. No repetir build/ABI/1.1/1.2 aprobados salvo invalidez por corrección posterior.

## Cierre dirigido de 1.2 — 2026-12-03

Sin nuevo build de ROM: se reutilizaron ROM, objetos, bundle y emulador del build 1.2 indicado abajo. Desde `/home/censurado/Proyectos/Pkmn-Adventura-Mundi/game`:

```sh
python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-2-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase1-2-centers-run test/overworld/lua/GlobalTeamCenters.lua > docs/personal-edition/phase1-2-centers-whiteout.log 2>&1
python3 test/overworld/NativeRunner.py run --bundle .cache/phase1-2-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase1-2-openings-run test/overworld/lua/GlobalTeamOpenings.lua > docs/personal-edition/phase1-2-openings.log 2>&1
```

Ambos casos finales terminaron con código 0 y veredicto propio PASS: `GlobalTeamCenters` **57/57**, `GlobalTeamOpenings` **12/12**. El runner puede devolver código 0 aunque el caso Lua haya fallado; el veredicto del log y `case-result` son obligatorios. Centro Johto `77/0` tras whiteout real de combate con derrota forzada; identidad, personalidad, OT, censo y cajas preservados, más guardado/Continue posterior. Centros de las tres regiones registrados y persistentes; llegadas originales Kanto `37/5`, Johto `76/4`, Hoenn `1/1`, sin cambio de equipo ni PC. El combate de depuración sustituía el equipo en el primer intento (52/54); se corrigió la fixture restaurando el Pokémon antes de la derrota. El primer intento de entradas falló 1/2 por no elegir YES; corregida la interacción de prueba. Logs diagnósticos y capturas locales conservados. No se ejecutaron campañas completas ni suite general.

## 1.2 — build nativo válido y pruebas dirigidas

Ubuntu WSL en `/home/censurado/Proyectos/Pkmn-Adventura-Mundi/game`: `make modern -j8 > docs/personal-edition/phase1-2-build-native.log 2>&1`, código 0. Se aprovecharon 2.996 objetos existentes; no se usó `make clean` ni se cambió Makefile. ROM SHA-256 `6d09fe6c5a7ce4dc22da9227ca24e9d82d57c2da0506684e22c805d746b4030d`; ELF `2c0bbdf4c40fc97e909f459614c778ec8e5ee44c64cdea762359f417fd4dc878`; mapa `9c722257580de413d7d900ef795763bd9a4b59454c9e918278c426cba638f093`. Enlace: ROM 23.332.080/33.554.432 B, EWRAM 239.472/262.144 B, IWRAM 28.212/32.768 B. Frente a 1.1: ROM enlazada −1.928 B; EWRAM/IWRAM sin cambio medido. Avisos de ensamblador heredados de `waitstate`; no se declaró limpio de advertencias.

`make check -j8 TESTS=test/global_team.c TEST_SRCS="test/global_team.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c"`: código 0, 3/3 casos PASS, log `phase1-2-global-team-unit.log`. `NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase1-2-bundle` pasó. `NativeRunner.py run --bundle .cache/phase1-2-bundle --emulator .cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless --out .cache/phase1-2-global-team-run test/overworld/lua/GlobalTeamTravel.lua`: código 0, 65/65 PASS; log `phase1-2-global-team-lua.log`. El intento inicial del mismo recorrido tuvo 21/21 aserciones pero código 1 por nombre de caso incorrecto; evidencia conservada en el directorio de resultados y se corrigió el identificador. La versión final enriquecida pasó 65/65 (log `phase1-2-global-team-lua-final.log`) con huevo, debilitado, correo, acompañante, seis sentidos regionales, cancelación, PC lleno, guardado/Continue y reinicio después de viaje no guardado. `test/global_team.c` terminó 4/4 (log `phase1-2-global-team-unit-final.log`), incluyendo destinos de reaparición del hub. Los intentos diagnósticos 53/56, 59/60 y el fallo inicial del destino esperado en el test se conservan; el correo usaba un puntero SaveBlock1 obsoleto tras reubicación y el campo derivado `hpLost` se recalcula al cargar un debilitado. No se modificó código funcional por esas correcciones de prueba.


## 1.2 — intento incremental interrumpido, 2026-12-03

Segundo intento incremental con el mismo comando, desde objetos existentes: `make` quedó en estado D de E/S en WSL por más de dos minutos antes de producir salida. Se detuvo controladamente, código 1; `phase1-2-build-resume.log` vacío y Makefile restaurado. El problema de E/S requiere resolución antes de validar 1.2.



`wsl.exe -d Ubuntu -- bash -lc 'make modern -j8 > docs/personal-edition/phase1-2-build.log 2>&1'` con `PW_VERSION := adventura-1.2` temporal y restauración en `finally`. El proceso avanzó por `scaninc` y comenzó un objeto, pero quedó sin avance durante varios minutos y se terminó controladamente: código 1. Log conservado. `Makefile` restaurado sin diff. La ROM SHA-256 `74f228d5d8d209b1bc55edf332e25f6b00fcfb957cf2b14296dccb55424ee303` sigue siendo de 1.1. No declarar compilación ni mediciones de 1.2 aprobadas. Reanudar el mismo build incremental sin `make clean` y registrar salida final, hashes y mapa.


Fecha: 2026-12-02. Fuente clonado en `game/` desde `https://github.com/evilchinesefood/PKMN-World.git`, historial conservado. Commit exacto `2c690f10db1f39f1ca325109abee2d01911f8c59`; `git describe --tags --always --dirty` antes de integrar documentos: `v1.8-227-g2c690f10`. Rama creada: `phase0-audit` desde `master`. Motor declarado por `FEATURES.md`: pokeemerald-expansion 1.16.4; no se actualizó.

## Herramientas y entorno

Windows, PowerShell; Git 2.56.1, Python 3.12.12. `INSTALL.md` requiere GNU Make, compilador/binutils `arm-none-eabi`, newlib, compilador C de host, cabeceras libpng, Python 3 y, para `make check`, libelf1. La compilación recomendada es WSL2/Linux/macOS con `make modern -j8`. En este entorno no se encontraron `make`, `arm-none-eabi-gcc` ni `cc/gcc` de host. `wsl --list --quiet` mostró únicamente `docker-desktop`; el motor Docker no estaba disponible (pipe `dockerDesktopLinuxEngine` inexistente). No se instaló ni actualizó herramienta/dependencia.

## Comandos ejecutados y resultados reales

| Comando | Resultado | Salida relevante |
|---|---|---|
| `python tools/verify_spec.py` | 0, satisfactorio | 32 bloques, 35 535 bytes; SHA-256 `63318ebcd7f46c499f540f8e336e8fc1c929e6c89807f76316a69034ceeb4cee`. |
| `make modern -j8` | 1, sin iniciar compilación | PowerShell: «The term 'make' is not recognized». |
| `python test/validate-host.py` | Informe final 26/44; sesión terminada manualmente después del informe | 18 comprobaciones fallidas en codificación cp1252; no equivale a validación global. |
| `$env:PYTHONUTF8='1'; python test/validate-host.py *> docs/personal-edition/phase0-host-validation.log` | 1; informe final 35/44 | Nueve fallos; log íntegro conservado. La sesión PowerShell requirió cierre tras imprimir el código de salida. |
| `python -X utf8 test/overworld/ValidateZoneStructure.py` | 0, satisfactorio | 501 mapas Hoenn, 399 Kanto, 249 Johto, 2 hub; `issues: []`. |
| `python -X utf8 test/overworld/ValidateConfigRules.py` | 0, satisfactorio | 13 reglas de configuración comprobadas. |

El segundo informe en `phase0-host-validation.log` nombra como fallidos: `TestVerificationModes.py` (GNU Make ausente), `story-progress/run.py`, `ValidateMapEvents.py`, `AuditHideFlags.py` y `special-pokemon/mechanics_audit.py` (compilador/preprocesador C de host ausente); `AuditLegends.py --check` (seis entradas triaged obsoletas en la salida de Windows); `ScanInputChords.py --check` (35 conflictos detectados, 0 allowlisted y rutas Windows que no coinciden con baseline); `ValidateTextWidth.py` (18 entradas de baseline obsoletas); `AuditEngineRegionText.py --check` (33 hallazgos abiertos y una entrada revisada obsoleta). Estos cuatro últimos informes requieren revisión en plataforma soportada antes de atribuirlos al código o modificar baselines. `ValidateMetatileBounds.py` advirtió 309 referencias a metatile en blanco, declaradas baseline, no superadas en modo estricto. Entre los 35 resultados satisfactorios están `ValidateGen13.py`, `ValidateRegionalCenters.py`, `ValidateScripts.py`, `ValidateOwMonPlacements.py`, `ValidateZoneStructure.py`, `ValidateConfigRules.py`, `ValidateEvoRoutes.py`, `TestChampionshipPrizes.py` y `ValidateBattleScenes.py`.

En la primera ejecución Windows no se ejecutaron `make check`, `python test/verify.py build/smoke/full`, Lua/mGBA ni pruebas de partidas. Tampoco se obtuvo ROM/ELF/mapa allí. La instalación posterior de Ubuntu permitió continuar la Fase 0, como se registra abajo. La advertencia RWX descrita en `INSTALL.md` no apareció en este build.

## Continuación con Ubuntu WSL2

Ubuntu WSL2 `6.18.33.2-microsoft-standard-WSL2`; GNU Make 4.4.1, GNU Arm `arm-none-eabi-gcc` 14.2.1, `arm-none-eabi-ld` 2.45.50, GCC de host 15.2.0, Python 3.14.4, libpng 1.6.57. No se instaló ni actualizó nada durante esta continuación. El clon está en `/mnt/c/Users/censurado/Proyectos/Pkmn - Adventura Mundi/game`.

El primer `wsl -d Ubuntu -- make modern -j8` terminó con código 2 antes de compilar el juego: Git en Ubuntu rechazó por «dubious ownership» el clon creado desde Windows, y `check_history.sh` informó erróneamente historial ausente. Se comprobó `git rev-parse --is-inside-work-tree = true` con una excepción temporal y específica, pasada mediante `GIT_CONFIG_COUNT/KEY_0/VALUE_0` solo al proceso. No se cambió la configuración global de Git ni el historial.

Con esa excepción temporal, `make modern -j8` terminó con código **0** y produjo `pokemonworld.gba`, `pokemonworld.elf` y `pokemonworld.map`. Log: `phase0-build-ubuntu.log`. El enlazador informó ROM 23 333 768/33 554 432 B (69,54 %), EWRAM 239 468/262 144 B (91,35 %) e IWRAM 28 212/32 768 B (86,10 %). La ROM propia mide 33 554 432 B por relleno; SHA-256 `cf832ddf361a8866ad4a7ff3a942d27e206d6ad8a4e6a5cf83f4825cf0f553eb`. Identificación: base `v1.8-227-g2c690f10`, commit `2c690f10db1f39f1ca325109abee2d01911f8c59`, sin cambios funcionales. No se distribuye.

El log contiene 264 líneas con «warning:», entre ellas 202 avisos de libpng (`bKGD: invalid index`), 13 referencias a símbolos obsoletos y 12 avisos de funciones sin uso. No hay líneas `error:` ni advertencia RWX observada. Son avisos de la base original; no se corrigieron automáticamente. `arm-none-eabi-size -A` y `arm-none-eabi-nm -S` se ejecutaron para los presupuestos en `MEMORY_BUDGET.md`.

`python3 test/overworld/SavePatch.py --probe` terminó con código 0: **43/43 expresiones de ABI de guardado coinciden con el build**. No equivale a probar una partida ni una migración.

`python3 test/validate-host.py` en Ubuntu WSL2 terminó con código **0**: **44/44 comprobaciones pasaron** en 2318,6 s. Log íntegro: `phase0-host-validation-ubuntu.log`. Esto contrasta los nueve fallos observados en Windows como dependientes del entorno; no se cambiaron baselines ni fuentes para hacerlos pasar. El propio validador indica que no cubre ejecución del juego, pruebas de combate ni emulador.

`TestPaletteDependencies.py` falló inicialmente al ejecutarse desde el clon `/mnt/c/.../Pkmn - Adventura Mundi/game` porque su Makefile temporal no citó una ruta con espacios. Una copia fuente aislada carecía aún del ejecutable generado `scaninc`. Repetida desde el build aislado creado por `test/verify.py smoke` en `/tmp/pkmn-phase0-verification/smoke-yn9u6exs/default`, terminó con código **0, 4/4 PASS**. No se modificó el validador.

## Pruebas de combate y smoke: estado exacto

`make check -j8` compiló el ELF de pruebas y empezó a ejecutar casos con el mGBA incluido. Terminó con código **15** y última línea `make: *** [Makefile:390: check] Killed` durante `Front anims work 1/97`. El log `phase0-make-check-ubuntu.log` contiene 4575 líneas con `PASS`, siete `KNOWN_FAILING` y seis `EXPECTED_FAIL`, sin línea de fallo inesperado detectada; **la suite global está interrumpida, no superada**. No se atribuye causa al cierre del proceso sin evidencia. No se repitió la suite.

`python3 test/verify.py smoke --out /tmp/pkmn-phase0-verification --cache /tmp/pkmn-phase0-cache` terminó con código **1**. Su etapa `build-default` **pasó** en copia aislada (418,477 s) y produjo la misma ROM SHA-256 `cf832ddf361a8866ad4a7ff3a942d27e206d6ad8a4e6a5cf83f4825cf0f553eb`. `bootstrap` falló antes de descargar o abrir mGBA Lua por ausencia de `cmake`; `bind-inputs` y `lua-smoke` no se ejecutaron. Resumen y logs persistidos: `phase0-smoke-ubuntu.log`, `phase0-smoke-summary-ubuntu.json`, `phase0-smoke-summary.txt`, `phase0-smoke-bootstrap.log`, `phase0-smoke-build-default.log`. El árbol aislado permanece temporalmente en `/tmp/pkmn-phase0-verification/smoke-yn9u6exs/`; la copia documental guarda su evidencia si `/tmp` se borra.

En la ejecución anterior se comprobó `cmake` local en Windows y Ubuntu, sin hallarlo. La instalación estándar en Ubuntu es `sudo apt-get update` y `sudo apt-get install cmake`; el intento `sudo -n apt-get install -y cmake` no instaló nada porque requería autenticación interactiva. La continuación posterior figura abajo. `test/verify.py full` no se ejecutó.

## Reanudación de Fase 0 con CMake disponible

Ubuntu mostró `cmake version 4.2.3`. La copia aislada de `/tmp` registrada arriba ya no existía, pero permanecían `pokemonworld.gba`, `pokemonworld.elf` y `pokemonworld.map` del build aprobado. El primer bootstrap de mGBA/Lua descargó y compiló Lua y obtuvo mGBA `669817d03e4858e65d0b992bcd96d3009236cc1e`, pero `git apply` falló en `src/platform/headless-main.c:37`. `git ls-files --eol` mostró el parche rastreado como `i/lf w/crlf` debido a `core.autocrlf=true` del clon Windows. Se copió `bootstrap.py` y el mismo parche con finales LF a `.cache/phase0-mgba-bootstrap/` (caché ignorada; ningún archivo rastreado modificado). El bootstrap repetido desde esa copia terminó con código **0** y generó `mgba-headless 0.11.0` en `/tmp/pkmn-phase0-cache/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless`. Logs: `phase0-bootstrap-resume-ubuntu.log` y `phase0-bootstrap-lf-ubuntu.log`.

`NativeRunner.py bundle` preparó con código **0** la ROM/ELF originales en `/tmp/pkmn-phase0-resume/bundle`. `run-all.sh --profile smoke` terminó con código **0**: **4/4 casos, 88 aserciones** (`SmokeBoot` 10, `WorldTitle` 37, `StoryProgress` 31, `RefuseV13` 10). `StoryProgress` probó cambios de contexto regional, guardado real desde menú, reinicio y Continue, más restauración del heap en el mismo mapa; `RefuseV13` probó rechazo seguro de una fixture v13. No equivalen a completar las tres campañas ni a probar migración v14→v15. Log y evidencia completa: `phase0-lua-smoke-resume-ubuntu.log` y `phase0-lua-smoke-evidence.tgz`.

El intento `make check TESTS='Front anims work'` con límite de 480 s terminó **124 antes de ejecutar el caso**, durante preparación/compilación en `/mnt/c`; `phase0-front-anim-ubuntu.log`. Se copió el ELF de pruebas ya compilado a `/tmp`, se aplicó allí el filtro con `patchelf` y se ejecutó solo ese caso con `mgba-rom-test-hydra`. Este intento directo terminó **124** tras 420 s, repitiendo `still running: Front anims work 1/97` sin avanzar. Log: `phase0-front-direct-ubuntu.log`. La causa precisa y el veredicto funcional de las 97 parametrizaciones siguen sin determinarse; la suite global `make check` permanece **no superada**. El ELF original y el motor no se modificaron.

## Cobertura dirigida del motor original, sin recompilar

Todas las filas siguientes utilizaron el mismo bundle ROM/ELF y partidas desechables en mGBA 0.11.0 fijado al commit `669817d03e4858e65d0b992bcd96d3009236cc1e` con parche de pruebas. Los resultados detallados, capturas y checkpoints están en `phase0-targeted-evidence.tgz` y `phase0-campaign-early-evidence.tgz`; los logs individuales `phase0-*-ubuntu.log` conservan comandos y salidas.

| Caso | Resultado real | Alcance |
|---|---|---|
| `RegionalTravel` | 225/225, código 0 | Viajes, equipos recordados y propiedad de progreso de la base. |
| `TravelSaveContinue` | 292/292, código 0 | Guardar/continuar tras viaje; mapa, región, equipo, PC, dinero y memoria. |
| `RegionalTravelStorage` | 58/58, código 0 | Almacenamiento, huevo, censo y Continue en escenario de estrés. |
| `SaveResetStress` | 149/149, código 0 | 50 rondas de corte/reinicio, incluidos escritura, viaje y combate. |
| `StarterIndexPerRegion` | 25/25, código 0 | Iniciales y regreso entre regiones. |
| `Phase0Heap` (sonda de solo lectura) | 3/3, código 0 | Heap observado: 11 520 B en hub, 15 068 B en menú, 11 520 B al cerrar; límite del escenario en `MEMORY_BUDGET.md`. |
| `KantoPlay --to rival_lab` | 8/8, código 0 | Primer combate rival y checkpoint; no campaña completa. |
| `JohtoPlay --to rival_and_police` | 11/11, código 0 | Rival/policía y checkpoint; no campaña completa. |
| `HoennPlay --to route103` | 10/10, código 0 | Route 103 y checkpoint; no campaña completa. |

El primer intento dirigido de `RegionalTravel` pasó por error el literal `fresh` como ruta de fixture y falló con **0 aserciones** antes de entrar al juego; se corrigió omitiendo ese argumento según `selected.tsv`. Su repetición correcta figura en la tabla. Los resultados automatizados muestran funcionamiento parcial de las tres campañas, nunca sus ocho medallas, liga y retorno completos.

## Punto de reanudación de la validación abierta

No repetir `make modern`, `validate-host`, `SavePatch --probe`, `smoke` ni los casos aprobados de la tabla. Los artefactos base siguen en `game/pokemonworld.gba`, `game/pokemonworld.elf` y `game/pokemonworld.map`; sus hashes constan arriba. En la sesión Ubuntu actual están además el bundle `/tmp/pkmn-phase0-resume/bundle`, el emulador `/tmp/pkmn-phase0-cache/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless` y checkpoints de campañas en `/tmp/pkmn-phase0-resume/campaign`. Los archivos temporales pueden desaparecer tras reiniciar WSL; las evidencias importantes están archivadas en `docs/personal-edition/`.

1. Para continuar casos Lua nuevos desde este estado: en Ubuntu, situarse en `/mnt/c/Users/censurado/Proyectos/Pkmn - Adventura Mundi/game` y ejecutar `export MGBA_HEADLESS=/tmp/pkmn-phase0-cache/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless`. Usar `bash test/overworld/mgba-run.sh <suite.lua> /tmp/pkmn-phase0-resume/bundle/pokemonworld.gba --bundle /tmp/pkmn-phase0-resume/bundle --out /tmp/pkmn-phase0-resume/targeted --case-name <Nombre>`. Para fixture nueva **omitir** el argumento, sin pasar el literal `fresh`.
2. Si `/tmp` se pierde, reconstruir solo herramientas/bundle: `python3 .cache/phase0-mgba-bootstrap/bootstrap.py --prefix /tmp/pkmn-phase0-cache --jobs 8` (copia LF del parche), seguido de `python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out /tmp/pkmn-phase0-resume/bundle`. No recompilar ROM/ELF salvo pérdida o cambio de su hash. Registrar nueva ruta del emulador si cambia la clave de caché.
3. La suite global `make check` conserva 4575 líneas con `PASS` pero no tuvo cierre. La ejecución filtrada directa de `Front anims work` quedó en `1/97` durante 420 s. Antes de decidir repetir otras pruebas, diagnosticar ese estancamiento del corredor/mGBA con la copia temporal del ELF y contrastar el inventario no ejecutado; no atribuirlo a un fallo del juego sin evidencia. No hay un resultado global aprobado.
4. Completar manualmente las campañas y la carga/guardado según `PHASE0_MANUAL_TESTS.md`, usando únicamente partidas desechables. La migración v14→v15 requiere una fixture propia representativa, actualmente no disponible. El perfil `full` no se ejecutó: reconstruiría varias configuraciones ya cubiertas parcialmente y queda fuera de este cierre optimizado.

## Reproducción completa en otro clon, si se requiere

En un clon nuevo con herramientas según `INSTALL.md`: comprobar versiones, verificar SHA-256 de `docs/personal-edition/v3.3/DESIGN_MASTER.md` contra `v3.3/INDEX.md`, ejecutar `python3 test/validate-host.py`, `make modern -j8`, `make check` y `python3 test/verify.py smoke`; conservar código de salida, logs, ROM/ELF/mapa, hashes y guardados de prueba. El comando histórico `python3 tools/verify_spec.py` de la tabla anterior corresponde exclusivamente a v3.1; su fuente se conserva en `historico/v3.1/verify_spec_original.py` y no es una instrucción operativa actual. En el clon actual usar el punto de reanudación anterior para evitar duplicar trabajo. Nunca usar partidas del usuario ni distribuir ROM comerciales.

## Integración documental v3.3 — 2026-12-02

No se ejecutaron nuevos builds ni pruebas del juego. Los resultados y comandos de reanudación anteriores siguen siendo la evidencia del motor original. `make check` y `Front anims work` continúan sin veredicto global; ver `PROJECT_STATUS.md`.

## 1.1 — build interrumpido por cuota (2026-12-02)

ABI antes 43/43 y después 44/44, logs `phase1-1-abi-before.log` y `phase1-1-abi-after.log`. `make modern -j8` se interrumpió durante compilación de objetos; log `phase1-1-build.log`, sin ROM/ELF/mapa nuevos validados. ROM existente: hash base `cf832ddf361a8866ad4a7ff3a942d27e206d6ad8a4e6a5cf83f4825cf0f553eb`. Makefile temporal restaurado. Comandos de reanudación en `PROJECT_STATUS.md`.

## 1.1 — build propio y pruebas dirigidas (estado vigente, 2026-12-02)

`make modern -j8` incremental pasó dos veces: primer enlace propio `phase1-1-build-resume.log`, corrección de confirmación `phase1-1-build-confirmation-fix.log` (código 0). La asignación CLI de `PW_VERSION` no evitó `git describe --dirty`; se usó el cambio temporal documentado bajo `try/finally` y Makefile quedó idéntico a HEAD. No hubo `make clean`. GNU Arm 14.2.1, Ubuntu WSL; advertencias heredadas en build original, ninguna nueva en el build final dirigido. ROM final SHA-256 `74f228d5d8d209b1bc55edf332e25f6b00fcfb957cf2b14296dccb55424ee303`; ELF `333dec07c2af5423fc831110632de0b0fad1b2b61ccc51b632f0c9a1decf646e`; mapa `5535e516449de9838048aa1713090eec877086054e302bfbff1a13033413f06`. ROM base original `cf832ddf361a8866ad4a7ff3a942d27e206d6ad8a4e6a5cf83f4825cf0f553eb`. Se conservan ambos builds y sus logs. Bundle final verificado en `.cache/phase1-1-bundle-confirmation`.

`python3 test/overworld/SavePatch.py --check` pasó (código 0, `phase1-1-savepatch-check.log`). Con primera ROM propia: StoryProgress 31/31, TravelSaveContinue 292/292, RegionalTravelStorage 58/58, SaveResetStress 149/149, cinco rechazos 6/6 cada uno, mezcla futuro/anterior 6/6 y corrupción/anterior 4/4. Con ROM final: v17 con layout alterado 6/6, Opciones/reinicio 9/9, cancelación 7/7, confirmación 7/7, Continue posterior 4/4. Las copias desechables y hashes están en `phase1-1-fixtures/` y `phase1-1-flash-hashes.tsv`; los intentos fallidos de navegación del diálogo (`phase1-1-confirm-overwrite.log`, `-rerun.log`) se preservan pero no se cuentan. La suite completa `make check` y Front anims no se ejecutaron.

Comando de caso dirigido desde `game/` en Ubuntu: `GIT_DIR=/dev/null MGBA_HEADLESS=.cache/phase1-1-mgba/93ba07e7c75df08cfccfb8ae/mgba/build/mgba-headless bash test/overworld/mgba-run.sh test/overworld/lua/RefuseAdventuraSave.lua .cache/phase1-1-bundle-confirmation/pokemonworld.gba docs/personal-edition/phase1-1-fixtures/original-v15-story.sav --bundle .cache/phase1-1-bundle-confirmation --out .cache/phase1-1-cases --case-name Refuse_original_v15 --env PW_EXPECT_REASON=1`. Usar nombre de caso nuevo si se repite por cambio técnico; no sobrescribir la evidencia anterior.

## 1.1 — validaciones acotadas del 2026-12-03 (en curso)

Se conservan sin repetir la ROM propia `74f228d5…303`, el bundle `.cache/phase1-1-bundle-confirmation`, ABI 44/44, SaveResetStress 149/149 y los rechazos ya aprobados. No se recompiló el juego. La corrección de los cinco offsets de warp en `SavePatch.py` pasó `python test/overworld/SavePatch.py --check` (código 0) y el inspector CLI sobre `own-v16-story.sav` y `original-v15-story.sav` (código 0); logs `phase1-1-savepatch-recheck.log`, `phase1-1-savepatch-inspector.log`. La inspección v16 muestra slot 1 íntegro 14/14, versión 16, checksum regional coincidente y cinco warps legibles; la v15 se identifica como formato antiguo rechazado. No se repitió la sonda ABI.

`SavePayloadPersistence.lua` sobre `own-v16-items-mail-id.raw.sav` pasó **13/13**: PC Potion ×7, bolsa Potion ×9, registro de correo no vacío, 11 identidades regionales no nulas, guardado en slot alterno y conservación después de reinicio/Continue. `phase1-1-save-payload-persistence2.log` y `phase1-1-save-payload-postflight.log` muestran slot activo 1 contador 5 antes y slot activo 0 contador 6 después, versión 16 y `AMND`; la cantidad de bolsa se comparó descifrada porque la clave pasó de `C165F2D1` a `F4B266E0`. El primer intento `phase1-1-save-payload-persistence.log` terminó 11/13 por no completar el diálogo de guardar; se corrigió el guion, no el motor.

El primer `timeout 900s make check -j8 TESTS=test/save.c` se detuvo controladamente (código 2) antes de ejecutar casos: recompilaba también todos los tests de combate tras la integración Git. Log y objetos conservados. El segundo intento con `TEST_SRCS` mínimo se interrumpió controladamente por indicación del usuario (código 2) antes de ejecutar casos; log `phase1-1-test-save-directed-slim.log`. Makefile restaurado, objetos conservados. **`test/save.c` no tiene veredicto.** No se inició la suite completa ni Front anims.

## 1.1 — resultado definitivo del filtro `test/save.c` (2026-12-03)

Comando: `make check -j8 TESTS=test/save.c TEST_SRCS="test/save.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c"`, tras la asignación temporal documentada de `PW_VERSION`. Código de salida **0**; **8/8 PASS**, sin casos omitidos ni fallo informado. Makefile restaurado byte a byte; los objetos anteriores se aprovecharon. Log `phase1-1-test-save-resume.log` SHA-256 `3de5b4bc9e3ed557b35d1b1c1e13b8cd24f434397b4139b6cb7172c3af324a82`; ELF de pruebas SHA-256 `d2a5dfee43007fa74036ced479d437c5e10802c73f411dfdeb6096f2ad8a708d`. Advertencia heredada: `src/main_menu.c:1450`, función estática sin uso.

| Caso ejecutado (`test/save.c`) | Resultado |
|---|---|
| SaveBlock3 is backwards compatible | PASS |
| SaveBlock1 is backwards compatible | PASS |
| SaveBlock2 has the Adventura Mundi marker tail | PASS |
| PokemonStorage is backwards compatible | PASS |
| Original v14 saves are refused without migration | PASS |
| LoadGameSave ignores flash sectors with out-of-range ids | PASS |
| Ribbon titles set and clear on a boxed Pokemon across a flash reload | PASS |
| Save version refusal distinguishes intact older layouts from damaged slots | PASS |

El caso denominado «Original v14» construye datos de prueba en el layout actual con `saveVersion=14`; **no** es una fixture capturada de un ejecutable v14. La ROM jugable, ABI y demás suites aprobadas no se repitieron. Las anotaciones previas de «sin veredicto» son checkpoints históricos.
