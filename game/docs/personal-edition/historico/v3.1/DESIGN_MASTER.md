# AGENTS.md — Pokémon World Personal Edition v3.1

## 1. Objetivo general

Desarrollar una edición personalizada de Pokémon World para Game Boy Advance, utilizando el repositorio:

https://github.com/evilchinesefood/PKMN-World

La experiencia debe centrarse en la exploración multirregional, la convivencia con Pokémon, la dificultad dinámica, el entrenamiento indefinido, la personalización del jugador, la gestión de propiedades y la simulación de la vida de un entrenador Pokémon.

El jugador deberá poder continuar disfrutando del mundo indefinidamente después de completar las campañas principales.

## 2. Principios de desarrollo

- Priorizar la estabilidad y la compatibilidad con GBA.
- Conservar las tres campañas existentes.
- Mantener excluidos a Arceus, sus formas, eventos y mitología de la creación.
- Reutilizar funcionalidades existentes antes de crear otras nuevas.
- Consultar proyectos compatibles antes de implementar sistemas complejos.
- Revisar licencias, autorizaciones y créditos de todos los componentes incorporados.
- No fusionar repositorios completos indiscriminadamente.
- Adaptar módulos y commits concretos.
- No modificar los repositorios de referencia.
- Trabajar por fases, mediante cambios pequeños y reversibles.
- Compilar y ejecutar pruebas después de cada cambio relevante.
- No modificar innecesariamente el formato de guardado.
- No descargar ni distribuir ROM comerciales.
- No publicar cambios sin autorización del usuario.
- No declarar una funcionalidad terminada sin pruebas suficientes.
- No modificar decisiones de diseño aprobadas sin autorización del usuario.
- Documentar alternativas, ventajas, inconvenientes y costes técnicos.
- Centralizar las configuraciones y evitar valores duplicados.
- No implementar funcionalidades adicionales no aprobadas.
- Registrar las decisiones pendientes antes de implementar comportamientos ambiguos.

## 3. Proyectos de referencia

### Base principal

- https://github.com/evilchinesefood/PKMN-World

### Referencias técnicas

- https://github.com/rh-hideout/pokeemerald-expansion
- https://github.com/resetes12/pokeemerald
- https://github.com/eonlynx/pokecrossroads
- https://github.com/Pokabbie/pokeemerald-rogue
- https://github.com/fisham-org/pokeemerald-expansion-features
- https://github.com/xirosrh/wah-20-anniversary
- https://github.com/jps7878/pokemontrinity

### Referencias conceptuales

- Pokémon Crystal Clear: viviendas, economía, banco, personalización y libertad.
- Pokémon HeartGold y SoulSilver: acompañantes, interacciones y reacciones.
- Pokémon Rojo Fuego y Verde Hoja: Buscapelea.
- Pokémon Blanco y Negro: estaciones del año.
- PokeWilds: convivencia y Pokémon residentes en propiedades.

No asumir que el código o los recursos de estas referencias están autorizados para reutilización.

Antes de importar componentes, documentar repositorio, commit, licencia, permisos, dependencias, recursos gráficos, compatibilidad, modificaciones necesarias, impacto en memoria y pruebas.

Orden obligatorio de preferencia:

1. Activar funcionalidades existentes.
2. Configurar y ampliar funcionalidades existentes.
3. Importar componentes compatibles y autorizados.
4. Adaptar módulos de otros proyectos.
5. Crear nuevas implementaciones únicamente cuando las alternativas anteriores no sean suficientes.

## 4. Requisitos funcionales

1. Huevo inicial de Latios o Latias según el protagonista, con IV perfectos y EV máximos repartidos equitativamente.
2. Exclusión completa del contenido jugable y narrativo de Arceus.
3. Kanto, Johto y Hoenn completas.
4. Conservar exactamente el mismo equipo al cambiar de región.
5. Elegir cualquier Pokémon del equipo como acompañante.
6. Monturas terrestres, acuáticas y aéreas para todas las especies apropiadas.
7. Experiencia para todo el equipo.
8. Multiplicador de experiencia configurable.
9. Dificultad modificable durante la partida.
10. Escalado aleatorio de entrenadores.
11. Vivienda comprable, limitada a una propiedad residencial.
12. Bases secretas en cuevas y árboles.
13. Cama y PC en la vivienda.
14. Sprites personalizados del protagonista.
15. Pokédex completamente obtenible sin ayuda externa.
16. Postgame con entrenadores generados proceduralmente.
17. Revanchas ilimitadas mediante Buscapelea.
18. Traducción completa al español.
19. Arquitectura preparada para futuras regiones.
20. Habilidades de campo independientes de los movimientos de combate.
21. Escalado salvaje según etapa evolutiva.
22. Acariciar y alimentar a los Pokémon.
23. Reacciones del acompañante según amistad y entorno.
24. Hasta seis Pokémon viviendo libremente dentro de la propiedad.
25. Jardín propio y cultivo de bayas.
26. Banco y cuenta de ahorros con intereses diarios.
27. Entrenamiento de EV en instalaciones propias mediante tiempo.
28. Ciclo de día y noche.
29. Estaciones del año de siete días reales.
30. Clima dinámico con efectos ambientales, de combate, cultivo y comportamiento.
31. Torneos regionales diarios.
32. Campeonato mundial diario.
33. MT reutilizables.
34. Acceso remoto al PC mediante un objeto especial.
35. Personalización de ropa, pelo y accesorios.
36. Pokédex con hábitats y métodos de evolución.
37. Crianza Pokémon en la propiedad.

