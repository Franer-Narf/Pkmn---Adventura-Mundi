# Fase 0 — continuar, no reiniciar

Estado al cierre del informe aportado por el usuario (2 dic 2026): Fase 0 abierta, rama `phase0-audit`, base `2c690f10db1f39f1ca325109abee2d01911f8c59`. No cambios funcionales, no publicación. Verificar estado local actual antes de actuar; este resumen no reemplaza `../PROJECT_STATUS.md` ni `../BUILD.md` vivos.

- Build Ubuntu `make modern -j8`: código 0; ROM SHA-256 `cf832ddf361a8866ad4a7ff3a942d27e206d6ad8a4e6a5cf83f4825cf0f553eb`; build aislado smoke reprodujo hash.
- Host 44/44, ABI guardado 43/43, paletas 4/4: aprobados en Ubuntu. No repetir sin razón técnica.
- `make check`: interrumpido código 15, `Killed`, 4575 líneas PASS, siete KNOWN_FAILING, seis EXPECTED_FAIL; suite no superada. Diagnosticar y reanudar con filtro documentado.
- `smoke`: build aislado aprobado, bootstrap bloqueado por ausencia de CMake; casos Lua no ejecutados. Si CMake aún falta, usuario instala en Ubuntu/WSL con autorización; no eludir sudo. Reusar artefactos y comandos de BUILD.md; si /tmp desapareció, reconstruir solo lo imprescindible.
- Campañas y guardado reales, `full`, mediciones dinámicas: pendientes. Usar partidas desechables.
- ROM 69,54 %, EWRAM 91,35 %, IWRAM 86,10 % estáticos; SaveBlock2 84 B libres; márgenes de guardado no fungibles. No asumir que eliminar sistemas libera RAM.

## Criterios de validación de referencia

Probar comportamiento real del motor sin modificaciones, no exigir aún la nueva campaña inicial ni equipo global/vuelo desactivado/huevo especial/propiedades/torneos nuevos. Registrar comportamientos existentes, regresiones heredadas, limitaciones, diferencias de diseño v3.3 y pendientes. El plan manual histórico contiene también casos futuros: ejecutar durante Fase 0 solo casos aplicables al motor original; trasladar los restantes a fases autorizadas. Cerrar pruebas pendientes con evidencia o informar bloqueos concretos para revisión; no declarar aprobada una prueba no realizada.

Actualizar AUDIT.md mediante addendum o matriz diferencial de RF-01–37; conservar evidencia v3.1 y logs intactos. Referenciar `TRACEABILITY.md` y no repetir investigación que siga siendo aplicable. Actualizar PROJECT_STATUS.md, BUILD.md, CHANGELOG.md y el plan manual vivo según resultados reales. No iniciar Fase 1 hasta autorización expresa.
