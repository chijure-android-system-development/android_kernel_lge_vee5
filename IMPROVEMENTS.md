# Mejoras planificadas — LG-E450g (vee5ss)

Branch de trabajo: `dev`  
Baseline estable: tag `v1.0-stable` / branch `main`

---

## 1. Migrar a toolchain moderno (arm-linux-gnueabi GCC 10+)

**Estado:** pendiente  
**Dificultad:** media

El kernel usa arm-eabi-4.6 (2011). GCC 10/11 con soporte ARM hard-float genera código más eficiente y detecta más bugs en tiempo de compilación. El mayor riesgo es el código del pvr (GPU) que tiene casts implícitos que GCC moderno rechaza como errores.

**Pasos:**
- Cambiar `TOOLCHAIN_PREFIX` a `arm-linux-gnueabihf-` en `build.sh`
- Resolver errores de compilación nuevos (esperables en `pvr/`, `mt6575/`)
- Verificar que el zImage resultante bootea y el GPU funciona

---

## 2. Subir versión de kernel: 3.4.y LTS más reciente

**Estado:** pendiente  
**Dificultad:** alta

El árbol actual es 3.4.x sin patchset de seguridad. La rama 3.4.y LTS llegó a 3.4.113 antes de EOL. Aplicar los parches de seguridad incrementales reduce la superficie de ataque.

**Pasos:**
- Descargar tarball 3.4.113 y hacer `diff` contra el árbol actual para identificar conflictos
- Aplicar parches de seguridad relevantes (evitar los de arquitecturas no ARM)
- Prestar especial atención a `mm/`, `net/`, `fs/` que tienen backports de CVEs conocidos

---

## 3. cpufreq: habilitar governors interactivos / ondemand correctamente

**Estado:** pendiente  
**Dificultad:** baja

El defconfig actual tiene `CONFIG_CPU_FREQ_DEFAULT_GOV_PERFORMANCE`. Para uso diario consume batería innecesariamente. El MT6575 soporta governors `ondemand` e `interactive`.

**Pasos:**
- Cambiar `CONFIG_CPU_FREQ_DEFAULT_GOV_PERFORMANCE=y` → `CONFIG_CPU_FREQ_DEFAULT_GOV_INTERACTIVE=y`
- Verificar que `cpufreq_interactive.ko` se compila y carga correctamente
- Medir consumo en idle vs carga con `dumpsys batterystats`

---

## 4. Scheduler: habilitar CFS group scheduling

**Estado:** pendiente  
**Dificultad:** baja

`CONFIG_FAIR_GROUP_SCHED` y `CONFIG_RT_GROUP_SCHED` permiten que Android gestione mejor la prioridad entre procesos de foreground y background. Mejora la fluidez de UI.

---

## 5. CONFIG_ZRAM: compresión de swap en RAM

**Estado:** pendiente  
**Dificultad:** baja

El E450g tiene 512 MB de RAM. ZRAM permite usar RAM comprimida como swap, extendiendo la memoria efectiva sin acceder a la flash NAND (lenta). Android 4.1 lo soporta vía `init.rc`.

**Pasos:**
- Añadir al defconfig: `CONFIG_ZRAM=m`, `CONFIG_ZSMALLOC=y`
- Verificar que el módulo carga y `zramctl` funciona desde ADB

---

## 6. Mejorar el build.sh: verificación de ABI de pvrsrvkm

**Estado:** pendiente  
**Dificultad:** baja

Agregar una comprobación post-build que extraiga los símbolos exportados de `pvrsrvkm.ko` con `nm` y los compare contra un conjunto mínimo conocido. Si faltan símbolos críticos (e.g. `PVRSRVBridgeCall`), el build falla antes de crear el ZIP.

```bash
nm mediatek/.../pvrsrvkm.ko | grep -q "PVRSRVBridgeCall" \
    || die "pvrsrvkm.ko ABI check failed"
```

---

## 7. Habilitar KGDB / KASAN para debugging

**Estado:** pendiente  
**Dificultad:** media

Para futuras sesiones de debugging de drivers, habilitar KGDB (debug por UART) o KASAN (sanitizer de memoria) en un defconfig separado `vee5ss_debug_defconfig`, sin afectar el build de producción.

---

## 8. Documentar el proceso de extracción de ROM stock

**Estado:** pendiente  
**Dificultad:** nula

Añadir una sección al README explicando cómo extraer `pvrsrvkm.ko`, `libEGL_mtk.so` y `gralloc.mt6575.so` del ROM stock, para que el proyecto sea completamente reproducible desde cero sin acceso al dispositivo con ROM preinstalada.

---

## Historial de versiones

| Tag | Descripción |
|---|---|
| `v1.0-stable` | Base estable: 10 bugs de hardware corregidos, build system funcional |