## 5. Huevo inicial y equipo global

### 5.1. Entrega del huevo

Entregar un huevo Pokémon al protagonista al comienzo de su primera aventura.

- Protagonista masculino: huevo de Latios.
- Protagonista femenino: huevo de Latias.

Conservar íntegramente el sistema de selección de iniciales originales de cada región.

El huevo será un regalo adicional y no sustituirá al inicial regional.

La entrega solo podrá producirse una vez por partida.

Garantizar que el jugador pueda recibir el huevo sin perder Pokémon ni quedar bloqueado por falta de espacio en el equipo.

### 5.2. Estadísticas y características

| Estadística | IV | EV |
|---|---:|---:|
| PS | 31 | 85 |
| Ataque | 31 | 85 |
| Defensa | 31 | 85 |
| Ataque especial | 31 | 85 |
| Defensa especial | 31 | 85 |
| Velocidad | 31 | 85 |

Total de EV: 510.

Características adicionales:

- Naturaleza neutra.
- Probabilidad shiny natural del motor, sin aumento ni bloqueo artificial.
- Amistad inicial equivalente al 75 % del máximo permitido.
- Habilidad natural de la especie.
- Nivel de eclosión y movimientos legales según el funcionamiento del motor.

Si el máximo de amistad es 255, establecer 191 puntos después de la eclosión.

No aumentar ni eliminar los límites generales de IV y EV.

Verificar que las rutinas de creación y eclosión conservan las estadísticas y características aprobadas.

La naturaleza neutra concreta queda pendiente de elección.

### 5.3. Principio de reparto equitativo

Cuando una funcionalidad requiera repartir automáticamente un presupuesto común de puntos entre varias estadísticas o categorías, y no exista una preferencia específica, distribuir los puntos equitativamente.

Si el presupuesto no es divisible exactamente:

- Minimizar las diferencias entre categorías.
- Respetar los límites individuales.
- Documentar la asignación del excedente.

No aplicar automáticamente este principio a equipos competitivos o estrategias que requieran especialización.

### 5.4. Eclosión

El huevo inicial eclosionará tras 100 pasos válidos del protagonista.

No confundir pasos individuales con ciclos internos de eclosión.

Conservar el contador después de guardar, cargar y cambiar de región.

Garantizar que ningún evento reduzca accidentalmente los pasos necesarios ni impida la eclosión.

Registrar correctamente al Pokémon en la Pokédex después de nacer.

Esta regla especial no se aplicará a los demás huevos.

### 5.5. Equipo global

Conservar todos los datos del equipo al viajar entre regiones:

- Especies y formas.
- Niveles y experiencia.
- Movimientos y PP.
- IV y EV.
- Naturaleza y habilidad.
- Amistad.
- Objetos equipados.
- Motes.
- Estado shiny.
- PS y problemas de estado.
- Huevos y progreso de eclosión.
- Demás propiedades individuales.

No duplicar ni eliminar Pokémon durante los viajes.

Mantener independientes las medallas, eventos y entrenadores derrotados de cada región.

Adaptar las introducciones regionales para funcionar con equipos previamente existentes, conservando la posibilidad de obtener los iniciales originales.

## 6. Acompañantes y convivencia

### 6.1. Pokémon acompañantes

Permitir elegir manualmente cualquier Pokémon del equipo como acompañante, excluyendo huevos.

Conservar la elección al guardar, cargar, viajar y cambiar de mapa, siempre que el Pokémon permanezca en el equipo.

Adaptar animaciones y desplazamientos a cada especie y forma.

Evitar problemas de colisión, bloqueo de eventos y duplicación de sprites.

### 6.2. Interacción

Permitir:

- Acariciar.
- Alimentar.
- Consultar el estado.
- Observar reacciones.

Reutilizar bayas y alimentos existentes cuando resulte compatible.

