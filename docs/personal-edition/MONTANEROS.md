# Colores de los montañeros

> «¿podemos cambiar ligeramente la skin de los entrenadores de montaña? Que esos colores rositas y claros no tienen nada que ver con su aspecto.»

En el mapa, el montañero de Hoenn y Johto usaba una paleta compartida con otros personajes y salía con sombrero rosa y camisa celeste. Desde el 23 de diciembre de 2026 tiene una paleta propia, sacada de su imagen de combate: sombrero pardo, camisa verde y pantalón marrón. El dibujo no cambia. Los tonos los eligió Claude y **falta que Franer los confirme**.

El montañero de Kanto ya llevaba sombrero pardo y chaleco rojo, así que sigue igual. Las imágenes de combate tampoco cambian.

## Datos técnicos

- La paleta es `graphics/object_events/palettes/hiker.pal`, con la etiqueta `OBJ_EVENT_PAL_TAG_HIKER`. Para retocar un color basta con editar ese archivo. `hiker.png` lleva los mismos colores para verlos en el editor.
- `NPC_1`, la paleta compartida, no se toca. La siguen usando los demás personajes que la tenían.
- Cada personaje en pantalla ocupa una de las 16 paletas de objetos. Con la nueva hace falta como mucho una más. En Ciudad Trigal, el mapa más cargado con un montañero, se usan 10, las mismas que antes.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `HikerColours.lua`, nuevo: ocho mapas de Hoenn y Johto | 37/37 en las dos ROM |
| `Companions.lua` | 674/674 en la española |
| `WeatherHoennKanto.lua`, `SunsetLight.lua`, `BagKeepsLight.lua` | 26/26, 23/23 y 23/23 en la española |
| `SmokeBoot.lua`, `WorldTitle.lua` | 10/10 y 36/36 en la española |
| `test/validate-host.py` | 44/44 |
| `tools/localization/check.py` | Sin errores |

Los demás recorridos obligatorios no se han repetido con este cambio.

## Hashes

| ROM | SHA-256 |
|---|---|
| Inglesa | `4e60ffd510e46344107a5b1ffd6ab29608a3743fc59482a37970198390a113c0` |
| Española | `8d8df5367c81f6ca293708e765c8c6442df8d2e3747bcc3a4deee9ccb1d03478` |
