# Pokémon Adventura Mundi — Especificación maestra v3.3 — máxima reutilización

## 1. Objetivo general

Desarrollar una edición personalizada de Pokémon World para Game Boy Advance, utilizando https://github.com/evilchinesefood/PKMN-World. Base auditada: `2c690f10db1f39f1ca325109abee2d01911f8c59` (v1.8-227-g2c690f10).

Conservar las tres campañas, con origen único en Hoenn, equipo global, exploración, convivencia, dificultad dinámica, colección y postgame indefinido. Priorizar reutilización y simplificación: seis apariencias, bicicleta universal, habilidades de campo, isla y chalet, banco, clima diario, Battle Net y competiciones. Esta revisión sustituye exclusivamente las reglas v3.2 modificadas por aprobación expresa; conserva las demás, incluidas las decisiones v3.1 aún vigentes. Limitar alcance a las tres regiones y al plantel existente; no exigir migrar partidas originales de Pokémon World. No equivale a autorización de implementación ni certificación de pruebas.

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
- No modificar innecesariamente el formato de guardado. No exigir compatibilidad ni migración de partidas originales de Pokémon World; Adventura Mundi comienza con partida nueva. Mantener compatibilidad entre versiones propias cuando sea técnicamente viable, documentar cambios y proteger partidas. Auditar el espacio de equipos regionales obsoletos antes de reutilizarlo; no considerar márgenes de estructuras distintos como memoria fungible.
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
- Pokémon Platino: villa, mobiliario con posiciones predefinidas.
- Pokémon Blanco y Negro: referencia histórica de paletas; estaciones descartadas para v3.3.
- PokeWilds: referencia conceptual de convivencia; no implementar almacenamiento independiente de residentes.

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
3. Kanto, Johto y Hoenn completas; inicio único en Hoenn, acceso internacional tras Liga y ≥50 % de Pokédex regional capturada.
4. Conservar exactamente el mismo equipo al cambiar de región.
5. Elegir cualquier Pokémon del equipo como acompañante.
6. Eliminar monturas independientes y vuelo libre; bicicleta universal y desplazamiento tradicional por habilidades de campo.
7. Experiencia para todo el equipo.
8. Multiplicador de experiencia configurable.
9. Dificultad única, sin selector ni desactivación del escalado de entrenadores.
10. Escalado de entrenadores del 85–115 % del mayor nivel del equipo activo, sin huevos e incluyendo debilitados; sorteos independientes.
11. Isla privada por 50.000.000 ₽ y chalet completamente amueblado por otros 50.000.000 ₽, ambos con cargo al banco.
12. Bases secretas en cuevas y árboles.
13. Cama y PC en la vivienda.
14. Seis apariencias completas de protagonistas (tres masculinas y tres femeninas).
15. Pokédex completamente obtenible sin ayuda externa.
16. Battle Net indefinido con adversarios conocidos y nuevos mediante nombres, clases, sprites y equipos completos predefinidos existentes.
17. Revanchas ilimitadas de todos los entrenadores derrotados mediante Buscapelea; variantes progresivas existentes u original.
18. Traducción completa al español.
19. Limitar alcance a las tres regiones y plantel existente; configuraciones compartidas sin infraestructura para expansiones.
20. Todas las habilidades de campo compatibles por aprendizaje, independientes de los movimientos de combate; medallas cuando corresponda.
21. Escalado salvaje según etapa evolutiva.
22. Acariciar y alimentar mediante interacciones básicas reutilizadas.
23. Reacciones básicas y genéricas del acompañante.
24. Hasta seis Pokémon del equipo activo representados en la parcela; sin residentes independientes.
25. Jardín propio y cultivo de bayas.
26. Banco exclusivamente virtual desde PC, global, con ahorro automático tras apertura, interés compuesto diario del 2 % y saldo máximo objetivo de 999.999.999 ₽.
27. Editor gratuito e ilimitado de IV y EV desde la consola doméstica para Pokémon del equipo.
28. Ciclo de día y noche.
29. Estaciones eliminadas; valorar cambios de paletas solo al final.
30. Clima aleatorio de día/noche en mapas sin clima fijo, con efectos ambientales y de combate.
31. Torneos regionales diarios de ocho participantes; cuadro ligero con nombres y resultados aleatorios entre NPC; premio de 10.000.000 ₽ al campeón.
32. Campeonato mundial diario de 32 participantes tras las tres Ligas; cuadro ligero; premio de 20.000.000 ₽ al campeón.
33. MT reutilizables.
34. Acceso remoto al PC desde menú principal tras Liga de Hoenn, sin objeto especial.
35. Personalización reducida a las seis apariencias del RF-14; sin ropa, pelo, colores ni accesorios modulares.
36. Conservar Pokédex existente, con localización, evolución y descripción como información esencial; no añadir páginas.
37. Crianza básica en guarderías tradicionales; sin instalación doméstica independiente.