Las interacciones podrán influir sobre la amistad, respetando sus límites originales.

Evitar la obtención ilimitada de amistad mediante interacciones repetidas sin restricciones.

No introducir sistemas de hambre, sed, abandono o deterioro permanente de salud sin autorización.

### 6.3. Reacciones

Añadir reacciones dependientes de:

- Amistad.
- Especie.
- Lugar.
- Clima.
- Hora.
- Estado de salud.
- Entorno natural.
- Situaciones recientes relevantes.

Utilizar textos, animaciones, iconos o movimientos.

Evitar mensajes repetitivos o interrupciones excesivas.

Reutilizar sistemas existentes antes de implementar nuevas animaciones.

## 7. Monturas

Permitir elegir las monturas desde el menú principal o sus submenús.

Implementar monturas terrestres, acuáticas y aéreas para todas las especies físicamente apropiadas.

Garantizar que Latios y Latias puedan servir como monturas acuáticas y aéreas.

Utilizar sprites y animaciones apropiados para cada especie.

Categorías:

- Terrestres: desplazamiento terrestre.
- Acuáticas: Surf, Cascada y Buceo según compatibilidad.
- Aéreas: viaje rápido tradicional mediante Vuelo.

No permitir distintas velocidades entre especies de la misma categoría.

No permitir vuelo libre por el mapa.

Conservar únicamente el viaje rápido tradicional y su animación aérea.

Desactivar cualquier mecanismo existente que permita vuelo libre.

No permitir cambiar de montura fuera del menú principal o sus submenús.

No utilizar monturas incompatibles con el terreno, el mapa o los acontecimientos argumentales.

## 8. Habilidades de campo

Separar completamente las habilidades de campo de los cuatro movimientos de combate.

Reutilizar preferentemente el sistema existente de Pokémon World. Si resulta insuficiente, estudiar Flexible OW Field Moves y Modern Emerald.

Implementar o conservar:

- Corte.
- Vuelo.
- Surf.
- Fuerza.
- Destello.
- Golpe Roca.
- Cascada.
- Buceo.
- Excavar.
- Teletransporte.
- Dulce Aroma.
- Torbellino.
- Treparrocas.

Mantener una tabla centralizada de compatibilidad por especie y forma.

Excepciones expresamente aprobadas:

- Latios y Latias: Vuelo, Surf y Cascada.
- Diglett: Excavar.
- Abra: Teletransporte.

Requisitos de utilización:

- Habilidad desbloqueada.
- Medallas correspondientes según región.
- Pokémon compatible dentro del equipo.
- Pokémon no debilitado.
- Acción seleccionada manualmente.
- Contexto y mapa adecuados.

No exigir aprender el movimiento de combate.

No consumir PP.

No activar automáticamente habilidades mediante el acompañante.

Mostrar las habilidades de campo en una pestaña de la ficha del Pokémon, diferenciando compatibilidad y disponibilidad actual.

Añadir animaciones específicas de cada habilidad.

Permitir Teletransporte a la vivienda adquirida y destinos seguros desbloqueados, respetando las restricciones regionales y argumentales.

No utilizar habilidades de campo para saltarse acontecimientos obligatorios.

## 9. Experiencia y dificultad

Conservar el reparto de experiencia existente y los multiplicadores configurables.

Verificar su funcionamiento y persistencia.

Implementar dificultad modificable durante la partida y escalado activable o desactivable.

Utilizar la media aritmética de los niveles del equipo activo, excluyendo huevos e incluyendo Pokémon debilitados.

Si el equipo no contiene Pokémon válidos para calcular la media, utilizar una alternativa segura basada en las reglas originales del juego.

### 9.1. Entrenadores comunes

- Normal: niveles aleatorios entre el 85 % y el 110 % de la media del equipo.
- Difícil: niveles aleatorios entre el 95 % y el 120 % de la media del equipo.

Cada Pokémon enemigo recibirá un sorteo independiente y uniforme entre los niveles enteros válidos.

Calcular el límite inferior redondeando hacia arriba y el superior redondeando hacia abajo.

Respetar los límites 1–100.

Si el intervalo no contiene un entero válido, utilizar el nivel entero válido más próximo.

Generar los niveles una sola vez al comenzar cada combate.

No recalcular durante el combate.

Generar niveles nuevos en cada revancha.

No aplicar como mínimo obligatorio el nivel original de los entrenadores comunes.

Mantener las especies originales durante los combates argumentales, salvo cambios autorizados.

Adaptar sus movimientos al nivel generado.

Cuando el límite de nivel impida aumentar más la dificultad, utilizar inteligencia artificial, movimientos, objetos equipados y composición de equipos.

