## 15. Banco y economía

Una cuenta remunerada global, separada del efectivo del jugador, persistente en las tres regiones. Oficina en una ciudad principal de cada región (Ciudad Azulona, Ciudad Trigal, Ciudad Calagua como ubicaciones de referencia aprobadas), reutilizando edificios y NPC existentes si es viable. Alternativa aprobada: banco virtual desde el PC si las oficinas resultan inviables. Apertura de cuenta explícita; tras abrirla, acceso por cualquier PC para consultar saldo, ingresar y retirar dinero. Sin préstamos, comisiones ni compras automáticas.

- Efectivo: conservar límite del motor.
- Saldo bancario máximo objetivo: **999.999.999 ₽**, condicionado a representación, almacenamiento y operaciones seguras; si inviable, pedir aprobación de alternativa, nunca recortar precios/premios por iniciativa propia.
- Ahorro automático: **25 %** de ganancias de combates ordinarios contra entrenadores tras apertura, activable/desactivable; sin deducción anterior a apertura.
- Interés **compuesto del 2 % por día** sobre el saldo; mantener registro persistente del último abono y evitar doble contabilización al cargar o retroceder reloj. Redondeo monetario, abono offline y hora de renovación exacta siguen pendientes.
- Premios de campeón: **10.000.000 ₽** por torneo regional, **20.000.000 ₽** por mundial, íntegros al banco, no a la cartera. Compra de isla y construcción de casa directamente desde cuenta, cada una por 50.000.000 ₽. No exigir retirada previa al efectivo.

Definir antes de implementar el tratamiento de premio si la cuenta no está abierta o el saldo alcanzaría el máximo, de manera que no desaparezcan recompensas ni se dupliquen. Operaciones atómicas, aritmética entera con intermediarios suficientemente anchos, sin overflow, saldo negativo ni pérdida de fondos; comprobar capacidad antes de acreditar y debitar. Utilizar servicio temporal compartido; respetar límites físicos de guardado y ancho de interfaz. No inventar reglas económicas adicionales.