## 5. Huevo inicial y equipo global

### 5.1. Entrega del huevo

Entregar un huevo Pokémon al protagonista al comienzo de su única introducción, en Hoenn (casa familiar como ubicación aprobada de referencia).

- Protagonista masculino: huevo de Latios.
- Protagonista femenino: huevo de Latias.

Conservar la elección de inicial de Hoenn y la posibilidad de obtener los iniciales originales de Kanto y Johto mediante sus profesores, sin repetir introducciones familiares ni reiniciar el equipo.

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

Adaptar los scripts regionales para un único protagonista procedente de Hoenn. No retirar ni depositar automáticamente el equipo en las primeras visitas. Conservar la posibilidad de obtener iniciales regionales sin repetir introducciones. Véase §25.2.

## 6. Acompañantes y convivencia

### 6.1. Pokémon acompañantes

Permitir elegir manualmente cualquier Pokémon del equipo como acompañante, excluyendo huevos.

Conservar la elección al guardar, cargar, viajar y cambiar de mapa, siempre que el Pokémon permanezca en el equipo.

Reutilizar sprites, animaciones y desplazamientos existentes para cada especie y forma; no desarrollar animaciones nuevas por especie salvo necesidad justificada y aprobada.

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

Utilizar reacciones básicas genéricas mediante iconos, textos, sonidos y movimientos existentes. Aprovechar amistad y condiciones simples del entorno cuando el motor lo permita; no simular comportamientos individuales complejos ni exigir animaciones propias por especie. Conservar las interacciones básicas de §6.2.

Evitar mensajes repetitivos o interrupciones excesivas.

Reutilizar sistemas existentes antes de implementar nuevas animaciones.

## 7. Desplazamiento: bicicleta universal y eliminación de monturas

Eliminar las monturas como sistema jugable independiente (terrestres, acuáticas y aéreas), su selector, tabla de compatibilidad y sprites específicos. Desactivar el vuelo libre, incluido Sky Charm o mecanismos equivalentes; no eliminar recursos internos si son necesarios para compilación o sistemas compartidos.

Un único objeto bicicleta universal, con velocidad y capacidades de ambas bicicletas originales (pendientes, saltos y raíles cuando proceda), válido en las tres regiones. Reutilizar código existente; preferir comportamiento adecuado al terreno y, si resulta más sencillo/estable, dos modos dentro del mismo objeto. Respetar restricciones de mapas y scripts originales.

Surf, Cascada, Buceo y Vuelo se realizan por las habilidades de campo tradicionales (§8), con sprites y animaciones existentes. Vuelo solo a destinos importantes descubiertos y desbloqueados; sin vuelo libre. Ferri para viajes interregionales iniciales. Vuelo interregional opcional si la auditoría demuestra viabilidad sin saltarse la progresión. No crear monturas específicas de Latios/Latias.

## 8. Habilidades de campo

Separar de los cuatro movimientos de combate. Todo Pokémon del equipo capaz de aprender un movimiento con utilidad de campo puede usarlo desde su submenú, aunque no lo tenga aprendido; no ocupa espacio de movimientos ni consume PP. Reutilizar tablas de aprendizaje y sistema de Pokémon World; si insuficiente, estudiar Flexible OW Field Moves y Modern Emerald conforme a §3. La lista no es exhaustiva: auditar todas las habilidades de campo del motor y generaciones compatibles.

Inventario mínimo de referencia: Corte, Vuelo, Surf, Fuerza, Destello, Golpe Roca, Cascada, Buceo, Excavar, Teletransporte, Dulce Aroma, Torbellino, Treparrocas, Daño Secreto, Cabezazo (árboles), Despejar, Amortiguador y Batido. Excluir grabación de Cháchara (no pertinente en GBA). Conservar funciones y nombres oficiales del motor; no inventar usos nuevos sin autorización. Mantener excepciones explícitas: Latios y Latias (Vuelo, Surf, Cascada), Diglett (Excavar), Abra (Teletransporte).

No imponer requisitos adicionales de desbloqueo, objetos, salud o aprendizaje; respetar medallas cuando la habilidad las requiera originalmente. Exigir únicamente Pokémon compatible, acción manual y contexto válido (terreno, destino descubierto, mapa y seguridad de scripts); no permitir saltarse eventos obligatorios. Acompañantes no activan automáticamente las habilidades. Reutilizar animaciones originales y submenú del equipo, sin pestaña específica ni animaciones por especie.

Teletransporte a la vivienda adquirida y destinos seguros desbloqueados, respetando contexto y progresión. Ferri como conexión regional inicial; Vuelo entre regiones solo si es viable y respeta el desbloqueo. Auditar equivalencias de medallas regionales antes de fijar casos ambiguos.

