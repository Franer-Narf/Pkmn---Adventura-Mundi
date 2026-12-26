# Fase 7 — cierre dirigido de servicios domésticos

7.9 consolida la parcela, sus servicios, el banco y la crianza en una misma partida. La referencia jugable es `ae3b447b` (`adventura-7.8-stable`). La comparación acumulada parte de `9aeedc99` (`adventura-6.9-stable`). El cierre incorpora pruebas y documentación y reutiliza la ROM, el ELF y el mapa de enlace de 7.8 byte por byte.

## Subtareas y trazabilidad

| Subtarea | Requisito acreditado en su alcance |
|---|---|
| 7.1 | D-04. Parcela de 20 × 16 y conexión desde la puerta norte del chalet, con pozo ornamental y 28 posiciones de cultivo. [Cierre de 7.1](PHASE7_1.md) |
| 7.2 | RF-24 y V32-06. Hasta seis Pokémon no huevo del equipo activo, incluidas especies grandes, y restauración del acompañante al regresar al chalet. [Cierre de 7.2](PHASE7_2.md) |
| 7.3 | RF-24 y V32-06. Interacción por individuo y oportunidad de regalo compartida a los 128 pasos según las reglas del acompañante. [Cierre de 7.3](PHASE7_3.md) |
| 7.4 | RF-25 y D-06. Los cuatro bancales mantienen 28 registros independientes y accesibles. Se conservan las fórmulas originales y las bayas maduras esperan a la cosecha. [Cierre de 7.4](PHASE7_4.md) |
| 7.5 | RF-27, V32-07 y D-08. Consola inmediata de IV/EV, topes legales y reparto opcional de 85 EV por estadística. [Cierre de 7.5](PHASE7_5.md) |
| 7.6 | RF-26, V32-09 y D-07. Interés compuesto del 2 % por cada día de 30 minutos jugados, con redondeo hacia abajo y límite de saldo. [Cierre de 7.6](PHASE7_6.md) |
| 7.7 | RF-26, V32-09, V32-P04 y V32-P05. Ahorro del 25 % de la recompensa ordinaria y servicio bancario de abono completo o pendiente para premios de 10 y 20 millones ₽. [Cierre de 7.7](PHASE7_7.md) |
| 7.8 | RF-37 y V32-08. Guarderías originales, crianza por pasos y eclosión especial del inicial de Latios o Latias. [Cierre de 7.8](PHASE7_8.md) |
| 7.9 | Coexistencia, migración de partidas propias y recuperación conjunta. [Regresión integrada](#regresión-integrada-en-mgba) |

RF-26 mantiene pendiente la integración del servicio de premios en los campeonatos. La Fase 8 deberá llevar el derecho persistente al premio y registrar su entrega una vez, en la misma operación que el abono íntegro. El pozo conserva su función ornamental. Las campañas completas, suites generales y máximos dinámicos globales quedan fuera de esta regresión dirigida.

## Regresión integrada en mGBA

| Caso | Aserciones nuevas | Resultado acreditado |
|---|---:|---|
| `upgrade77` | 3/3 | Continuar y guardar una partida propia de 7.7 con los 28 cultivos, la cuenta con ahorro desactivado y la migración vigente del huevo. |
| `arrival` | 6/6 | Continuar la generación 16 de 6.9 con ambas propiedades y base decorada. La cuenta conserva 799.999.998 ₽ al inicializar intereses. Se representa el escritorio ya instalado y se llega por el ferri y la puerta principal. |
| `nursery` | 9/9 | Depósitos reales en las tres regiones. Dos progenitores compartidos por Hoenn y Johto y uno distinto en Ruta 5. Pasos válidos generan un huevo pendiente, que persiste al continuar. |
| `growth` | 36/36 | 28 plantaciones reales, brotes, maduración, cosecha con abono exacto en la mochila y nueva plantación. Las 28 plantas maduras persisten. |
| `residents` | 6/6 | Seis miembros del equipo activo junto a las 28 plantas. Reaccionan Mewtwo y Chikorita por sus propios objetos y se reanuda el paseo. |
| `console` | 5/5 | Edición real de IV y EV de PS en la consola del dormitorio. Conserva los demás datos del individuo y persiste al volver al chalet. |
| `reward` | 13/13 | Abono del 2 % al cruzar el día. Una victoria ordinaria real de 80 ₽ abona 60 ₽ a la cartera y 20 ₽ al banco, con mensajes y sin segundo abono. |
| `travel` | 19/19 | Pase del Hub y puertas reales a Johto, Kanto y Hoenn. Se conservan los cultivos, banco, último interés, registros individuales y ambos bancos de guardería. El viaje admite el incremento ordinario de amistad por caminar. |
| `collect` | 26/26 | El equipo lleno conserva el huevo pendiente. Depósito del sexto miembro mediante el PC, entrega única del mismo huevo, interés de otro día, cambio de preferencia y retirada de 1 ₽. |
| `recovery` | 6/6 | Continuar selecciona la generación anterior al dañar un sector del slot reciente, con posición, saldos, registros e identidades concordantes. |
| `hatch` | 14/14 | El Pidgey de la cadena sigue en su huevo tras 100 pasos reales y eclosiona por el ciclo original, con IV y movimientos heredados. |
| Total | **143/143** | Once casos ejecutados sobre la ROM final de 7.8. |

Desde `arrival` hasta `collect`, cada caso continúa la partida de la etapa anterior. Se colocan las copias de prueba en puntos de aproximación para comenzar algunos tramos. La visita a la base decorada usa su mapa desde una posición instrumental. El acceso original por terreno y el guardado dentro de la base se acreditan con 6.8. Tras verificar el saldo real inicial, se prepara un saldo de 1.000 ₽ que permite probar intereses lejos del tope. Se preparan un equipo de prueba, semillas, desbloqueos de viaje y el tiempo acumulado próximo a los límites. Las compras históricas de 6.9, el ferri, la puerta principal, la plantación y la recolección, las interacciones, la consola, el combate, el menú del banco, los mostradores, las puertas del Hub y Guardar/Continuar se ejercitan por sus interfaces de juego. El caso de eclosión prepara el último ciclo ordinario después de acreditar los 100 pasos sin eclosión.

Se repitieron la sonda ABI **82/82**, la comprobación de constantes **26/26**, la exclusión de Arceus **18/18** y los verificadores estáticos de isla, chalet, parcela y compatibilidad gráfica BG de cultivos. La parcela conserva 118 casillas conectadas, 28 posiciones de cultivo alcanzables suponiendo que todas estén ocupadas y 24 casillas despejadas en la pradera.

### Evidencias reutilizadas

- Se conservan las **178/178** aserciones de bases secretas de 6.8 para acceso, traslado, decoración y sus efectos persistentes. Se conserva la validación de 6.9 para compras, ferri y servicios residenciales. [Fase 6](PHASE6_CLOSE.md)
- Se conservan **97/97** de la representación de 7.2 y **180/180** de las interacciones de 7.3, incluidos individuos repetidos, regalos, clima y casos gráficos exigentes. [Representación](PHASE7_2.md) · [Interacciones](PHASE7_3.md)
- Se conservan **192/192** de cultivo en 7.4 y **50/50** de la repetición sin RTC, **129/129** de 7.5 para edición de IV/EV y **288/288** de 7.6 para intereses. [Cultivos](PHASE7_4.md) · [Consola](PHASE7_5.md) · [Intereses](PHASE7_6.md)
- Se conservan **306/306** de mGBA y **11/11** de C para 7.7, incluidas exclusiones, topes y contrato de premios. La entrega de un premio por un campeonato real queda pendiente. [Ahorro y premios](PHASE7_7.md)
- En 7.8 se conservan **119/119** en la misma ROM de este cierre. Los casos de Latios y Latias acreditan **12/12** cada uno, incluida la ausencia de eclosión en el paso 99 y la eclosión en el 100. Se conservan la pausa en caja, la migración de huevos previos y la recuperación de 64 pasos pendientes. La prueba C de guardería sigue en **13/13**. [Huevo inicial y guarderías](PHASE7_8.md)

Los recuentos anteriores corresponden a sus ejecuciones originales y pueden compartir cobertura. La suite heredada `test/regional_travel.c` conserva su resultado **6/29**. Su preparación omite el desbloqueo internacional y parte de sus casos espera reconstruir los antiguos equipos regionales. El criterio vigente es el equipo global, probado mediante el Pase del Hub, las puertas y la comparación de sus registros tras cada viaje.

## Guardado y recuperación

Ambos slots del recorrido tienen **14/14 sectores válidos**, v16/AMND y checksum regional correcto. La generación 23 guarda 5.061 ₽ en cartera, 12.367 ₽ en banco, registro de último interés 129 y ahorro activo. La generación 24 guarda 5.062 ₽, 12.613 ₽, registro 130 y ahorro desactivado, con Chikorita en el PC y el huevo de Pidgey entregado al equipo. El registro del día se codifica como día procesado más uno.

Al invalidar el sector bancario más reciente en una copia, el inspector verifica que los cuatro bloques recuperados son idénticos a los de la generación 23. Continuar confirma simultáneamente las dos propiedades, ubicación ante el PC, efectivo, saldo, fecha del abono, preferencia, base y decoraciones, seis miembros del equipo, cajas, 28 cultivos y tres depósitos con el huevo todavía pendiente. La generación reciente añade una sola copia de Chikorita a la caja y retira el derecho al huevo al entregar ese mismo individuo. La anterior restaura el estado previo de ambos.

| Ubicación | Uso vigente y reserva |
|---|---|
| SaveBlock1 0x1E84–0x1E9B | 24 B de los IDs nativos 125–127 para el huerto. Los IDs 0, 57, 101, 104 y 122 se mantienen fuera de reasignaciones sin auditoría. |
| SaveBlock1 0x38A0–0x3967 | 200 B para otros 25 cultivos privados. Los registros regionales conservan sus posiciones. |
| SaveBlock1 0x3968–0x3973 | 4 B de marcador `GRD4` y 8 B libres (0x396C–0x3973). La reserva separada de Record Mixing Gift conserva sus 16 B. |
| SaveBlock1 0x3434 | Guardería compartida, 288 B. Banderas 0xDD8 y 0xDD9 de isla y chalet conservadas en la tabla de banderas. |
| SaveBlock2 0x92 | Bit 3 de migración del huevo inicial. Bits 0–2 regionales y bits 4–7 libres. |
| SaveBlock2 0xF30 | 4 B de cuenta. Bits 0–29 de saldo, bit 30 de ahorro desactivado y bit 31 de cuenta abierta. |
| SaveBlock2 0xF34–0xF7F | 8 B para el último día procesado más uno, seguidos de 68 B libres (0xF3C–0xF7F). |
| SaveBlock3 0x3E8 | 140 B de la guardería de la Ruta 5. Se conserva la reserva ocupada por `teams[3]` de 156 B. |
| BoxPokemon 0x13 bit 3 | Marca del huevo inicial, anteriormente Block Box RS. Su campo de amistad funciona como contador mientras sea un huevo marcado. |

La migración limpia los registros privados ante ausencia de `GRD4`, inicia el día vigente al migrar una cuenta anterior a 7.6 y conserva el saldo y la preferencia compatibles de 7.7. El huevo inicial se marca una vez si se identifica un único ejemplar histórico. Para regresar a una ROM previa a 7.6 se requiere una copia anterior por la longitud del checksum de SaveBlock2. En 7.6 una cuenta con el bit 30 activo se interpreta como inválida. Puede conservarse una copia propia anterior o reactivarse el ahorro y guardar dos veces en 7.7 o posterior antes de regresar. Versiones anteriores a 7.4 pueden ignorar parte del huerto y procesar su cola de tres registros como regional. Versiones anteriores a 7.8 leen el contador del huevo inicial pendiente como ciclos. [Compatibilidad del guardado](SAVE_COMPATIBILITY.md)

## Recursos y artefactos

| Recurso medido en Debian | 6.9 | 7.9 | Variación |
|---|---:|---:|---:|
| ROM enlazada | 23.171.060 B | 23.184.448 B | +13.388 B |
| EWRAM | 239.484 B | 239.492 B | +8 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |
| SaveBlock2 | 3.892 B | 3.900 B | +8 B en 7.6 |
| Margen de SaveBlock2 | 76 B | 68 B | −8 B |
| SaveBlock1 / SaveBlock3 / cajas | 14.752 / 1.408 / 34.144 B | 14.752 / 1.408 / 34.144 B | 0 B |
| Flash | 131.072 B | 131.072 B | 0 B |

La fase usa los gráficos de campo del acompañante y dibuja el huerto en 40 tiles BG (1.280 B) y una paleta BG local (32 B). No emplea sprites para las plantas. Con seis Pokémon grandes y 28 plantas, la medición heredada con interacción y lluvia diurna registró 11.568 B de heap, 43 sprites, 22 entradas OAM, 458 tiles OBJ, nueve paletas OBJ y siete tareas. En el menú se observaron 12.532 B, 50 sprites y 870 tiles OBJ en ese escenario. En el combate ordinario nuevo se observaron 97.876 B de heap y 13 sprites. Son medidas por escenario. [Presupuesto del huerto](PHASE7_4.md#gráficos-y-recursos)

| Artefacto | SHA-256 |
|---|---|
| ROM | `e3c960a2ca9847dd59af90bf91254739ba116be1db1a0e1026ecf9d0b2ec612b` |
| ELF | `8f02d26f21451643d10c36c819f74fd43fffd9fc0b0ed99fae9534053120ae18` |
| Mapa de enlace | `340f13bf6018c4a05e4de9ace4f894ff3347ace64ec2bc45ca1eb0c586d3dd10` |

## Reproducción

Desde `game/`, con el entorno nativo de mGBA habilitado, usar las copias de flash de 131.072 B del caso residencial de 6.9 (SHA-256 `d4c178f466f03678e55f778b1e7a3730efd6abb5d22c6590d695ce34d6b97bbf`) y del caso de ahorro de 7.7 (SHA-256 `7ec89853687741abb47a89380fdc4ab4a65675f913baf03ddd40413bc2512f19`). El bundle inmutable de 7.8 contiene la ROM, ELF y símbolos. El runner conserva los resultados y capturas en el directorio de trabajo elegido.

```sh
bash test/overworld/Phase7Regression.sh /ruta/bundle-7.8 /ruta/own-6.9.sav /ruta/own-7.7.sav .cache/phase7-9
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/VerifyPrivateGarden.py
python3 test/overworld/VerifyPrivateGardenCrops.py bg
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
```

Las capturas originales de mGBA están en `/workspace/shared/Adventura-7.9/`. Los artefactos de compilación, copias de prueba y logs se conservan localmente.
