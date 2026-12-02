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