Las dificultades Fácil y Experto y los modificadores especiales de líderes, rivales y campeones deberán implementarse únicamente después de validar sus parámetros con el usuario.

## 10. Pokémon salvajes

### 10.1. Límites evolutivos

| Categoría | Nivel mínimo | Nivel máximo |
|---|---:|---:|
| Primera etapa de una familia evolutiva | 1 | 15 |
| Segunda etapa intermedia | 12 | 35 |
| Segunda etapa final | 12 | 75 |
| Tercera etapa final | 25 | 75 |
| Especies sin evoluciones | 1 | 75 |

Clasificar como evolución final aquella especie que no disponga de evoluciones permanentes posteriores dentro del plantel habilitado.

No considerar megaevoluciones ni transformaciones temporales como etapas adicionales.

Clasificar correctamente familias ramificadas, Pokémon bebés y formas alternativas.

Documentar excepciones necesarias.

### 10.2. Nivel de referencia

La referencia será la media del equipo redondeada al entero más cercano y ajustada al intervalo permitido por la especie encontrada.

Mantener esta referencia independiente de la dificultad de entrenadores.

### 10.3. Distribución de niveles

Utilizar una distribución simétrica de hasta veinte niveles de diferencia.

| Diferencia respecto a la referencia | Probabilidad por dirección |
|---|---:|
| Nivel exacto | 14 % total |
| ±1 | 7 % |
| ±2 | 6 % |
| ±3 | 4 % |
| ±4 | 3 % |
| ±5 | 3 % |
| ±6 | 2 % |
| ±7 | 2 % |
| ±8 | 2 % |
| ±9 | 2 % |
| ±10 | 2 % |
| ±11 | 1 % |
| ±12 | 1 % |
| ±13 | 1 % |
| ±14 | 1 % |
| ±15 | 1 % |
| ±16 | 1 % |
| ±17 | 1 % |
| ±18 | 1 % |
| ±19 | 1 % |
| ±20 | 1 % |

La distribución completa debe sumar exactamente el 100 % antes de aplicar restricciones evolutivas.

Eliminar los resultados fuera de los límites permitidos.

Redistribuir proporcionalmente el 86 % entre las alternativas válidas, manteniendo el 14 % en el nivel de referencia.

Si no existe ninguna alternativa válida, utilizar el nivel de referencia con probabilidad del 100 %.

Evitar errores de redondeo y sesgos en la generación aleatoria.

### 10.4. Hábitats

No modificar los porcentajes originales de aparición de especies ni sus hábitats como consecuencia del escalado de nivel.

Aplicar las reglas de forma coherente a encuentros visibles, hierba, cuevas, Surf, pesca y DexNav.

Mantener consistencia entre los Pokémon visibles y los datos utilizados al iniciar el combate.

Excluir de estas reglas:

- Encuentros legendarios únicos.
- Regalos.
- Huevos.
- Iniciales.
- Pokémon de entrenadores.
- Eventos especiales con niveles específicos.

## 11. Revanchas y Buscapelea

Permitir revanchas ilimitadas contra entrenadores derrotados mediante un dispositivo recargable con pasos.

Estudiar implementaciones compatibles del Buscapelea antes de crear un sistema nuevo.

Configuración aprobada:

- Recarga: 100 pasos válidos.
- Probabilidad de aceptación: 50 % independiente por entrenador elegible y activación.
- Alcance: todos los entrenadores elegibles visibles en pantalla.
- Ubicación: todos los lugares compatibles, incluyendo exteriores, interiores, cuevas y gimnasios.
- Consumir la carga incluso cuando ningún entrenador acepte.
- Número máximo de revanchas: ilimitado.

No incluir entrenadores que todavía no hayan sido derrotados.

Los entrenadores cuyos eventos sean incompatibles con la repetición deberán rechazarla.

No crear automáticamente versiones alternativas de dichos entrenadores en Battle Net.

Mostrar de forma clara qué entrenadores aceptan o rechazan la revancha.

Otorgar experiencia y recompensas económicas normales cuando corresponda.

No repetir entregas únicas, medallas, desbloqueos o acontecimientos argumentales.

Generar nuevamente los niveles de los Pokémon adversarios en cada combate.

Guardar persistentemente la carga del Buscapelea.

Queda pendiente definir su momento de obtención, persistencia de solicitudes aceptadas y aplicación específica a líderes, rivales y Alto Mando.

## 12. Vivienda y bases secretas

### 12.1. Vivienda comprable

Implementar inicialmente una vivienda piloto comprable.

El jugador solo podrá tener una vivienda residencial en propiedad simultáneamente.

Podrán existir ubicaciones alternativas en diferentes regiones, pero nunca varias viviendas en posesión del jugador al mismo tiempo.