## 9. Experiencia y dificultad

Conservar el reparto de experiencia existente y los multiplicadores configurables. Verificar su funcionamiento y persistencia.

Dificultad única y escalado de entrenadores siempre activo: eliminar selectores Fácil/Normal/Difícil/Experto y opción de desactivar este escalado. Reutilizar la inteligencia artificial original de cada entrenador; no crear IA nueva ni modificadores especiales por dificultad.

### 9.1. Escalado de entrenadores

Nivel de referencia N: el mayor nivel de los Pokémon del equipo activo, excluyendo huevos y espacios vacíos e incluyendo Pokémon debilitados. Si no existen Pokémon válidos, utilizar una alternativa segura basada en las reglas originales, sin permitir combates inválidos.

- Límite inferior: max(1, ceil(85 × N / 100)).
- Límite superior: min(100, floor(115 × N / 100)).
- Cada Pokémon adversario recibe un sorteo uniforme e independiente entre todos los enteros del intervalo inclusivo.
- Usar aritmética entera (inferior: (85*N+99)/100 con división entera; superior: (115*N)/100 con división entera) y respetar los niveles 1–100.
- Ejemplos: N=5 → 5–5; N=50 → 43–57; N=80 → 68–92; N=100 → 85–100.

Aplicar a entrenadores ordinarios, rivales, líderes, Alto Mando, campeones, revanchas, Battle Net y competiciones. Generar los niveles una sola vez al inicio de cada combate, no durante el combate; nuevos sorteos en cada revancha. No imponer el nivel original como mínimo. Conservar especies, composición y estrategia del equipo original o variante de revancha correspondiente; adaptar movimientos al nivel para que sean legales, reutilizar objetos apropiados y la IA existente. Si el nivel impide aumentar la dificultad, aprovechar los equipos, movimientos y objetos ya disponibles, sin inventar otro modo de dificultad. Resolver incompatibilidades argumentales con evidencias y autorización si afectan al diseño.

No aplicar el máximo del equipo ni el intervalo 85–115 % a encuentros salvajes: §10 conserva la media aritmética, el redondeo, la distribución y los límites evolutivos originales. Centralizar las funciones de ambos sistemas sin mezclar sus referencias ni modificar las tablas de encuentros individualmente.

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

La referencia será la media aritmética del equipo activo, excluyendo huevos y espacios vacíos e incluyendo Pokémon debilitados, redondeada al entero más cercano y ajustada al intervalo permitido por la especie encontrada. Si no hay Pokémon válidos, aplicar la alternativa segura original. Centralizar el cálculo en los puntos comunes de generación de encuentros mediante aritmética entera, sin alterar los pesos, límites ni hábitats de esta sección.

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

Objetivo: todos los entrenadores previamente derrotados pueden ofrecer revanchas, incluidos líderes, rivales, Alto Mando y entrenadores argumentales. Separar el combate de los eventos únicos y conservar las restricciones de contexto y seguridad del motor. No repetir scripts argumentales ni generar adversarios alternativos innecesarios. Si un entrenador concreto no puede habilitarse con seguridad, documentar el caso y solicitar decisión antes de recortar cobertura.

Reutilizar gRematchTable y las variantes progresivas existentes donde correspondan: seleccionar según la progresión original (medallas, Liga y registros existentes); tras derrotar todas las variantes, reutilizar la última disponible. Si no existen variantes, utilizar el equipo original sin crear equipos nuevos. No almacenar niveles de cada combate ni un historial nuevo por entrenador.

Mostrar de forma clara qué entrenadores aceptan o rechazan la revancha.

Otorgar experiencia y recompensas económicas normales cuando corresponda.

No repetir entregas únicas, medallas, desbloqueos o acontecimientos argumentales.

Generar nuevamente los niveles de los Pokémon adversarios en cada combate conforme a §9: 85–115 % del mayor nivel del equipo activo, con sorteo independiente y límites 1–100.

Guardar persistentemente la carga del Buscapelea.

Queda pendiente definir su momento de obtención, persistencia de solicitudes aceptadas y los mecanismos seguros de acceso a revanchas de líderes, rivales y Alto Mando; su inclusión es un requisito, no una cuestión de alcance pendiente.

## 12. Vivienda y bases secretas

### 12.1. Isla privada y chalet

Una única propiedad residencial, inspirada en la villa de Pokémon Platino. Acceso a compra de la isla tras superar la Liga de Hoenn, independiente del umbral de Pokédex para los viajes internacionales. Dos operaciones persistentes, secuenciales y atómicas con cargo directo al saldo bancario:

