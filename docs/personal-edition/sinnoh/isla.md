# Regio y los lagos de Sinnoh

Desde CX-13 las doce posiciones equiprobables de la pradera se llenan con las dos familias de turno. El domingo la pradera queda vacía. Se conservan las cavernas, el buceo, el Surf y la pesca.

La asignación provisional de S-17 está en la quinta posición de hierba de cada lago en `src/data/wild_encounters.json`. Esa posición tiene un 10 % de peso ordinario y no entra en los cambios horarios. En Veraz sale Turtwig, en Valor Chimchar y en Agudeza Piplup. La Orilla Agudeza usa la hierba y los cambios horarios de la Ruta 217, sin inicial. Los 98 huecos de las tres regiones anteriores se cubren según [huecos.tsv](huecos.tsv). Las capturas previas se conservan.

| Turno | Pradera | Cavernas |
| --- | --- | --- |
| 1 | Beldum y Bagon | Gible, Vibrava y Altaria |
| 2 | Bagon y Gible | Beldum, Vibrava y Altaria |
| 3 | Gible y Vibrava | Beldum, Bagon y Altaria |
| 4 | Vibrava y Altaria | Beldum, Bagon y Gible |
| 5 | Altaria y Beldum | Bagon, Gible y Vibrava |
| Domingo | Vacía | Todas |

El turno avanza una posición por cada día jugado que no sea domingo. Se repite tras cinco turnos, también al pasar del sábado al lunes. Se usa el día del menú de guardado y se cuentan los días completos de calendarios anteriores al reinicio de 30.000 días. La tabla se prepara en RAM antes de las habilidades de atracción. Así el DexNav, los encuentros visibles y Dulce Aroma consultan las mismas especies. Cambiar solo el índice aleatorio permitiría que las habilidades eligiesen una familia ausente.

Se conservan los niveles originales y el escalado normal. Las cavernas mantienen los pesos por posición del motor y los domingos recuperan toda su tabla original. Las ocho casillas de algas admiten encuentros de agua. Se usa tasa 4 como en el fondo de la Ruta 124. Se proponen los niveles de las tablas existentes de la isla y los pesos de agua de 60 % Dratini, 30 % Dragonair, 5 % Beldum y 5 % Kingdra. Surf y pesca conservan sus tablas.