La vivienda deberá disponer de:

- Casa convencional.
- Cama para recuperar completamente el equipo.
- PC conectado al almacenamiento global.
- Decoración.
- Entrada y salida con Pokémon acompañante.
- Destino de Teletransporte.
- Propiedad persistente.
- Jardín.
- Terreno exterior amplio.
- Espacio para seis Pokémon residentes.
- Instalaciones de entrenamiento.
- Instalaciones de crianza.

Validar primero una propiedad piloto y posteriormente estudiar ubicaciones alternativas en las demás regiones.

La existencia de una vivienda no impedirá disponer de una base secreta.

Los precios, localizaciones, dimensiones y sistema de mudanza requieren aprobación.

Si se permite la mudanza, garantizar la recuperación o traslado seguro de todos los Pokémon, objetos, decoraciones, huevos y demás pertenencias.

### 12.2. Bases secretas

Auditar y recuperar el sistema original de bases secretas.

Permitir establecer refugios en cuevas y árboles.

Permitir disponer de una vivienda convencional y una base secreta sin conflictos en el almacenamiento.

Verificar decoraciones, colisiones y persistencia tras viajes regionales.

Reutilizar los recursos originales cuando sea posible.

## 13. Pokémon residentes

Permitir asignar hasta seis Pokémon a la propiedad.

Los residentes podrán aparecer y desplazarse libremente por las zonas interiores y exteriores habilitadas.

Deberán conservar su identidad individual y todos sus datos.

Evitar duplicaciones entre:

- Equipo activo.
- Cajas del PC.
- Residentes.
- Instalaciones de entrenamiento.
- Instalaciones de crianza.

Utilizar un sistema centralizado de identificación y asignación.

Permitir recuperar y reasignar residentes mediante una interfaz segura.

Los Pokémon podrán interactuar con el entorno y mostrar comportamientos según especie, amistad, hora, clima y estación.

No permitir que un mismo Pokémon figure como disponible simultáneamente en varias ubicaciones incompatibles.

Respetar los límites de sprites, objetos de mapa y memoria.

No generar pérdida de Pokémon por vender, cambiar o modificar la propiedad.

Queda pendiente definir si los Pokémon asignados a entrenamiento o crianza consumen plazas de residentes.

## 14. Jardines y cultivo de bayas

Añadir un jardín y zonas de cultivo a la propiedad.

Permitir:

- Plantar bayas.
- Regarlas.
- Observar su crecimiento.
- Recolectarlas.
- Volver a plantarlas.

Reutilizar el sistema original de cultivo y crecimiento cuando sea compatible.

El estado de cada planta deberá conservarse al guardar, cargar y cambiar de región.

Integrar el cultivo con el reloj interno, las estaciones y el clima dinámico.

Permitir efectos climáticos sobre el riego, crecimiento y rendimiento de los cultivos.

Las fórmulas concretas de crecimiento y rendimiento requieren aprobación.

No introducir pérdidas permanentes de cultivos por ausencia prolongada del jugador sin autorización expresa.

## 15. Banco y economía

Implementar un sistema bancario compartido entre todas las regiones.

Permitir:

- Depositar dinero.
- Retirar dinero.
- Consultar el saldo.
- Gestionar los ahorros.
- Recibir intereses diarios.

Conservar el saldo después de viajar, guardar y cargar.

Mantener separados el dinero disponible del jugador y el dinero depositado.

Garantizar operaciones seguras, evitando desbordamientos, duplicaciones y saldos negativos.

Utilizar un registro persistente de los días cuyos intereses ya se han abonado.

Evitar abonos duplicados por cargar partidas o modificar el reloj hacia atrás.

Definir límites compatibles con la capacidad de almacenamiento y representación monetaria.

Quedan pendientes:

- Tipo de interés diario.
- Interés simple o compuesto.
- Saldo máximo remunerado.
- Redondeo monetario.
- Abono de intereses durante periodos sin jugar.
- Momento de abono diario.

No implementar préstamos, comisiones o deducciones automáticas sin autorización.

Permitir integrar el banco con la adquisición de propiedades y otros sistemas económicos.

## 16. Entrenamiento de EV en la propiedad

Implementar instalaciones propias de entrenamiento de EV mediante tiempo de entrenamiento.

Permitir seleccionar:

- Pokémon.
- Estadística que se desea entrenar.
- Objetivo de EV, cuando resulte compatible.

Mostrar:

- EV actuales.
- EV disponibles.
- Límite individual.
- Límite total.
- Resultado previsto.
- Tiempo de entrenamiento transcurrido.
- Tiempo restante estimado.

Respetar los límites individuales y totales de EV del motor.