- Compra de isla privada: **50.000.000 ₽**. Desbloquea acceso por ferri; isla con embarcadero, playa, roca y pradera, tamaño suficiente para explorar. Aún sin chalet.
- Construcción del chalet: **50.000.000 ₽**, solo si ya posee la isla. Construcción instantánea y acceso a los servicios. Total 100.000.000 ₽. No temporizadores de obra ni construcción libre.

Preferir un mismo mapa de isla con cambios por indicadores de progreso. Chalet de dos plantas: planta baja con salón, cocina, PC global, entrada desde la calle y puerta trasera a parcela; escaleras al dormitorio superior con cama matrimonial (recupera todo el equipo), armario y consola de IV/EV. Parcela trasera como mapa independiente de tamaño mayor que el visible desde fuera, con hasta seis Pokémon del equipo sueltos y zonas de bayas. Conservar acompañante en transiciones sin duplicar sprite. Destino seguro de Teletransporte/Vuelo cuando esté desbloqueado. Chalet completamente amueblado y equipado desde su construcción; mobiliario fijo, sin catálogo, precios, compras de muebles ni editor de decoración doméstica. Conservar decoración original en bases secretas. Reutilizar tiles y recursos compatibles. Sin mudanzas, compraventa de otras propiedades ni instalaciones propias de crianza o entrenamiento temporal.

La ubicación exacta de la isla en el mapa de viajes, dimensiones y distribución visual definitiva quedan por definir. Conservar compatibilidad con base secreta. Impedir duplicación de propiedad, cobro doble, estados inválidos o construcción antes de adquirir la isla.

### 12.2. Bases secretas

Auditar y recuperar el sistema original de bases secretas.

Permitir establecer refugios en cuevas y árboles.

Permitir disponer de una vivienda convencional y una base secreta sin conflictos en el almacenamiento.

Verificar decoraciones, colisiones y persistencia tras viajes regionales.

Reutilizar los recursos originales cuando sea posible.

## 13. Pokémon del equipo en la parcela privada

Representar únicamente a los Pokémon no huevo del equipo activo (hasta seis) como sprites sueltos en la parcela trasera del chalet. Movimiento básico en zonas válidas, animaciones e interacciones genéricas existentes; evitar colisiones, bloqueo de salida y duplicación del acompañante. No crear Pokémon adicionales, copiar sus datos, asignar residentes, guardar posiciones ni permitir residentes del PC o de la guardería.

La fuente única de identidad y datos es el equipo activo. Cambiar equipo actualiza la representación, y al abandonar el mapa se eliminan únicamente los objetos visuales. Los Pokémon siguen disponibles en el equipo. Cualquier interacción actúa sobre el ejemplar real, con los límites de §6. Comprobar memoria gráfica, paletas, OAM y límites de objetos de mapa con seis especies distintas.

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

Integrar el cultivo con el reloj interno y reutilizar las interacciones climáticas básicas que ya ofrezca el motor. No incorporar estaciones ni un simulador nuevo de cultivo.

Conservar efectos de riego y clima existentes cuando sean compatibles; cualquier fórmula adicional de crecimiento o rendimiento requiere aprobación.

Las fórmulas concretas de crecimiento y rendimiento requieren aprobación.

No introducir pérdidas permanentes de cultivos por ausencia prolongada del jugador sin autorización expresa.

## 15. Banco y economía

Una cuenta remunerada global, separada del efectivo del jugador, persistente en las tres regiones. Banco exclusivamente virtual desde los PC del juego. No crear oficinas, edificios, empleados ni mapas bancarios. Apertura de cuenta explícita desde el PC; tras abrirla, acceso por cualquier PC para consultar saldo, ingresar y retirar dinero. Sin préstamos, comisiones ni compras automáticas.

- Efectivo: conservar límite del motor.
- Saldo bancario máximo objetivo: **999.999.999 ₽**, condicionado a representación, almacenamiento y operaciones seguras; si inviable, pedir aprobación de alternativa, nunca recortar precios/premios por iniciativa propia.
- Ahorro automático: **25 %** de ganancias de combates ordinarios contra entrenadores tras apertura, activable/desactivable; sin deducción anterior a apertura.
- Interés **compuesto del 2 % por día** sobre el saldo; mantener registro persistente del último abono y evitar doble contabilización al cargar o retroceder reloj. Redondeo monetario, abono offline y hora de renovación exacta siguen pendientes.
- Premios de campeón: **10.000.000 ₽** por torneo regional, **20.000.000 ₽** por mundial, íntegros al banco, no a la cartera. Compra de isla y construcción de casa directamente desde cuenta, cada una por 50.000.000 ₽. No exigir retirada previa al efectivo.

