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