Interrumpir la acumulación cuando se alcance el objetivo o un límite.

Permitir reducir EV tanto mediante bayas como mediante las instalaciones propias.

Si se incorpora un modo automático de entrenamiento equilibrado, aplicar el principio de reparto equitativo.

No modificar los IV mediante estas instalaciones salvo autorización expresa.

Impedir que un Pokémon asignado al entrenamiento pueda utilizarse simultáneamente en sistemas incompatibles.

Quedan pendientes:

- Ritmo de ganancia de EV.
- Número de entrenamientos simultáneos.
- Coste del entrenamiento.
- Coste y ritmo de reducción de EV.
- Progreso mientras el juego está cerrado.
- Posibilidad de cancelar o recoger al Pokémon antes de finalizar.

## 17. Crianza Pokémon en la propiedad

Permitir criar Pokémon dentro de las instalaciones de la propiedad.

Reutilizar las reglas de crianza existentes:

- Compatibilidad entre especies.
- Grupos huevo.
- Herencia de IV.
- Naturaleza.
- Movimientos huevo.
- Producción y eclosión de huevos.

Permitir seleccionar y retirar los Pokémon destinados a la crianza.

Conservar su identidad y sus datos originales.

No duplicar Pokémon entre instalaciones, equipo y PC.

Los huevos producidos mediante crianza utilizarán sus reglas normales de eclosión.

La eclosión especial de 100 pasos se aplicará exclusivamente al huevo inicial de Latios o Latias.

No eliminar las restricciones naturales de crianza de Pokémon legendarios.

## 18. Reloj, día, noche, estaciones y clima

### 18.1. Servicio temporal centralizado

Utilizar un sistema común de gestión del tiempo para:

- Banco.
- Entrenamiento.
- Crianza.
- Cultivos.
- Día y noche.
- Estaciones.
- Clima.
- Torneos.
- Campeonato mundial.

Utilizar el reloj en tiempo real cuando esté disponible.

Conservar los registros temporales necesarios en el guardado.

Prevenir recompensas duplicadas por reinicios, retrocesos del reloj o cambios de fecha.

Proporcionar un comportamiento seguro cuando el dispositivo o emulador no disponga de reloj en tiempo real.

No introducir bloqueos permanentes por errores del reloj.

Documentar el tratamiento de avances temporales prolongados y cambios de fecha.

### 18.2. Ciclo diario

Implementar o conservar un ciclo de día y noche.

Actualizar iluminación, paletas, eventos dependientes de la hora, cultivos y reacciones de acompañantes.

Mantener las restricciones argumentales originales.

### 18.3. Estaciones

Incorporar:

- Primavera.
- Verano.
- Otoño.
- Invierno.

Cada estación durará siete días reales.

El ciclo completo durará 28 días reales.

Conservar la coherencia climática de cada región.

Permitir variaciones ambientales y visuales según estación.

Integrar las estaciones con los cultivos, clima y comportamiento Pokémon.

No alterar automáticamente porcentajes de aparición de especies, métodos evolutivos ni accesos argumentales.

La fecha de referencia del ciclo estacional y sus efectos concretos quedan pendientes.

### 18.4. Clima dinámico

Implementar cambios ambientales según región, mapa, estación y condiciones temporales.

El clima deberá afectar a:

- Apariencia visual del entorno.
- Combates.
- Cultivos.
- Comportamiento Pokémon.

Utilizar los efectos climáticos compatibles con el motor.

Respetar zonas interiores y condiciones obligatorias de acontecimientos argumentales.

No interrumpir scripts ni provocar cambios ambientales durante transiciones incompatibles.

Utilizar las mecánicas de combate climático existentes cuando sea posible.

No modificar automáticamente las especies disponibles ni sus probabilidades de aparición.

## 19. Personalización del protagonista

Ampliar el sistema existente de personalización.

Permitir:

- Seleccionar sprites completos.
- Cambiar colores.
- Cambiar ropa.
- Cambiar pelo.
- Incorporar accesorios.
- Importar sprites personalizados durante el desarrollo.

Mantener las animaciones de caminar, correr, bicicleta, monturas, Surf, Vuelo, combate y habilidades de campo.

Conservar persistentemente la apariencia elegida.

Estudiar un sistema modular de ropa, pelo y accesorios.

Si los límites gráficos de GBA impiden combinar capas dinámicamente, utilizar combinaciones precompiladas u otra alternativa equivalente, previa validación.

No sacrificar estabilidad ni compatibilidad para aumentar combinaciones.

## 20. Pokédex y colección

Garantizar que todas las especies requeridas por la Pokédex sean obtenibles en solitario.

Completar encuentros y objetos evolutivos ausentes.