Definir antes de implementar el tratamiento de premio si la cuenta no está abierta o el saldo alcanzaría el máximo, de manera que no desaparezcan recompensas ni se dupliquen. Operaciones atómicas, aritmética entera con intermediarios suficientemente anchos, sin overflow, saldo negativo ni pérdida de fondos; comprobar capacidad antes de acreditar y debitar. Utilizar servicio temporal compartido; respetar límites físicos de guardado y ancho de interfaz. No inventar reglas económicas adicionales.

## 16. Consola doméstica de edición de IV y EV

Sustituir por completo entrenamiento temporal, plazas, recogida, costes y temporizadores. En consola del dormitorio del chalet construido, seleccionar un Pokémon no huevo del equipo y editar IV y EV de las seis estadísticas. Gratuito, instantáneo, ilimitado. Estudiar y reutilizar prioritariamente el EV/IV Changer existente en Pokémon World; no exigir sus 24 medallas originales para acceder a la consola tras construir la vivienda.

Mostrar valores actuales, objetivo y límites del motor; IV 0–31 por estadística, EV con máximo total 510 y límite individual real del motor (no cambiarlo). Permitir aumentar y reducir, reparto equilibrado conforme a §5.3 cuando se seleccione esa opción. Recalcular estadísticas con rutinas del motor y mantener datos válidos. Solo modificar IV/EV y estadísticas derivadas: conservar identidad, especie, nivel, experiencia, movimientos, naturaleza, habilidad, amistad, objetos, shiny y demás datos. Definir comportamiento seguro de PS actuales al recalcular con la rutina original. No crear copias ni campos persistentes de entrenamiento.

## 17. Crianza Pokémon tradicional

Conservar y validar las guarderías originales, reutilizando reglas de compatibilidad, grupos huevo, herencia de IV, naturaleza, movimientos huevo, producción y eclosión. No implementar guardería en la propiedad ni sistema doméstico de asignación. Conservar identidad y datos al depositar y retirar; evitar duplicación con PC y equipo. Los huevos ordinarios mantienen sus tiempos normales y restricciones naturales de legendarios; solo el huevo inicial de Latios/Latias usa los 100 pasos aprobados.

## 18. Reloj, día, noche y clima

### 18.1. Servicio temporal centralizado

Utilizar un sistema común de gestión del tiempo para:

- Banco.
- Crianza.
- Cultivos.
- Día y noche.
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

Eliminadas de v3.2; no calendario estacional, ciclo de 7/28 días, cambios de mapas, especies ni cultivos por estación. Al final se podrá estudiar una variación de paletas puramente visual, sin compromiso de implementación ni reintroducir estaciones.

### 18.4. Clima dinámico

Reutilizar los efectos de Pokémon Esmeralda/motor existente y su ciclo día/noche. En exteriores sin clima predeterminado generar un estado aleatorio por cada periodo de día y noche, con estas probabilidades:

| Clima | Día | Noche |
|---|---:|---:|
| Normal/despejado | 60 % | 70 % |
| Sol intenso | 15 % | 0 % |
| Lluvia | 15 % | 20 % |
| Nieve | 10 % | 10 % |

Mantener el resultado durante el periodo; no volver a sortear al cargar, entrar/salir de mapas ni retroceder el reloj. Preferir semilla determinista por fecha, región y periodo si el motor lo permite; proteger scripts y transiciones, interiores y climas fijos/argumentales. El clima ambiental se traslada al combate, respetando combates especiales y reglas del motor; auditar correspondencia nieve/granizo para evitar sustituir sin aprobación una mecánica distinta. No cambiar especies ni probabilidades de encuentro. Aprovechar efectos básicos existentes de cultivos/reacciones, sin simulación adicional. Sin estaciones. Validar distribución con semillas reproducibles y memoria gráfica.

## 19. Personalización del protagonista

Seis apariencias completas: tres masculinas y tres femeninas correspondientes a los protagonistas de Kanto, Johto y Hoenn. Reutilizar selector, sprites y animaciones compatibles existentes; verificar recursos de Johto (no asumir que están completos). Elegir al inicio y conservar apariencia persistentemente; permitir cambio desde armario doméstico, sin alterar género inicial, identidad ni huevo recibido. Sin editor modular, capas de ropa/pelo/accesorios, paletas personalizables o nuevas combinaciones. Mantener animaciones de caminar, correr, bicicleta, Surf, Vuelo, combate y habilidades de campo; sin monturas. Si faltan recursos compatibles, documentar alternativas, permisos y coste, no sustituir por apariencias no aprobadas.

## 20. Pokédex y colección

Garantizar que todas las especies requeridas por la Pokédex sean obtenibles en solitario. Completar encuentros y objetos evolutivos ausentes; evitar intercambios externos o servicios online. Permitir recuperar encuentros legendarios fallidos con condiciones documentadas. Excluir Arceus y sus formas. Distinguir especies implementadas, obtenibles y requeridas; no ampliar plantel sin aprobación.