Evitar dependencias de intercambios externos o servicios online.

Permitir recuperar encuentros legendarios fallidos mediante condiciones documentadas.

Mantener excluidos a Arceus y sus formas.

Añadir a la Pokédex información sobre:

- Hábitats.
- Regiones.
- Rutas y ubicaciones.
- Métodos de captura.
- Métodos evolutivos.
- Objetos necesarios para evolucionar.
- Condiciones de evolución.
- Compatibilidad con habilidades de campo.
- Compatibilidad con monturas.

Priorizar la generación de información a partir de los datos reales del juego.

Evitar mantener manualmente información duplicada.

Distinguir entre especies implementadas, obtenibles y requeridas para completar la Pokédex.

## 21. MT reutilizables y PC remoto

### 21.1. MT reutilizables

Conservar o implementar máquinas técnicas reutilizables.

Una vez obtenidas, podrán enseñar su movimiento indefinidamente sin desaparecer del inventario.

Mantener las restricciones de compatibilidad por especie.

No permitir duplicar objetos, vender repetidamente la misma MT ni enseñar movimientos incompatibles.

### 21.2. PC remoto

Permitir acceder al almacenamiento global desde el menú tras desbloquear un objeto especial.

El acceso remoto permitirá depositar, retirar y organizar Pokémon.

Mantener las restricciones de seguridad del sistema original de almacenamiento.

No permitir acceso durante combates, escenas argumentales o transiciones de mapas.

Impedir que el jugador se quede sin Pokémon utilizables cuando el contexto requiera disponer de ellos.

No permitir duplicar Pokémon, huevos, objetos ni residentes.

No permitir que el acceso remoto evite restricciones argumentales o desafíos especiales.

La recuperación de Pokémon asignados a propiedades, entrenamiento o crianza deberá utilizar mecanismos seguros de liberación de su asignación.

El nombre del objeto, momento de obtención y zonas especiales de restricción quedan pendientes.

## 22. Postgame procedural

Ampliar Battle Net para generar entrenadores aleatorios con:

- Equipos coherentes.
- Movimientos legales.
- Objetos apropiados.
- Estrategias variadas.
- Niveles dependientes de la dificultad.
- Composiciones apropiadas al desafío.

Permitir combatir indefinidamente y obtener experiencia hasta el nivel máximo de 100.

Conservar desafíos adicionales para equipos que hayan alcanzado el nivel máximo.

Los entrenadores procedurales no podrán utilizar especies excluidas ni equipos imposibles.

Evitar combinaciones arbitrarias sin coherencia estratégica.

Utilizar semillas reproducibles para pruebas y depuración.

No limitar diariamente los combates ordinarios de Battle Net.

## 23. Torneos regionales y campeonato mundial

### 23.1. Torneos regionales

Implementar una edición diaria de los torneos regionales de Kanto, Johto y Hoenn.

Reutilizar instalaciones, entrenadores y escenarios existentes cuando sea posible.

Permitir enfrentarse a participantes con equipos variados.

Aplicar la dificultad correspondiente.

Ofrecer recompensas y experiencia sin duplicar recompensas argumentales únicas.

Registrar las participaciones y recompensas mediante el sistema temporal centralizado.

### 23.2. Campeonato mundial

Conservar y ampliar el campeonato mundial existente, si está disponible.

Organizar una edición diaria.

Permitir participar nuevamente en días posteriores.

Generar variaciones en participantes, equipos o estrategias.

Mantener desafíos adecuados para jugadores con Pokémon de nivel 100.

Establecer criterios claros de clasificación y acceso.

Quedan pendientes los formatos, participantes, horarios de renovación, restricciones, recompensas y posibilidades de repetir un torneo perdido durante el mismo día.

Los límites diarios de competiciones no se aplicarán a las revanchas ordinarias ni a Battle Net.

## 24. Exclusión de Arceus

Mantener excluido todo el contenido jugable y narrativo de Arceus.

Auditar:

- Pokédex.
- Especies y formas.
- Encuentros salvajes.
- Equipos de entrenadores.
- Regalos.
- Huevos.
- Crianza.
- Generadores procedurales.
- Torneos.
- Objetos relacionados.
- Eventos.
- Diálogos.
- Textos de historia.
- Referencias a su papel como creador.

No eliminar constantes o recursos internos necesarios para la compilación si basta con impedir su acceso desde el juego.

Garantizar que Arceus no pueda obtenerse mediante las mecánicas normales.

Repetir la auditoría después de incorporar código externo, traducciones o nuevas regiones.

## 25. Traducción y futuras regiones

### 25.1. Traducción

Estudiar Pokeemerald Base Hispana y otras traducciones autorizadas.