Conservar la Pokédex existente y sus datos de localización, evolución y descripción como información esencial. No añadir nuevas páginas informativas, campos de habilidades/monturas ni interfaces nuevas; si algún dato esencial no está disponible, informar y reutilizar interfaz existente antes de proponer ampliación.

Para el acceso internacional, calcular el porcentaje de especies registradas como capturadas de la Pokédex regional de Hoenn (no simplemente vistas). Auditar denominador real y asegurar que la condición es alcanzable antes del viaje; no alterar el plantel ni excluir especies del denominador unilateralmente.

## 21. MT reutilizables y PC remoto

### 21.1. MT reutilizables

Conservar o implementar máquinas técnicas reutilizables.

Una vez obtenidas, podrán enseñar su movimiento indefinidamente sin desaparecer del inventario.

Mantener las restricciones de compatibilidad por especie.

No permitir duplicar objetos, vender repetidamente la misma MT ni enseñar movimientos incompatibles.

### 21.2. PC remoto

Permitir acceder al almacenamiento global mediante una opción del menú principal desbloqueada al superar la Liga de Hoenn. No crear un objeto especial ni evento de entrega de objeto.

El acceso remoto permitirá depositar, retirar y organizar Pokémon.

Mantener las restricciones de seguridad del sistema original de almacenamiento.

No permitir acceso durante combates, escenas argumentales o transiciones de mapas.

Impedir que el jugador se quede sin Pokémon utilizables cuando el contexto requiera disponer de ellos.

No permitir duplicar Pokémon, huevos ni objetos.

No permitir que el acceso remoto evite restricciones argumentales o desafíos especiales; no duplicar acceso al banco como consecuencia automática del PC remoto sin confirmar su alcance.

La recuperación de Pokémon depositados en la guardería utilizará mecanismos seguros del motor; la parcela y el editor IV/EV no asignan ni almacenan Pokémon.

El desbloqueo tras Liga de Hoenn queda aprobado. Las zonas especiales de restricción y el alcance del acceso bancario remoto permanecen pendientes.

## 22. Postgame procedural

Conservar las modalidades de Battle Net existentes y sus recompensas originales. Ampliar mediante adversarios conocidos y adversarios nuevos que combinen nombres, clases y sprites compatibles ya existentes con equipos completos predefinidos de entrenadores, Frente Batalla o Battle Net. Seleccionar un equipo completo como unidad; no generar individualmente especies, objetos, movimientos ni estrategias desde cero. No crear mapas, historias, gráficos ni registros persistentes por adversario.

Conservar composición, estrategia, IA y objetos apropiados de los equipos seleccionados; adaptar niveles según §9 (85–115 % del mayor nivel del equipo activo) y movimientos legales cuando resulte necesario. Validar compatibilidad de clases/sprites/equipos, especies habilitadas y legalidad. No utilizar especies excluidas ni equipos imposibles. Utilizar semillas reproducibles para pruebas y depuración.

Permitir combatir indefinidamente y obtener experiencia hasta el nivel máximo de 100. Conservar desafíos adicionales para equipos que hayan alcanzado ese nivel. No limitar diariamente los combates ordinarios de Battle Net.

## 23. Torneos regionales y campeonato mundial

Reutilizar el motor de campeonato mundial existente para las cuatro competiciones. Formato eliminatorio, participantes incluyen al jugador. Mostrar un cuadro ligero con nombres de participantes y ganadores/perdedores por ronda; resolver los encuentros NPC contra NPC aleatoriamente, sin ejecutar el motor de batalla. Conservar resultados al guardar/cargar mediante semilla reproducible o registro compacto. Cargar detalles del entrenador y su equipo completo únicamente cuando deba combatir contra el jugador. Reutilizar equipos completos existentes de entrenadores conocidos (líderes, Alto Mando, campeones, rivales o especiales según competición), con niveles conforme a §9, movimientos legales, sin Arceus y con desafíos apropiados al nivel 100. Reutilizar la interfaz original o un cuadro textual sencillo; no desarrollar simulación estratégica ni interfaces gráficas complejas nuevas. Reutilizar instalaciones, sprites y escenarios. Renovación diaria mediante reloj centralizado, sin limitar Battle Net ni Buscapelea.

### 23.1. Torneos regionales

Kanto, Johto y Hoenn: 8 participantes, 3 victorias para ser campeón, acceso individual tras superar la Liga de esa región. Premio al campeón: **10.000.000 ₽** por edición regional. Ingreso íntegro al banco, además de experiencia conforme al motor.

### 23.2. Campeonato mundial

32 participantes, 5 victorias para ser campeón. Acceso tras superar las tres Ligas. Premio al campeón: **20.000.000 ₽** por edición mundial (sustituye la propuesta anterior de 10.000.000). Ingreso íntegro al banco. Variar participantes, equipos o estrategias en sucesivas ediciones.

Registrar edición, participación y premio de forma persistente. No abonar dos veces por reinicio, guardado/carga o manipulación del reloj. Mantener competiciones repetibles en días posteriores; reintentos tras derrota en mismo día, hora exacta de renovación, restricciones concretas, premios secundarios (si los hubiera) y acceso sin cuenta bancaria quedan pendientes. No duplicar recompensas argumentales únicas. Véase §15 para límites y acreditación segura.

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

Conservar constantes, recursos gráficos y otros componentes internos necesarios para compilación o sistemas compartidos cuando baste con impedir todo acceso jugable y narrativo. No realizar una eliminación física indiscriminada.

Garantizar que Arceus no pueda obtenerse mediante las mecánicas normales.

Repetir la auditoría después de incorporar código externo, traducciones o nuevas regiones.

## 25. Traducción y futuras regiones

### 25.1. Traducción

Estudiar Pokeemerald Base Hispana y otras traducciones autorizadas.

Reutilizar recursos compatibles para reducir el trabajo.

Traducir al español todos los diálogos, menús, mapas, objetos, habilidades, movimientos, textos de combate, Pokédex y nuevas funcionalidades.

Revisar caracteres especiales, anchos de texto, saltos de línea y límites de interfaz.

No incorporar textos traducidos que reintroduzcan contenido excluido de Arceus.

### 25.2. Progresión regional y futuras regiones

Único inicio en Hoenn, forma normal de Pokémon Esmeralda: presentación, elección de nombre/género/apariencia, mudanza a Pueblo Villa Raíz, madre y padre originales (Norman), elección de inicial, huevo especial adicional y campaña completa. No iniciar en el hub con libre elección de región. Auditar antes los scripts de Pokémon World y conservar todo lo que ya resuelva continuidad.

Desbloquear viajes internacionales solo después de superar la Liga de Hoenn y haber registrado como capturado al menos el 50 % de la Pokédex regional de Hoenn. El profesor Abedul actúa como enlace narrativo para investigar nuevos Pokémon y habilita el ferri internacional. Después, Johto y Kanto aprovechando su conexión existente (orden de referencia Hoenn → Johto → Kanto); no repetir introducciones ni crear nuevas familias. Convertir casas iniciales de Johto/Kanto en alojamientos de visitantes si es necesario, conservando mapas y scripts compatibles. Los profesores regionales ofrecen iniciales sin reiniciar equipo ni identidad. Conservar campañas, medallas, eventos y entrenadores derrotados por región, equipo y datos globales íntegros. No inventar una nueva historia extensa. Auditar requisitos argumentales, conexiones existentes y desbloqueos exactos de Kanto/Johto antes de tocar scripts; pedir aprobación si hay alternativas incompatibles.

Viajes interregionales iniciales mediante opción del menú del ferri, reutilizando transporte existente. Vuelo tradicional interregional solo si posteriormente resulta viable y respeta los desbloqueos. Acceso a isla privada después de compra (habilitada por Liga de Hoenn), separado de la condición de viaje internacional. Mantener retorno a regiones ya desbloqueadas y destinos seguros.

Centralizar configuraciones de las tres regiones existentes sin duplicación: mapas, medallas, gimnasios, campañas, entrenadores, hábitats, climatología, torneos, destinos de viaje y restricciones de habilidades de campo. Compartir equipo, almacenamiento, Pokédex, economía, propiedad, tiempo y personalización. Limitar el desarrollo a Hoenn, Johto y Kanto y al plantel existente de Pokémon World; no incorporar nuevas generaciones, especies o formas fuera del plantel, ni diseñar infraestructura específica para futuras regiones. Cualquier expansión será un proyecto independiente con nueva autorización. No ampliar ROM por encima de los límites estándar de GBA.

## 26. Organización de la documentación

AGENTS.md es coordinador operativo; `docs/personal-edition/v3.3/DESIGN_MASTER.md` es la especificación vigente. Sus 32 bloques temáticos y el índice son extractos exactos de esta revisión. RF-01–RF-37 mantienen sus identificadores originales incluso cuando se simplifican o retiran. `DECISIONS.md` registra aprobaciones y pendientes; `ROADMAP.md` organiza fases sin autorizarlas. Los históricos v3.1/v3.2 y los informes de Fase 0 describen versiones anteriores y no constituyen requisitos activos.

Conservar y actualizar los documentos vivos de auditoría, compilación, arquitectura, memoria, guardado, integraciones, pruebas, estado y changelog en `docs/personal-edition/`, sin borrar resultados ni logs. Mantener una sola autoridad vigente en raíz y game/; resolver conflictos de AGENTS.md y rutas ignoradas sin publicar ni sobrescribir cambios ajenos. Registrar nuevas evidencias diferenciando baseline y requisitos v3.3. No modificar decisiones aprobadas sin permiso.