Reutilizar recursos compatibles para reducir el trabajo.

Traducir al español todos los diálogos, menús, mapas, objetos, habilidades, movimientos, textos de combate, Pokédex y nuevas funcionalidades.

Revisar caracteres especiales, anchos de texto, saltos de línea y límites de interfaz.

No incorporar textos traducidos que reintroduzcan contenido excluido de Arceus.

### 25.2. Futuras regiones

Centralizar las configuraciones regionales para futuras expansiones.

Cada región deberá definir independientemente:

- Mapas.
- Medallas.
- Gimnasios.
- Campañas.
- Entrenadores.
- Hábitats.
- Climatología.
- Ubicaciones residenciales.
- Torneos.
- Destinos de viaje.
- Restricciones de habilidades de campo.

Compartir los sistemas globales de equipo, almacenamiento, Pokédex, economía, propiedad, tiempo y personalización.

No incorporar regiones nuevas hasta comprobar la capacidad real de ROM y memoria.

No ampliar artificialmente la ROM por encima de los límites estándar de GBA.

## 26. Organización de la documentación

Mantener AGENTS.md como documento maestro.

Crear los documentos técnicos correspondientes dentro de docs/personal-edition/:

- REQUIREMENTS.md
- ROADMAP.md
- AUDIT.md
- INTEGRATIONS.md
- STARTER_EGG.md
- DIFFICULTY.md
- WILD_ENCOUNTERS.md
- FOLLOWERS.md
- FIELD_MOVES.md
- MOUNTS.md
- REMATCHES.md
- HOUSING.md
- RESIDENT_POKEMON.md
- GARDENING.md
- BANKING.md
- EV_TRAINING.md
- BREEDING.md
- TIME_SYSTEM.md
- WEATHER_AND_SEASONS.md
- CUSTOMIZATION.md
- POKEDEX.md
- REMOTE_PC.md
- POSTGAME.md
- TOURNAMENTS.md
- REGIONS.md
- TRANSLATION.md
- TEST_PLAN.md
- CHANGELOG.md
- DECISIONS.md

Los documentos complementarios no podrán contradecir los requisitos aprobados en AGENTS.md.

Registrar en DECISIONS.md las decisiones pendientes, alternativas y resoluciones aprobadas.

## 27. Validación

Realizar pruebas automatizadas y manuales.

Comprobar:

- Compilación y regresiones argumentales.
- Integridad de partidas guardadas.
- Entrega única del huevo inicial.
- Eclosión tras 100 pasos.
- IV, EV, naturaleza, amistad y probabilidad shiny iniciales.
- Viajes entre regiones sin pérdida de datos.
- Distribuciones de niveles y límites evolutivos.
- Movimientos legales.
- Habilidades de campo y restricciones de medallas.
- Monturas y animaciones.
- Interacciones y amistad.
- Revanchas.
- Recarga del Buscapelea.
- Probabilidad independiente de aceptación del 50 %.
- Consumo de carga sin respuestas.
- Límite de una vivienda.
- Límite de seis residentes.
- Jardines y cultivos.
- Banco e intereses diarios.
- Entrenamiento temporal y reducción de EV.
- Crianza.
- Ciclos temporales.
- Estaciones de siete días.
- Clima dinámico.
- Pokédex.
- MT reutilizables.
- Desbloqueo del PC remoto.
- Torneos regionales diarios.
- Campeonato mundial diario.
- Generadores procedurales.
- Ausencia de contenido de Arceus.
- Traducción.
- Memoria ROM, EWRAM e IWRAM.
- Capacidad de almacenamiento de partidas.

Ejecutar pruebas estadísticas reproducibles con semillas conocidas y suficientes simulaciones.

Verificar que las distribuciones probabilísticas suman el 100 % y no generan niveles fuera de los límites.

Probar cambios de hora, día, estación y posibles retrocesos o avances prolongados del reloj.

Comprobar que los intereses, recompensas y entrenamientos temporales no se contabilizan dos veces.

Verificar que no se producen duplicaciones de dinero, Pokémon, huevos, objetos o propiedades.

No utilizar archivos guardados del usuario en pruebas destructivas.

## 28. Entregables de cada fase

- Funcionalidad implementada.
- Archivos modificados.
- Código externo reutilizado y atribuciones.
- Cambios realizados en el motor.
- Resultados reales de compilación.
- Resultados de pruebas.
- Impacto en ROM y memoria.
- Compatibilidad de guardado.
- Problemas pendientes.
- Decisiones de diseño pendientes.
- Instrucciones de prueba manual.
- ROM experimental identificada por versión y commit.

No comenzar la siguiente fase hasta que la anterior haya sido revisada y aprobada.