## 27. Validación

Pruebas automatizadas y manuales, con semillas reproducibles y logs/códigos de salida. Fase 0: caracterizar motor original, compilar y validar campañas, guardado y recursos; registrar diferencias respecto a v3.3 como no implementadas, no como regresiones nuevas. No ejecutar casos de funcionalidades inexistentes ni declararlos superados. No repetir pruebas exitosas sin razón.

Para fases de implementación, comprobar:

- Inicio Hoenn único; Liga y umbral del 50 % capturado; bloqueo antes de ambas condiciones, enlace Abedul/ferri, continuidad Johto/Kanto, tres campañas completas, iniciales disponibles, datos globales intactos y guardado/carga durante transiciones.
- Huevo único, eclosión exactamente 100 pasos, IV/EV, naturaleza, amistad, shiny natural, equipo lleno y huevos normales; exclusión de Arceus transversal.
- Experiencia, multiplicadores, dificultad única sin selector ni desactivación; entrenadores 85–115 % del máximo del equipo, huevos/vacíos excluidos y debilitados incluidos; ejemplos N=5,50,80,100, equipo desequilibrado y equipo con huevos, sorteos independientes y límites 1–100. Salvajes: media aritmética y tabla original intacta; validar límites evolutivos, redistribución, semillas, sumas de probabilidades y movimientos legales.
- Todas las habilidades de campo según aprendizaje y excepciones, medallas cuando procedan, PP intacto, contexto; bicicleta universal, animaciones, no monturas ni vuelo libre; no saltos de historia.
- Acompañante, interacciones, amistad, colisiones y seis apariencias; Buscapelea 100 pasos, 50 % independiente, carga consumida aunque no acepte nadie, revanchas ilimitadas contra todos los derrotados; equipos originales o variantes progresivas existentes, niveles recalculados y no repetir eventos únicos.
- Isla y chalet: desbloqueo tras Liga, 50.000.000 ₽ cada compra, orden, atomicidad, no duplicación; chalet amueblado desde construcción sin catálogo, cama, PC, consola, parcela, base secreta; seis representaciones del equipo sin almacenamiento independiente, cambios de equipo y transiciones, bayas persistentes.
- Banco virtual global desde PC sin oficinas: apertura, 25 % ahorro, depósito/retirada, límites, 2 % compuesto diario, redondeo y RTC según decisiones; protección contra overflow, doble abono y pérdida de premios; pagos directos.
- Editor IV/EV gratuito e ilimitado, límites reales, recalcular sin alterar otros datos; guardería y huevos ordinarios; PC remoto por menú tras Liga Hoenn, sin objeto especial, y MT reutilizables.
- Día/noche, clima fijo y aleatorio, 60/15/15/10 de día y 70/0/20/10 de noche, estabilidad al cargar, combate climático; interiores/scripts protegidos, no estaciones ni cambios de hábitat.
- Battle Net indefinido y legal, equipos completos existentes, semillas reproducibles, equipos nivel 100; torneos regionales 8 y mundial 32, desbloqueos, 10.000.000 ₽ regional y 20.000.000 ₽ mundial, depósito íntegro y límites diarios sin doble pago; cuadro de nombres y resultados NPC aleatorios reproducibles, cargar equipos solo para combates del jugador.
- Pokédex original, colección en solitario, recuperación de legendarios, traducción integral, ausencia de Arceus, regresiones de campañas, memoria ROM/EWRAM/IWRAM y picos dinámicos de heap/pila/VRAM/OAM, capacidad y guardado de partidas nuevas y versiones propias cuando sea viable; no exigir migración desde Pokémon World.

Probar avances/retrocesos y ausencia de RTC, guardar/cargar, integridad de partidas, ausencia de duplicación de dinero, Pokémon, huevos, objetos o propiedades. Nunca usar guardados del usuario en pruebas destructivas.

## 28. Entregables de cada fase

- Funcionalidad implementada.
- Archivos modificados.
- Código externo reutilizado y atribuciones.
- Cambios realizados en el motor.
- Resultados reales de compilación.
- Resultados de pruebas.
- Impacto en ROM y memoria.
- Integridad de guardado y compatibilidad entre versiones propias cuando sea viable (sin migración de Pokémon World).
- Problemas pendientes.
- Decisiones de diseño pendientes.
- Instrucciones de prueba manual.
- ROM experimental identificada por versión y commit.

No comenzar la siguiente fase hasta que la anterior haya sido revisada y aprobada.

En Fase 0 los entregables funcionales todavía no aplican; entregar evidencia de la base y bloqueos. Aprobación de v3.3 no autoriza Fase 1.
